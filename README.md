# 🪐 N-Body Gravity Simulations

```text
     .  *     *  .
  *       .       *
 .      O      .
  *       .       *
     .  *     *  .
```
Witness the dance of celestial bodies! This repo explores the n-body problem, demonstrating how multiple objects interact via gravity.

### 🚀 What's Inside?
*   `nbody_sim_c/`: High-performance C simulation.
*   `nbody_sim_3d/`: Web-based 3D visualization.

### 🛠️ How to Spin Up

**The C Simulation (`nbody_sim_c`)**
```bash
cd nbody_sim_c
make
./nbody_sim
```

**The 3D Web Visualizer (`nbody_sim_3d`)**
Host it locally to see the stars align:
```bash
cd nbody_sim_3d
python3 -m http.server 8000
```
Navigate to `http://localhost:8000` in your browser.
