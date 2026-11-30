# Python instructions
## Setup

Install Python, connect the board, and make sure its firmware is running. In a terminal opened in this project folder, install the required packages (Pyserial and Matplotlib):

```bash
pip install -r requirements.txt
```

In `project2_main.py`, set `PORT` to the your serial port if it is not `COM9`. The baud rate is set to `4800`. And remove the Group5.csv file if it already exists.

## Run

Start the logger from the project folder:

```bash
python project2_main.py
```

Press the board's UART start button (PB3) to start or stop collecting data (will automatically stop after 1 minute). When the capture stops, the script displays the plots and saves the samples to `Group5.csv` in the current folder.
