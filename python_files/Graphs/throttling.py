import pandas as pd
import matplotlib.pyplot as plt

# 1. Load your two CSV benchmark files
# Replace with your actual file paths
df1 = pd.read_csv('C:/MYGITS/PYTHON/Graphs/fan_off.csv')
df2 = pd.read_csv('C:/MYGITS/PYTHON/Graphs/fan_on.csv')

# 2. Set up the figure and the first axis (Left Y-axis for Temperature)
fig, ax_temp = plt.subplots(figsize=(12, 6))

# Create the second axis sharing the same X-axis (Right Y-axis for Clock Speed)
ax_clock = ax_temp.twinx()

# 3. Plot Temperature on the Left Axis (Red tones)
# Adjust 'seconds', 'temperature', and 'clock speed' to match your exact CSV headers
line1 = ax_temp.plot(df1['seconds'], df1['temperature'], 
                     color='#ff4d4d', linestyle='-', linewidth=2, label='Run 1 Temp')
line2 = ax_temp.plot(df2['seconds'], df2['temperature'], 
                     color='#b30000', linestyle='--', linewidth=2, label='Run 2 Temp')

# 4. Plot Clock Speed on the Right Axis (Blue tones)
line3 = ax_clock.plot(df1['seconds'], df1['clock speed'], 
                      color='#3399ff', linestyle='-', linewidth=2, label='Run 1 Clock')
line4 = ax_clock.plot(df2['seconds'], df2['clock speed'], 
                      color='#004ea6', linestyle='--', linewidth=2, label='Run 2 Clock')

# 5. Label the axes and color-code them to match the data
ax_temp.set_xlabel('Time (seconds)', fontsize=12)
ax_temp.set_ylabel('Temperature ($^\circ\text{C}$)', color='#b30000', fontsize=12)
ax_clock.set_ylabel('Clock Speed ($\text{GHz}$)', color='#004ea6', fontsize=12)

# Set the tick parameters to match the axis colors
ax_temp.tick_params(axis='y', labelcolor='#b30000')
ax_clock.tick_params(axis='y', labelcolor='#004ea6')

# 6. Combine the legends from both axes into one neat box
all_lines = line1 + line2 + line3 + line4
all_labels = [l.get_label() for l in all_lines]
ax_temp.legend(all_lines, all_labels, loc='upper left', frameon=True, facecolor='white', edgecolor='none')

# 7. Add styling and grid lines
plt.title('CPU Throttling Benchmark Comparison', fontsize=14, fontweight='bold', pad=15)
ax_temp.grid(True, linestyle=':', alpha=0.6)  # Grid aligns with the left axis to prevent clutter

# 8. Optimize layout and save the visualization
plt.tight_layout()
plt.savefig('cpu_throttling_benchmark.png', dpi=300)