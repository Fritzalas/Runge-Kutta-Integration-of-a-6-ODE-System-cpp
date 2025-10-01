# rk3 – Runge–Kutta Integration of a 6-ODE System

## Overview

This program solves a system of **6 coupled ODEs** using the **Runge–Kutta method** (via the [RKSuite Fortran library](https://www.cs.toronto.edu/~na/RKSUITE/)).
It integrates the equations of motion for three coordinates and three velocities, and writes results (time, state, and energy) to `rk3.dat`.

The code is written in **C++**, with calls to **Fortran subroutines** for adaptive step-size control and integration.

---

## Files

* `rk3.cpp` – Main driver: sets up simulation, reads input, writes output.
* `rk3_g.cpp` – Defines the system of ODEs and energy function.
* `rk3.h` – Header containing global parameters and RKSuite constants.
* `rksuite/rksuite.f` – Fortran RKSuite source (must be compiled and linked).

---

## Compilation

You need both **gfortran** and **g++** installed.

```bash
# Compile RKSuite Fortran library
gfortran -c rksuite/rksuite.f

# Compile and link C++ + Fortran
g++ rk3.cpp rk3_g.cpp rksuite.o -o rk3 -lgfortran
```

---

## Usage

Run the program:

```bash
./rk3
```

You will be prompted for:

1. Coupling constants `k1, k2, k3, k4`
2. Number of steps, initial time `T0`, final time `TF`
3. Initial positions `X10, X20, X30`
4. Initial velocities `V10, V20, V30`

Example input:

```
1.0 0.1 0.0 0.0
1000 0.0 10.0  1.0 0.0 0.0  0.0 1.0 0.0
```

---

## Output

Results are written to **`rk3.dat`** with the following columns:

```
t   X1   X2   X3   V1   V2   V3   Energy
```

Each row corresponds to one integration step.

---

## ODE System

The system describes 3 second-order ODEs:

* Velocities:
  [
  \frac{dx_i}{dt} = v_i
  ]

* Accelerations:
  [
  \frac{dv_1}{dt} = -k_2 v_1, \quad
  \frac{dv_2}{dt} = -k_2 v_2, \quad
  \frac{dv_3}{dt} = -k_2 v_3 - k_1
  ]

* Energy:
  [
  E = \tfrac{1}{2}(v_1^2 + v_2^2 + v_3^2) + k_1 x_3
  ]

---

## Notes

* The integration uses **RKSuite** with method = 2 (Runge–Kutta with adaptive step size).
* Tolerance and thresholds are set inside the program (`TOL = 5e-6`).
* Output precision is set to 16 digits.
