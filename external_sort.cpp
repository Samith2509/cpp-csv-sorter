#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <queue>
#include <cstdio>

// 150,000 students * ~24 bytes = ~3.6 MB, well within 10MB limit.
const size_t CHUNK_SIZE = 150000; 

struct Student {
    long long hallTicketNumber;
    int math;
    int physics;
    int chemistry;
    int total;
};

// For initial chunk sorting (descending)
bool compareStudents(const Student& a, const Student& b) {
    return a.total > b.total;
}

// For merging sorted chunks using a priority queue
struct MergeNode {
    Student student;
    int chunkIndex;
    
    // We want the HIGHEST total to be at the top of the priority queue.
    // std::priority_queue places the "largest" element at the top using operator<.
    bool operator<(const MergeNode& other) const {
        return student.total < other.student.total;
    }
};

// Fast custom parsing instead of stringstream to minimize memory overhead
bool parseLine(const std::string& line, Student& s, bool hasTotal) {
    size_t pos1 = line.find(',');
    if (pos1 == std::string::npos) return false;
    size_t pos2 = line.find(',', pos1 + 1);
    if (pos2 == std::string::npos) return false;
    size_t pos3 = line.find(',', pos2 + 1);
    if (pos3 == std::string::npos) return false;
    
    try {
        s.hallTicketNumber = std::stoll(line.substr(0, pos1));
        s.math = std::stoi(line.substr(pos1 + 1, pos2 - pos1 - 1));
        s.physics = std::stoi(line.substr(pos2 + 1, pos3 - pos2 - 1));
        
        if (!hasTotal) {
            s.chemistry = std::stoi(line.substr(pos3 + 1));
            s.total = s.math + s.physics + s.chemistry;
        } else {
            size_t pos4 = line.find(',', pos3 + 1);
            if (pos4 == std::string::npos) return false;
            s.chemistry = std::stoi(line.substr(pos3 + 1, pos4 - pos3 - 1));
            s.total = std::stoi(line.substr(pos4 + 1));
        }
        return true;
    } catch(...) {
        return false; // ignore malformed rows gracefully
    }
}

int main(int argc, char* argv[]) {
    std::string inputFile = "input_data.csv";
    std::string outputFile = "output_data.csv";

    if (argc >= 3) {
        inputFile = argv[1];
        outputFile = argv[2];
    }

    std::ifstream inFile(inputFile);
    if (!inFile.is_open()) {
        std::cerr << "Error: Could not open input file " << inputFile << std::endl;
        return 1;
    }

    std::string line;
    std::getline(inFile, line); // Skip header

    int chunkId = 0;
    std::vector<Student> chunk;
    chunk.reserve(CHUNK_SIZE);
    
    std::cout << "Phase 1: Splitting and sorting chunks..." << std::endl;
    
    while (std::getline(inFile, line)) {
        if (line.empty()) continue;
        Student s;
        if (parseLine(line, s, false)) {
            chunk.push_back(s);
            
            if (chunk.size() >= CHUNK_SIZE) {
                std::sort(chunk.begin(), chunk.end(), compareStudents);
                std::string tempName = "temp_chunk_" + std::to_string(chunkId) + ".csv";
                std::ofstream tempFile(tempName);
                for (const auto& st : chunk) {
                    tempFile << st.hallTicketNumber << "," << st.math << "," << st.physics << "," << st.chemistry << "," << st.total << "\n";
                }
                tempFile.close();
                chunk.clear();
                std::cout << "Wrote " << tempName << std::endl;
                chunkId++;
            }
        }
    }
    
    // Process remaining elements
    if (!chunk.empty()) {
        std::sort(chunk.begin(), chunk.end(), compareStudents);
        std::string tempName = "temp_chunk_" + std::to_string(chunkId) + ".csv";
        std::ofstream tempFile(tempName);
        for (const auto& st : chunk) {
            tempFile << st.hallTicketNumber << "," << st.math << "," << st.physics << "," << st.chemistry << "," << st.total << "\n";
        }
        tempFile.close();
        chunk.clear();
        std::cout << "Wrote " << tempName << std::endl;
        chunkId++;
    }
    inFile.close();

    std::cout << "Phase 2: Merging chunks..." << std::endl;
    
    std::vector<std::ifstream*> tempFiles;
    std::priority_queue<MergeNode> pq;

    for (int i = 0; i < chunkId; ++i) {
        std::string tempName = "temp_chunk_" + std::to_string(i) + ".csv";
        std::ifstream* in = new std::ifstream(tempName);
        tempFiles.push_back(in);
        
        std::string tLine;
        if (std::getline(*in, tLine) && !tLine.empty()) {
            Student st;
            if (parseLine(tLine, st, true)) {
                pq.push({st, i});
            }
        }
    }

    std::ofstream outFile(outputFile);
    outFile << "HallTicketNumber,Mathematics,Physics,Chemistry,Total\n";

    while (!pq.empty()) {
        MergeNode top = pq.top();
        pq.pop();
        
        const Student& st = top.student;
        outFile << st.hallTicketNumber << "," << st.math << "," << st.physics << "," << st.chemistry << "," << st.total << "\n";
        
        std::string tLine;
        if (std::getline(*tempFiles[top.chunkIndex], tLine) && !tLine.empty()) {
            Student nextSt;
            if (parseLine(tLine, nextSt, true)) {
                pq.push({nextSt, top.chunkIndex});
            }
        }
    }
    
    outFile.close();

    // Cleanup temp files
    for (int i = 0; i < chunkId; ++i) {
        tempFiles[i]->close();
        delete tempFiles[i];
        std::string tempName = "temp_chunk_" + std::to_string(i) + ".csv";
        std::remove(tempName.c_str());
    }

    std::cout << "Sorting complete. Output written to " << outputFile << std::endl;
    return 0;
}
