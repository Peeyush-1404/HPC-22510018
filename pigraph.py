import pandas as pd
import matplotlib.pyplot as plt
import io

# --- Data Block 1: From your output "Performance vs. Data Size" ---
# (Threads fixed at 7)
csv_data_vs_size = """Data_Size,Execution_Time
5000000,0.004000
200000000,0.110000
1000000000,0.535000"""

# Read the first dataset
data_vs_size = pd.read_csv(io.StringIO(csv_data_vs_size))

# --- Graph 1: Performance vs. Data Size ---
plt.figure(figsize=(9, 6))
plt.plot(data_vs_size['Data_Size'], data_vs_size['Execution_Time'], marker='o', linestyle='-')

# --- Updated Labels for Graph 1 ---
plt.title("Pi Calculation: Performance vs. Data Size (Threads Fixed at 7)")
plt.xlabel("Data Size (Number of Integration Steps)")
plt.ylabel("Execution Time (seconds)")

plt.grid(True)
plt.ticklabel_format(style='sci', axis='x', scilimits=(0,0))
print("Displaying Graph 1: Performance vs. Data Size...")
plt.show()


# --- Data Block 2: From your output "Performance vs. Threads" ---
# (Data Size fixed at 1,000,000,000)
csv_data_vs_threads = """Threads,Execution_Time
1,2.335000
2,1.212000
4,0.754000"""

# Read the second dataset
data_vs_threads = pd.read_csv(io.StringIO(csv_data_vs_threads))

# --- Graph 2: Performance vs. Number of Threads ---
plt.figure(figsize=(9, 6))
plt.plot(data_vs_threads['Threads'], data_vs_threads['Execution_Time'], marker='o', linestyle='-')

# --- Updated Labels for Graph 2 ---
plt.title("Pi Calculation: Performance vs. Threads (1 Billion Steps)")
plt.xlabel("Number of Threads")
plt.ylabel("Execution Time (seconds)")

plt.grid(True)
plt.xticks(data_vs_threads['Threads'])
print("\nDisplaying Graph 2: Performance vs. Threads...")
plt.show()