import pandas as pd
import matplotlib.pyplot as plt
import io

# --- Step 1: Input the data from your screenshot ---
# The data is structured for easy reading with pandas.
csv_data = """Schedule_Type,Chunk_Size,Execution_Time
static,1,0.048000
static,100,0.015000
static,10000,0.023000
static,100000,0.019000
static,1000000,0.020000
dynamic,1,0.535000
dynamic,100,0.020000
dynamic,10000,0.015000
dynamic,100000,0.014000
dynamic,1000000,0.019000"""

# --- Step 2: Read the data using pandas ---
data = pd.read_csv(io.StringIO(csv_data))

# --- Step 3: Create the plot ---
plt.figure(figsize=(10, 7))

# Group the data by the schedule type and plot each one as a separate line
for schedule_type, group in data.groupby('Schedule_Type'):
    plt.plot(group['Chunk_Size'], group['Execution_Time'], marker='o', linestyle='-', label=schedule_type)

# --- Step 4: Add labels, title, and set the X-axis to a log scale ---
plt.title("STATIC vs. DYNAMIC Scheduling Performance")
plt.xlabel("Chunk Size (Logarithmic Scale)")
plt.ylabel("Execution Time (seconds)")
plt.xscale('log')  # Use a log scale for the x-axis for better visualization
plt.grid(True, which="both", ls="--")
plt.legend(title="Schedule Type")

# --- Step 5: Display the graph ---
plt.show()