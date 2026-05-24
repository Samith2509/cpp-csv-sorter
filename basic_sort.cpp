#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>

struct Student {
    long long hallTicketNumber;
    int math;
    int physics;
    int chemistry;
    int total;
};

bool compareStudents(const Student& a, const Student& b) {
    return a.total > b.total; // Descending order
}

int main(int argc, char* argv[]) {
    std::string inputFile = "sample_input.csv";
    std::string outputFile = "sample_output.csv";

    if (argc >= 3) {
        inputFile = argv[1];
        outputFile = argv[2];
    }

    std::ifstream inFile(inputFile);
    if (!inFile.is_open()) {
        std::cerr << "Error: Could not open input file " << inputFile << std::endl;
        return 1;
    }

    std::string line, header;
    std::vector<Student> students;

    // Read header
    if (std::getline(inFile, header)) {
        // Read data
        while (std::getline(inFile, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string token;
            Student s;
            
            try {
                std::getline(ss, token, ',');
                s.hallTicketNumber = std::stoll(token);
                std::getline(ss, token, ',');
                s.math = std::stoi(token);
                std::getline(ss, token, ',');
                s.physics = std::stoi(token);
                std::getline(ss, token, ',');
                s.chemistry = std::stoi(token);
                
                s.total = s.math + s.physics + s.chemistry;
                students.push_back(s);
            } catch (const std::exception& e) {
                std::cerr << "Error parsing line: " << line << " - " << e.what() << std::endl;
            }
        }
    }
    inFile.close();

    // Sort students by total in descending order
    std::sort(students.begin(), students.end(), compareStudents);

    // Write output
    std::ofstream outFile(outputFile);
    if (!outFile.is_open()) {
        std::cerr << "Error: Could not open output file " << outputFile << std::endl;
        return 1;
    }

    outFile << "HallTicketNumber,Mathematics,Physics,Chemistry,Total\n";
    for (const auto& s : students) {
        outFile << s.hallTicketNumber << "," << s.math << "," << s.physics << "," << s.chemistry << "," << s.total << "\n";
    }
    outFile.close();

    std::cout << "Sorting complete. Output written to " << outputFile << std::endl;
    return 0;
}
