import pandas as pd
import matplotlib.pyplot as plt

# Read CSV file
df = pd.read_csv('res.csv')

patterns = df['Pattern'].unique()
algorithms = df['Algorithm'].unique()


fig, axes = plt.subplots(len(patterns), 1, figsize=(10, 5*len(patterns)))
if len(patterns) == 1:
    axes = [axes]


for idx, pattern in enumerate(patterns):
    pattern_data = df[df['Pattern'] == pattern]
    for algo in algorithms:
        algo_data = pattern_data[pattern_data['Algorithm'] == algo]
        axes[idx].plot(algo_data['n'], algo_data['Time(ms)'], marker='o', label=algo)
    
    axes[idx].set_title(f'Performance for {pattern} Input')
    axes[idx].set_xlabel('Number of Elements (n)')
    axes[idx].set_ylabel('Execution Time (ms)')
    axes[idx].legend()
    axes[idx].grid(True)

plt.tight_layout()
plt.savefig('sorting_performance.png')
plt.show()