import numpy as np
import matplotlib.pyplot as plt

# Load trajectory
trajectory_file = 'camera_trajectory.txt'
data = np.loadtxt(trajectory_file)

x, y, z = data[:, 1], data[:, 2], data[:, 3]

fig = plt.figure(figsize=(8, 6))
ax = fig.add_subplot(111, projection='3d')
ax.plot(x, y, z, marker='o', linewidth=1, markersize=2)

ax.set_title('Camera Trajectory')
ax.set_xlabel('X')
ax.set_ylabel('Y')
ax.set_zlabel('Z')

plt.tight_layout()
plt.savefig('trajectory.png')
plt.show()
