# C++ CSV External Merge Sorter (Memory Constrained)

This project contains the solution for a two-part data processing system written in C++. It sorts a large dataset of student scores and ranks them based on their total marks in descending order.

## Project Structure
The repository contains two branches representing the two parts of the project:
1. `main` (Part I): Contains the `basic_sort.cpp` which performs standard in-memory sorting for small datasets.
2. `part-two-memory-sort` (Part II): Contains `external_sort.cpp`, an advanced implementation designed to handle large files (e.g., 100MB) while running under extreme hardware constraints (1 CPU, 10MB RAM).

## Part II: Solution Design & Managing Constraints
Sorting a 100MB dataset with only 10MB of available RAM means we cannot load the entire file into memory (which would cause a standard `std::sort` to crash with an Out-of-Memory error).

To solve this, I implemented an **External Merge Sort** algorithm in `external_sort.cpp`. 

### The Algorithm:
1. **Phase 1: Chunking and Sorting**
   - The program reads the `input_data.csv` line by line.
   - It stores up to `150,000` student records in memory at once. Because each `Student` struct takes roughly 24 bytes, 150,000 records consume around `3.6 MB` of RAM, keeping us safely well below the 10MB limit.
   - Once a chunk reaches 150,000 records, the chunk is sorted in descending order (in-memory) and then written to disk as a temporary file (`temp_chunk_X.csv`).
   - The memory is cleared, and the process repeats until the entire 100MB file is processed (creating ~34 small temporary files).

2. **Phase 2: K-Way Merge**
   - The program opens all 34 temporary files simultaneously. (File pointers consume negligible memory).
   - It reads the first (highest) element from every temporary file and places them into a `std::priority_queue` (a max-heap).
   - It pops the highest overall element from the heap, writes it directly to `final_output.csv`, and then immediately pulls the next element from whichever temporary file the popped element originated from.
   - This process guarantees the output is globally sorted while only keeping exactly 34 records in memory during the merge phase!

3. **Phase 3: Cleanup**
   - Finally, the program safely deletes all temporary files, leaving only the original input and the sorted output.

## Docker & Resource Limits
We utilize Alpine Linux (an extremely lightweight Linux distribution) to build and run our Docker container, keeping overhead minimal.

The constraints are strictly enforced using Docker's run flags:
* `--cpus="1.0"`: Limits the container to a single CPU core.
* `--memory="10m"`: Hard-limits the container to exactly 10 Megabytes of RAM.

Instead of copying the 100MB input file into the Docker image, we use Docker Volumes (`-v`) to mount the current local directory into the container's `/app/data` folder. This gives the container access to read the input and write the output directly back to your Windows host, without increasing the image size.

## Instructions to Run

### Pre-requisites
- Docker Desktop installed and running on your Windows machine.
- Python installed (only to generate the initial test dataset).

### Step 1: Generate 100MB Input Data
Run the included python script to generate a synthetic 100MB `input_data.csv`:
```cmd
python generate_data.py
```

### Step 2: Build and Run via Docker
I have included a convenient batch script for Windows users. Simply run:
```cmd
run_docker.bat
```
This script will automatically:
1. Build the `cpp-csv-sorter` Docker image.
2. Spin up the container, enforcing the 1CPU/10MB RAM limits.
3. Execute the external sort.
4. Clean up the container when finished.

### Checking Logs and Output
Because the container is run in the foreground using the batch script, the logs will output directly to your terminal. You will see the progress of the chunking phase and the merging phase.

Once the script completes, you can check your directory for the `final_output.csv` file, which will contain the perfectly sorted and ranked data!
