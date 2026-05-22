# Karambola: A Journey into Minkowski Tensors
## A Comprehensive Guide for Morphometry and Shape Analysis

---

### Preface: Why Shape Matters
In the physical sciences, we are often confronted with complex shapes: the branching of a lung, the porous structure of a bone, or the chaotic arrangement of grains in a sandpile. To understand these systems, we need more than just a picture; we need **measures**.

**Karambola** is a tool designed to provide those measures. It computes the "Minkowski functionals and tensors"—a set of mathematical tools that quantify the volume, surface area, and, crucially, the *orientation* and *anisotropy* of 3D shapes.

---

## Chapter 1: The Foundations of Shape

### 1.1 The Four Scalar Functionals
Before we look at complex tensors, we must understand the four "Minkowski Functionals" for a 3D object. Imagine a solid object $K$:

1.  **$W_0$ (Volume):** How much space does it fill?
2.  **$W_1$ (Surface Area):** How much "skin" does it have?
3.  **$W_2$ (Mean Curvature):** If you sum up the "curviness" of the surface (like the ridges on a mountain), what do you get?
4.  **$W_3$ (Euler Characteristic):** This tells us about the topology. Is it one solid piece? Does it have holes (like a donut) or cavities?

In Karambola, these are referred to as `w000`, `w100`, `w200`, and `w300`.

### 1.2 From Scalars to Tensors
While scalars tell us "how much," they don't tell us "which way." If you stretch a sphere into a long cigar shape, its volume might stay the same, but it now has a preferred direction. 

**Minkowski Tensors** extend the basic functionals to capture this directional information. They allow us to answer questions like:
*   Is the structure aligned along a specific axis?
*   Is the shape "flat" like a pancake or "long" like a needle?

---

## Chapter 2: The Digital Mesh

### 2.1 Representing Surfaces
Computers cannot easily represent perfectly smooth spheres. Instead, we use a **Triangulated Surface Mesh**. This is a collection of flat triangles that "shrink-wrap" the shape.

Karambola reads two primary formats:
*   **.off (Object File Format):** A simple list of vertices and faces.
*   **.poly:** A format often used in mesh generation (like TetGen).

### 2.2 Labels and Components
Often, a mesh contains multiple objects or regions. Karambola allows you to "label" triangles. This means you can calculate the Minkowski tensors for the *entire* system, or for each labeled component individually—essential for analyzing multi-phase materials or individual grains.

---

## Chapter 3: Using Karambola

### 3.1 First Steps: Installation
Karambola is written in high-performance C++. To build it, you need a C++ compiler and the **GSL (GNU Scientific Library)**.

```bash
mkdir build && cd build
cmake ..
make
```

### 3.2 Your First Calculation
To analyze a simple box, you would run:

```bash
./karambola -i inputs/box.poly --nolabels
```

### 3.3 Interpreting the Output
Karambola creates a directory named `box_mink_val/`. Inside, you will find:
*   `w000.txt`: The volume.
*   `w020.txt`: The volume-based Minkowski tensor.
*   `eigen_w020.txt`: The eigenvalues of the tensor.

**Pro-Tip:** If the three eigenvalues in `eigen_w020.txt` are nearly equal, your shape is isotropic (like a sphere). If one is much larger than the others, your shape is elongated.

---

## Chapter 4: Advanced Analysis

### 4.1 Component-Wise Analysis
If your file has labels, use the `--labels` flag:
```bash
./karambola -i multi_grain.off --labels
```
This will generate results for every unique label found in the file, allowing you to study the distribution of shapes within a large assembly.

### 4.2 Surface Properties
Beyond tensors, Karambola outputs `surface_props.txt`. This contains metadata about your mesh: edge lengths and triangle areas. This is vital for "Sanity Checks"—if your shortest edge is $10^{-15}$, your mesh might be numerically unstable!

---

## Chapter 5: The Analytical Power of Minkowski Functionals

### 5.1 The "Differential Power": Why These Four?
A common question is: *Why do we only use these four functionals?* According to **Hadwiger’s Theorem**, any measure of a shape that is "nice" (technically: motion-invariant, additive, and continuous) must be a linear combination of these four Minkowski functionals.

This gives them immense **differential power**:
*   **Volume ($W_0$)** and **Surface Area ($W_1$)** capture the "Bulk" and "Interface" of the system.
*   **Curvages ($W_2, W_3$)** capture the "Detail" and "Interconnectivity." 

By looking at the *ratios* of these functionals (e.g., $W_1^3 / W_0^2$), we can distinguish between a perfectly smooth sphere and a rough, "bumpy" particle of the same volume.

### 5.2 Important Applications
Minkowski analysis is used across a vast spectrum of scales:
*   **Cosmology:** Analyzing the Large Scale Structure (LSS) of the universe to see if the distribution of galaxies follows a "Gaussian Random Field."
*   **Materials Science:** Quantifying the anisotropy of porous foams, bone scaffolds, or soil samples.
*   **Biology:** Measuring the morphological changes in cells under stress or the branching complexity of lung airways.
*   **Physics:** Studying the phase transitions of fluids in porous media.

### 5.3 Limitations
While powerful, Karambola and Minkowski analysis have constraints:
*   **Mesh Sensitivity:** Because $W_2$ and $W_3$ depend on curvature and topology, they are highly sensitive to "noisy" meshes. A single stray triangle can change your Euler Characteristic ($W_3$) significantly.
*   **Resolution:** If your mesh is too coarse, the integrated curvature will be an approximation. Always perform a convergence study by refining your mesh.
*   **Self-Intersections:** Karambola assumes a clean, manifold surface. Meshes with self-intersecting faces or "non-manifold" edges may produce non-physical results.

### 5.4 Alternative Approaches
Minkowski Tensors are not the only way to measure shape. Depending on your problem, you might consider:
*   **Persistent Homology:** A tool from Topology that tracks how "holes" and "cavities" appear and disappear as you change the scale of analysis. Better for very noisy data.
*   **Fourier Descriptors:** Best for closed, star-shaped objects. It breaks the surface down into spherical harmonics.
*   **Medial Axis Transform:** Extracts the "skeleton" of a shape. Ideal for analyzing tubular or branching structures.

---

## Chapter 6: Exercises and Challenges

To master Minkowski analysis, try the following tasks using the files in the `test_suite/inputs/` directory.

### Exercise 6.1: The Isotropic Sphere
Run Karambola on `sphere.poly`. 
1. Look at the `eigen_w020.txt` file. 
2. Are the three eigenvalues approximately equal? 
3. Calculate the ratio of the largest to the smallest eigenvalue. How close is it to 1.0?

### Exercise 6.2: The Stretching Box
Compare `box_a=2_b=3_c=4.poly` and `schiefebox_a=2_b=3_c=4.poly`.
1. Both have the same volume ($W_0$). Does the surface area ($W_1$) change?
2. Look at the `w020` tensors. Which box shows higher anisotropy?

### Challenge: The Torus Topology
Analyze `torus_r=1_r=0.5.poly`. 
1. Check the value of `w300` (Euler Characteristic). 
2. For a solid ball, $\chi = 1$. For a torus, $\chi = 0$. Does Karambola confirm this?
3. What happens to the tensors if you "squash" the torus?

---

## Appendix: Mathematical Definitions
For the mathematically inclined, the Minkowski Tensors $W_k^{\,r,s}$ are defined as integrals over the surface and volume... [Refer to the website for full derivations].

---
*Created for students of Physics, Materials Science, and Geometry.*
