import pandas as pd
import matplotlib.pyplot as plt
import io

# --- Data Block 1: Performance vs. Threads ---
# (Fixed Data Size at 200,000,000)
csv_data_vs_threads = """Threads,Execution_Time
1,0.698000
2,0.393000
4,0.207000"""

# Read the first dataset
data_vs_threads = pd.read_csv(io.StringIO(csv_data_vs_threads))

# --- Graph 1: Performance vs. Number of Threads ---
plt.figure(figsize=(9, 6)) # Create the first figure
plt.plot(data_vs_threads['Threads'], data_vs_threads['Execution_Time'], marker='o', linestyle='-')
plt.title("Performance vs. Number of Threads")
plt.xlabel("Number of Threads")
plt.ylabel("Execution Time (seconds)")
plt.grid(True)
plt.xticks(data_vs_threads['Threads'])
print("Displaying Graph 1: Performance vs. Threads...")
plt.show()


# --- Data Block 2: Performance vs. Data Size ---
# (Fixed Threads at 5)
csv_data_vs_size = """Data_Size,Execution_Time
100000,0.019000
5000000,0.009000
200000000,0.889000"""

# Read the second dataset
data_vs_size = pd.read_csv(io.StringIO(csv_data_vs_size))

# --- Graph 2: Performance vs. Data Size ---
plt.figure(figsize=(9, 6)) # Create the second figure
plt.plot(data_vs_size['Data_Size'], data_vs_size['Execution_Time'], marker='o', linestyle='-')
plt.title("Performance vs. Data Size (5 Threads)")
plt.xlabel("Data Size (Number of Elements)")
plt.ylabel("Execution Time (seconds)")
plt.grid(True)
# Use scientific notation for large numbers on the x-axis for readability
plt.ticklabel_format(style='sci', axis='x', scilimits=(0,0))
print("\nDisplaying Graph 2: Performance vs. Data Size...")
plt.show()