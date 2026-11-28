import serial
import datetime

# Adjust to your COM port and baud rate
PORT = 'COM7'
BAUD = 115200
TIMEOUT = 10  # seconds

def capture_maze_section(ser, start_marker, end_marker, filename):
    """Read lines until start marker, then save until end marker."""
    print(f"Waiting for '{start_marker}'...")
    while True:
        line = ser.readline().decode('utf-8', errors='ignore').strip()
        if start_marker in line:
            break

    with open(filename, 'w') as f:
        print(f"Capturing to {filename}...")
        while True:
            line = ser.readline().decode('utf-8', errors='ignore')
            if end_marker in line:
                f.write(line)  # Optionally include the end marker
                break
            f.write(line)
    print(f"Saved {filename}")

def main():
    ser = serial.Serial(PORT, BAUD, timeout=TIMEOUT)
    print(f"Listening on {PORT}...")

    # Capture walls only
    capture_maze_section(ser, 
                         "--- MAZE WALLS ONLY ---", 
                         "--- END WALLS ---", 
                         f"maze_walls_{datetime.date.today()}.txt")

    # Capture explored map
    capture_maze_section(ser, 
                         "--- MAZE EXPLORED (Visited + Shortest Path) ---", 
                         "--- END EXPLORED ---", 
                         f"maze_explored_{datetime.date.today()}.txt")

    ser.close()
    print("Done.")

if __name__ == "__main__":
    main()