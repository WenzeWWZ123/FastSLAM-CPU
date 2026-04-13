import numpy as np
import matplotlib.pyplot as plt
from mpl_toolkits.mplot3d import Axes3D

# Load trajectory data from the camera_trajectory.txt file
trajectory_file = "camera_trajectory.txt"

# Load only the 3D coordinates (x, y, z) from each line
positions = np.loadtxt(trajectory_file, usecols=(1, 2, 3))

# Split into x, y, z
x = positions[:, 0]
y = positions[:, 1]
z = positions[:, 2]

# Plotting the trajectory
fig = plt.figure(figsize=(10, 7))
ax = fig.add_subplot(111, projection='3d')

ax.plot(x, y, z, label='Camera Trajectory', linewidth=2, color='blue')
ax.scatter(x[0], y[0], z[0], color='green', label='Start', s=50)
ax.scatter(x[-1], y[-1], z[-1], color='red', label='End', s=50)

ax.set_title("3D SLAM Camera Trajectory")
ax.set_xlabel("X (meters)")
ax.set_ylabel("Y (meters)")
ax.set_zlabel("Z (meters)")
ax.legend()

plt.tight_layout()
plt.show()
