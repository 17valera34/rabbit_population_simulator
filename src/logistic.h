#pragma once

// Parameters for a single logistic growth simulation
struct logistic_task
{
    double capacity;        // Maximum population
    double initial_value;   // Initial population
    double gr_rate;         // Growth rate
    double dt;              // Time step
    int simulation_max;     // Total simulation time
};

// Buffer to store simulation results and output file paths
struct logistic_buffer
{
    double *population;     // Array of population values
    double *time;           // Array of corresponding time points
    int size;               // Total allocated size
    int head;               // Number of recorded points
    char *file_out_csv;     // CSV output file path
    char *file_out_png;     // PNG output file path
};

// Run the logistic simulation based on command-line arguments
struct logistic_buffer *logistic_simulation(int argc, char *argv[]);
