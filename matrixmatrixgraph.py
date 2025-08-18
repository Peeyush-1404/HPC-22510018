import pandas as pd
import matplotlib.pyplot as plt
import io

# --- Step 1: Input the data from all your program runs ---
# Data is for a 1024x1024 matrix
csv_data = """Threads,Execution_Time
1,3.471000
2,1.703000
4,1.047000
8,0.688000
16,0.921000"""

# --- Step 2: Read the data and calculate speedup ---
data = pd.read_csv(io.StringIO(csv_data))
# Calculate speedup based on the 1-thread (sequential) time
time_sequential = data['Execution_Time'][0]
data['Speedup'] = time_sequential / data['Execution_Time']

print("--- Performance and Speedup Data ---")
print(data)

# --- Step 3: Create the dual-axis plot ---
fig, ax1 = plt.subplots(figsize=(10, 7))

# Plot Execution Time on the primary Y-axis (left)
color = 'tab:blue'
ax1.set_xlabel('Number of Threads')
ax1.set_ylabel('Execution Time (seconds)', color=color)
ax1.plot(data['Threads'], data['Execution_Time'], color=color, marker='o', label='Execution Time')
ax1.tick_params(axis='y', labelcolor=color)
ax1.grid(True, linestyle='--')

# Create a secondary Y-axis (right) that shares the same X-axis
ax2 = ax1.twinx()
color = 'tab:red'
ax2.set_ylabel('Speedup (T1 / TN)', color=color)
ax2.plot(data['Threads'], data['Speedup'], color=color, marker='x', linestyle='--', label='Speedup')
ax2.tick_params(axis='y', labelcolor=color)

# --- Step 4: Add title and legend ---
plt.title('Performance & Speedup of Matrix Multiplication (1024x1024)')
fig.tight_layout() # Adjust plot to prevent labels from overlapping
fig.legend(loc='upper right', bbox_to_anchor=(0.9, 0.9)) # Create a single legend for both lines
plt.xticks(data['Threads'])

# --- Step 5: Display the graph ---
plt.show()