import pandas as pd
import matplotlib.pyplot as plt
import io

# --- Step 1: Input the data from your program's output ---
# This data is transcribed from your text into a CSV format.
csv_data = """Matrix_Size,Threads,Execution_Time
250,1,0.001000
250,2,0.001000
250,4,0.000000
250,8,0.001000
500,1,0.001000
500,2,0.001000
500,4,0.001000
500,8,-0.000000
750,1,0.004000
750,2,0.001000
750,4,0.001000
750,8,0.002000
1000,1,0.006000
1000,2,0.002000
1000,4,0.002000
1000,8,0.003000
2000,1,0.015000
2000,2,0.007000
2000,4,0.005000
2000,8,0.005000"""

# --- Step 2: Read the data using pandas ---
data = pd.read_csv(io.StringIO(csv_data))

# --- Step 3: Create the multi-line plot ---
plt.figure(figsize=(10, 7))

# Group the data by matrix size to plot each as a separate line
for size, group in data.groupby('Matrix_Size'):
    # Find the sequential time (1 thread) for this specific size
    time_sequential = group[group['Threads'] == 1]['Execution_Time'].iloc[0]
    
    # Calculate speedup for this group
    # Important: Handle cases where parallel time is zero or negative to avoid errors
    group['Speedup'] = group.apply(
        lambda row: time_sequential / row['Execution_Time'] if row['Execution_Time'] > 0 else 0,
        axis=1
    )
    
    plt.plot(group['Threads'], group['Speedup'], marker='o', linestyle='-', label=f'{size} x {size}')

# --- Step 4: Add labels and title for clarity ---
plt.title("Speedup vs. Number of Threads for Various Matrix Sizes")
plt.xlabel("Number of Threads")
plt.ylabel("Speedup (T1 / TN)")
plt.grid(True)
plt.legend(title="Matrix Size")
plt.xticks([1, 2, 4, 8]) # Set x-axis ticks to be the thread counts

# --- Step 5: Display the graph ---
plt.show()