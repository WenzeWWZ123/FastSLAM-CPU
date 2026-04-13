# 🚀 FastSLAM-CPU

**A Lightweight Monocular SLAM System for CPU-Only Environments**

---

## 📌 Overview

**FastSLAM-CPU** is a lightweight, CPU-optimized monocular SLAM (visual odometry) system implemented in **C++ (OpenCV)**.
It demonstrates that real-time camera motion estimation and trajectory reconstruction can be achieved **without GPU acceleration**.

The system focuses on simplicity, efficiency, and reproducibility, making it ideal for:

* 🎓 Education and teaching
* 🤖 Robotics prototyping
* 💻 Low-resource environments (CPU-only devices)

---

## 📊 Results

<p align="center">
  <img src="trajectory.png" width="45%"/>
  <img src="slam_fps_plot.png" width="45%"/>
</p>

<p align="center">
  <em>Left: Estimated 3D camera trajectory. Right: Frame processing performance (FPS).</em>
</p>

* ✔ Stable trajectory reconstruction
* ✔ Consistent performance on CPU-only systems
* ⚠️ FPS depends on hardware and logging setup

---

## ✨ Key Features

* ⚡ **CPU-only SLAM pipeline** (no GPU required)
* 👁️ **ORB feature extraction (1000 features/frame)**
* 🔗 **Robust feature matching** (kNN + Lowe ratio test + distance filtering)
* 🎯 **RANSAC-based outlier rejection**
* 📐 **Pose estimation using Essential Matrix**
* 🧭 **Real-time trajectory reconstruction**
* 📊 **FPS logging and performance analysis**
* 🧪 **Visualization tools (2D / 3D trajectory)**

---

## 🧠 SLAM Pipeline

```
RGB Frame → ORB Features → Feature Matching → RANSAC Filtering → Pose Estimation → Trajectory Update
```

---

## 📂 Project Structure

```
FastSLAM-CPU/
│── main.cpp
│── CMakeLists.txt
│── README.md
│
├── 3D_visualize.py
├── evaluate_slam_log.py
├── plot_trajectory.py
├── generate_report.py
│
├── output/                     # Runtime outputs (ignored in Git)
├── rgbd_dataset_freiburg1_xyz # Dataset (not included in repo)
│
├── trajectory.png             # Example result
├── slam_fps_plot.png          # Example result
```

---

## ⚙️ Requirements

* C++17
* OpenCV (>= 4.x)
* CMake (>= 3.10)
* Python 3

Optional:

* vcpkg (recommended)

---

## 🚀 Quick Start

### 1. Clone Repository

```bash
git clone https://github.com/your-username/FastSLAM-CPU.git
cd FastSLAM-CPU
```

---

### 2. Install Dependencies (vcpkg)

```bash
git clone https://github.com/microsoft/vcpkg
cd vcpkg
bootstrap-vcpkg.bat   # Windows

vcpkg install opencv fmt
```

---

### 3. Build

```bash
mkdir build
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=YOUR_VCPKG_PATH/scripts/buildsystems/vcpkg.cmake
cmake --build .
```

---

### 4. Dataset Setup

Download TUM RGB-D dataset:

👉 https://vision.in.tum.de/data/datasets/rgbd-dataset/download

Use:

```
freiburg1_xyz
```

Place it like:

```
FastSLAM-CPU/
├── rgbd_dataset_freiburg1_xyz/
│   └── rgb/
```

---

### 5. Configure Path

Edit in `main.cpp`:

```cpp
std::string image_folder = "rgbd_dataset_freiburg1_xyz/rgb/";
```

---

### 6. Run

```bash
./MySLAMProject
```

(Windows)

```bash
MySLAMProject.exe
```

---

## 📊 Visualization

### FPS

```bash
python evaluate_slam_log.py
```

---

### Trajectory

```bash
python plot_trajectory.py
```

---

### 3D Visualization

```bash
python 3D_visualize.py
```

---

## 📈 Example Results

* ✔ Real-time CPU performance
* ✔ Stable trajectory reconstruction
* ✔ Robust feature matching

⚠️ Results vary depending on hardware

---

## ⚠️ Important Notes

* ❌ Do NOT upload dataset to GitHub
* ❌ Do NOT upload output/ folder
* ✔ Use `.gitignore`

---

## ⚠️ Limitations

* No loop closure → drift
* Monocular → no absolute scale
* Sensitive to low-texture scenes

---

## 🚧 Future Work

* Loop closure
* Visual-inertial SLAM
* Embedded deployment
* Depth estimation

---

## 📜 License

MIT License

---

## 🙌 Acknowledgements

* OpenCV
* TUM RGB-D Dataset

---

## ⭐ Star this repo if you like it!
