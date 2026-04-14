# 🚀 Warp Field Simulator

Simulation and visualization of a warp bubble inspired by the Alcubierre drive concept.

This project demonstrates how spacetime distortion can be approximated and visualized using a simplified model derived from general relativity.

---

## 🧠 Overview

The idea is based on the concept of the
Alcubierre drive — a theoretical solution of the Einstein field equations that allows faster-than-light travel by distorting spacetime.

Instead of moving an object through space, the model simulates:

* contraction of space in front of the ship
* expansion of space behind it

This project implements a **2D approximation** of such a warp field.

---

## 🎥 Demo

![Warp Demo](assets/demo.gif)

> If the GIF does not load, check the assets folder.

---

## 🔬 Features

* 2D warp field simulation
* Real-time visualization (heatmap)
* Moving warp bubble
* Configurable parameters:

  * bubble radius
  * field intensity
  * sharpness (sigma)

---

## 🧪 Physics Model (Simplified)

The simulation uses a simplified scalar field instead of full spacetime metrics.

Warp velocity field:

v(x) = v_s * f(r)

Where:

* v_s — warp bubble velocity
* r — distance from the ship
* f(r) — shaping function

The shaping function:

f(r) = (tanh(σ(r + R)) - tanh(σ(r - R))) / (2 * tanh(σR))

---

## ⚠️ Limitations

This is **not a physically accurate simulation** of general relativity.

Limitations:

* No tensor calculations
* No real spacetime metric solving
* No energy-momentum tensor
* No causality constraints

The goal is **intuitive visualization**, not precise physics.

---

## 🛠️ Tech Stack

* C++
* SDL2 (Simple DirectMedia Layer)
* CMake
* Linux (tested on Ubuntu 24.04)

---

## ⚙️ Build & Run

### Install dependencies

```bash
sudo apt update
sudo apt install build-essential cmake libsdl2-dev
```

### Build

```bash
git clone https://github.com/YOUR_USERNAME/warp-field-simulator.git
cd warp-field-simulator

mkdir build && cd build
cmake ..
make
```

### Run

```bash
./warp
```

---

## 🎮 Controls (planned / optional)

* WASD — move ship
* Q/E — adjust bubble radius
* Z/X — adjust field intensity

---

## 📁 Project Structure

```
src/        - core logic and rendering
include/    - headers
assets/     - demo media
docs/       - additional documentation
```

---

## 🧠 Why this project?

This project explores:

* spatial field modeling
* real-time simulation
* visualization of abstract physics concepts

It also serves as a foundation for:

* geospatial data visualization
* probabilistic field mapping (e.g., OSINT systems)

---

## 🔮 Future Improvements

* Particle system (geodesic approximation)
* GPU acceleration (OpenGL)
* Interactive UI controls
* Energy density visualization
* Integration with real-world maps

---

## 🤝 Contributing

Pull requests are welcome.

For major changes, please open an issue first to discuss what you would like to change.

---

## 📜 License

MIT License

---

## ⭐ Acknowledgments

Inspired by theoretical work on warp drives and spacetime metrics in general relativity.
