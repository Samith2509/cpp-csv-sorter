FROM alpine:latest

# Install C++ compiler and build tools
RUN apk add --no-cache g++ build-base

# Set the working directory inside the container
WORKDIR /app

# Copy the C++ source code into the container
COPY external_sort.cpp .

# Compile the code with O3 optimization
RUN g++ external_sort.cpp -o external_sort -O3

# Create a data directory where we will mount our CSV files
RUN mkdir /app/data

# The container will run the sorting program when started.
# It expects the input file to be mapped to /app/data/input_data.csv
# and will write the output to /app/data/final_output.csv
ENTRYPOINT ["./external_sort", "/app/data/input_data.csv", "/app/data/final_output.csv"]
