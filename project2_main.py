
import serial
import time
import matplotlib.pyplot as plt 
import csv

PORT = "COM9"
BAUD_RATE = 4800


# Store the most recent capture data for plotting and CSV export.
adc_values = []
LED_brightnesses = []
times = []

# Save the collected samples to a CSV file.
def save_data():
    filename = "Group5.csv"
    with open(filename, "w", newline="") as csv_file:
        writer = csv.writer(csv_file)
        writer.writerow(["Index", "Time (s)", "ADC Value", "LED brightness (%)"])
        writer.writerows((index, time_value, adc_value, brightness)
                        for index, (time_value, adc_value, brightness)
                        in enumerate(zip(times, adc_values, LED_brightnesses), start=1))
    print(f"Data saved to {filename}")

# Plot both raw ADC values and converted brightness readings.
def plot():
    plt.plot(times, adc_values)
    plt.xlabel("Time (s)")
    plt.ylabel("ADC Value")
    plt.title("ADC Value vs Time")
    plt.grid(True)

    plt.show()
    plt.plot(times, LED_brightnesses)
    plt.xlabel("Time (s)")
    plt.ylabel("LED brightness (%)")
    plt.title("LED brightness vs Time")
    plt.grid(True)

    plt.show()

# Open the serial port and clear old incoming bytes.
try:
    RX = serial.Serial(PORT, BAUD_RATE, timeout=1)
    RX.reset_input_buffer()

except Exception as e:
    print(e)
    RX = None

# Keep reading serial data continuously.
while RX is not None:
    data = RX.readline().decode("ascii", errors="replace").strip()
    print(data)

    # Start a new capture when the mode marker appears.
    if "UART Start" in data:
        adc_values.clear()
        LED_brightnesses.clear()
        times.clear()
        start_time = time.perf_counter()

        # Read samples until the capture ends.
        while True:
            data = RX.readline().decode("ascii", errors="replace").strip()

            if "UART Stop" in data:
                print("UART Stop")
                save_data()
                plot()
                break

            fields = data.split(",")
            if len(fields) == 2:
                try:
                    adc_value = int(fields[0].strip())
                    brightness = int(fields[1].strip())

                    adc_values.append(adc_value)
                    LED_brightnesses.append(brightness)

                    timestamp = round(time.perf_counter() - start_time, 3)
                    times.append(timestamp)

                    print(f"{timestamp}, {adc_value}, {brightness}")
                except ValueError:
                    pass
   

