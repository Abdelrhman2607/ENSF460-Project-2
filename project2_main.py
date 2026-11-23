
import serial
import time
import matplotlib.pyplot as plt 
import csv

PORT = "COM9"
BAUD_RATE = 4800


# Store the most recent capture data for plotting and CSV export.
adc_values = []
adc_voltages = []
times = []

# Save the collected samples to a CSV file.
def save_data():
    filename = "out.csv"
    with open(filename, "w", newline="") as csv_file:
        writer = csv.writer(csv_file)
        writer.writerow(["Time (s)", "ADC Value", "ADC Voltage (V)"])
        writer.writerows(zip(times, adc_values, adc_voltages))
    print(f"Data saved to {filename}")

# Plot both raw ADC values and converted voltage readings.
def plot():
    plt.plot(times, adc_values)
    plt.xlabel("Time (s)")
    plt.ylabel("ADC Value")
    plt.title("ADC Value vs Time")
    plt.grid(True)

    plt.show()
    plt.plot(times, adc_voltages)
    plt.xlabel("Time (s)")
    plt.ylabel("ADC Voltage (V)")
    plt.title("ADC Voltage vs Time")
    plt.grid(True)

    plt.show()

# Open the serial port and clear old incoming bytes.
try:
    RX = serial.Serial(PORT, BAUD_RATE, timeout=1)
    RX.reset_input_buffer()

except Exception as e:
    print(e)

# Keep reading serial data continuously.
while True:
    data = RX.readline().decode("ANSI").strip()
    print(data)

    # Start a new capture when the mode marker appears.
    if "Mode 1 Start" in data:
        adc_values.clear()
        adc_voltages.clear()
        times.clear()
        start_time = time.perf_counter()

        # Read samples until the capture ends.
        while True:
            data = RX.readline().decode("ANSI").strip()

            try:
                value = int(data, 16)

                # Convert each ADC reading to a voltage.
                voltage = value * 3.3 / 1023
                adc_voltages.append(round(voltage, 3))

                # Record timing for each sample.
                timestamp = time.perf_counter() - start_time
                times.append(round(timestamp, 3))

                print(f"{timestamp}, {data}, {voltage}")
                
            except Exception:
                pass

            # End the capture and save/plot the results.
            if "Mode 1 End" in data:
                print("Mode 1 End")
                save_data()
                plot()
                break

            try:
                # Store the raw ADC integer values for the CSV/plot.
                adc_values.append(int(data, 16))
                
            except ValueError:
                pass
   

