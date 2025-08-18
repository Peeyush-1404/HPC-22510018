import pandas as pd
import matplotlib.pyplot as plt
import io

# --- Data Block 1: From your output "Performance vs. Data Size" ---
# (Threads fixed at 8)
csv_data_vs_size = """Data_Size,Execution_Time
512,0.001000
1024,0.003000
2048,0.005000"""

# Read the first dataset
data_vs_size = pd.read_csv(io.StringIO(csv_data_vs_size))

# --- Graph 1: Performance vs. Data Size ---
plt.figure(figsize=(9, 6))
plt.plot(data_vs_size['Data_Size'], data_vs_size['Execution_Time'], marker='o', linestyle='-')

plt.title("Matrix-Vector: Performance vs. Data Size (8 Threads)")
plt.xlabel("Matrix Size (N x N)")
plt.ylabel("Execution Time (seconds)")
plt.grid(True)
plt.xticks(data_vs_size['Data_Size'])
print("Displaying Graph 1: Performance vs. Data Size...")
plt.show()


# --- Data Block 2: From your output "Performance vs. Threads" ---
# (Data Size fixed at 2048 x 2048)
csv_data_vs_threads = """Threads,Execution_Time,Speedup
1,0.015000,1.00
2,0.008000,1.87
4,0.005000,3.00
8,0.004000,3.75"""

# Read the second dataset
data_vs_threads = pd.read_csv(io.StringIO(csv_data_vs_threads))

# --- Graph 2: Speedup vs. Number of Threads ---
plt.figure(figsize=(9, 6))
plt.plot(data_vs_threads['Threads'], data_vs_threads['Speedup'], marker='o', linestyle='-')

plt.title("Matrix-Vector: Speedup vs. Threads (2048x2048 Matrix)")
plt.xlabel("Number of Threads")
plt.ylabel("Speedup (T1 / TN)")
plt.grid(True)
plt.xticks(data_vs_threads['Threads'])
print("\nDisplaying Graph 2: Speedup vs. Threads...")
plt.show()