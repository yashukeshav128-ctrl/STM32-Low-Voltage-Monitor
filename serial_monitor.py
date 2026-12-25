import re
import time
import serial

# Configuration
SIMULATION_MODE = True
PORT = "COM3"
BAUD_RATE = 115200


def display_data(line):
    pattern = (
        r"STATUS: (\w+) \| ERRORS: (\d+) \| "
        r"CH1: (\d+) mV \| CH2: (\d+) mV \| "
        r"CH3: (\d+) mV \| CH4: (\d+) mV"
    )

    match = re.search(pattern, line)

    if not match:
        print("Invalid data:", line)
        return

    status, errors, ch1, ch2, ch3, ch4 = match.groups()

    print("\n----- STM32 LOW VOLTAGE MONITOR -----")
    print(f"Status       : {status}")
    print(f"ADC Errors   : {errors}")
    print(f"Channel 1    : {ch1} mV")
    print(f"Channel 2    : {ch2} mV")
    print(f"Channel 3    : {ch3} mV")
    print(f"Channel 4    : {ch4} mV")
    print("-------------------------------------")


def simulate_monitor():
    print("SIMULATED SERIAL MONITOR")
    print("Press Ctrl+C to stop.\n")

    sample_data = [
        "STATUS: OK | ERRORS: 0 | CH1: 1200 mV | CH2: 1500 mV | CH3: 1800 mV | CH4: 2100 mV",
        "STATUS: OK | ERRORS: 0 | CH1: 1250 mV | CH2: 1550 mV | CH3: 1850 mV | CH4: 2150 mV",
        "STATUS: OK | ERRORS: 0 | CH1: 1300 mV | CH2: 1600 mV | CH3: 1900 mV | CH4: 2200 mV",
    ]

    try:
        while True:
            for line in sample_data:
                display_data(line)
                time.sleep(2)

    except KeyboardInterrupt:
        print("\nSimulation stopped.")


def real_monitor():
    try:
        with serial.Serial(PORT, BAUD_RATE, timeout=2) as ser:
            print(f"Connected to {PORT} at {BAUD_RATE} baud.")

            while True:
                line = ser.readline().decode("utf-8", errors="replace").strip()

                if line:
                    display_data(line)

    except serial.SerialException as error:
        print("Serial connection error:", error)

    except KeyboardInterrupt:
        print("\nMonitoring stopped.")


if __name__ == "__main__":
    if SIMULATION_MODE:
        simulate_monitor()
    else:
        real_monitor()
