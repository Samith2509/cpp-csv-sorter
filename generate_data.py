import random
import os

def generate_csv(filename, target_size_mb):
    target_size_bytes = target_size_mb * 1024 * 1024
    
    with open(filename, 'w') as f:
        # Header
        header = "HallTicketNumber, Mathematics, physics, Chemistry\n"
        f.write(header)
        
        current_size = len(header)
        start_hall_ticket = 10000000000
        
        while current_size < target_size_bytes:
            hall_ticket = start_hall_ticket
            start_hall_ticket += 1
            math = random.randint(0, 100)
            physics = random.randint(0, 100)
            chemistry = random.randint(0, 100)
            
            line = f"{hall_ticket},{math},{physics},{chemistry}\n"
            f.write(line)
            current_size += len(line)

if __name__ == "__main__":
    output_file = "input_data.csv"
    print(f"Generating 100MB CSV file: {output_file}...")
    generate_csv(output_file, 100)
    print(f"Done! File size: {os.path.getsize(output_file) / (1024*1024):.2f} MB")
