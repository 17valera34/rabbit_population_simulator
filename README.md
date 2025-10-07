# Rabbit Population Logistic Growth Simulator (C + Gnuplot)

A simple C program simulating logistic population growth with user-defined parameters and automatically generating a plot using **Gnuplot**.  
The project demonstrates working with arrays, structures, command-line arguments, and interacting with external tools from C.

---

## Features

- Simulates logistic growth based on main model parameters.
- Saves simulation results to a `.csv` file.
- Generates a `.png` plot on a dark background.
- Predefined presets (`slow`, `fast`, `overshoot`) available via `make run_all`.
- Fully automatic generation of results without manual steps.

---

Build and Run

make            # build the project
make run        # run one preset example (slow)
make run_all    # run all three scenarios
make clean      # clean build files

Command-line Arguments:

-K        Carrying capacity (maximum population)       Example: -K 1000
-N        Initial population                           Example: -N 5
-r        Growth rate                                  Example: -r 0.05
-d        Time step                                    Example: -d 0.1
-I        Maximum simulation time                      Example: -I 200
-o        Output CSV file name                          Example: -o examples/test.csv
-p        Output PNG file name                          Example: -p examples/test.png

Example manual run:

./main -K 1000 -N 5 -r 0.05 -d 0.1 -I 200 -o examples/slow_growth.csv -p examples/slow_growth.png

---

Example Output Files

After running make run_all, the following files are created automatically:

examples/
├── slow_growth.csv
├── slow_growth.png
├── fast_growth.csv
├── fast_growth.png
├── overshoot.csv
└── overshoot.png

Example Plot

(Insert slow_growth.png screenshot here)


---

Model Description

The program uses the classical logistic growth model:

N(t) = K / (1 + A * e^(-r * t))

Where:

K — carrying capacity  
r — growth rate  
A = (K - N₀) / N₀  
N₀ — initial population

Project Ideas

- Compare with exponential growth model.  
- Implement interactive CLI for choosing scenarios.  
- Automatically create the examples/ directory if it doesn’t exist.  
- Show legend and key parameters (K, r, N₀) on the plot.

Dependencies

- Compiler: gcc  
- Visualization: Gnuplot (must be installed on the system)

Author and Purpose

This project was created to practice:

- Working with pointers and structures  
- Passing data between modules  
- Integrating C programs with external tools via popen()
