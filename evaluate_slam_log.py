import matplotlib.pyplot as plt
import numpy as np

# Path to the SLAM output log file
log_file_path = "slam_output_log.txt"

# Lists to store frame indices and processing times
frame_indices = []
frame_times = []

# Read the log file
with open(log_file_path, 'r') as file:
    for line in file:
        if line.startswith("Frame"):
            parts = line.strip().split(":")
            frame_num = int(parts[0].split()[1])
            frame_time = float(parts[1].replace('s', ''))
            frame_indices.append(frame_num)
            frame_times.append(frame_time)

# Convert times to FPS
fps_values = [1.0 / t if t > 0 else 0 for t in frame_times]

# Plotting FPS over time
plt.figure(figsize=(10, 5))
plt.plot(frame_indices, fps_values, label="FPS", color="blue")
plt.xlabel("Frame Number")
plt.ylabel("Frames Per Second (FPS)")
plt.title("SLAM Frame Processing Performance")
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig("slam_fps_plot.png")  # Save the figure
plt.show()

# Print basic stats
print(f"Total Frames: {len(frame_indices)}")
print(f"Average FPS: {np.mean(fps_values):.2f}")
