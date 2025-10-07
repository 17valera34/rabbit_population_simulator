#include "logistic.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

/// @brief Global buffer for storing simulation results (used for simplicity).
static struct logistic_buffer buf;

/**
 * @brief Computes a population sample using the logistic growth model.
 *
 * Formula: N(t) = K / (1 + A * exp(-r * t))
 *
 * @param lt     Pointer to the logistic model parameters.
 * @param A      Constant defined by initial conditions.
 * @param time   Current time value.
 * @return       Population at time t.
 */
static double get_sample(struct logistic_task *lt, double A, double time)
{
    return lt->capacity / (1.0 + A * exp(-lt->gr_rate * time));
}

/**
 * @brief Runs the logistic growth simulation.
 *
 * Parses command-line arguments, computes population dynamics,
 * and fills the global buffer for CSV and PNG plotting.
 *
 * Supported arguments:
 *   -K <capacity>       Carrying capacity (maximum population)
 *   -N <initial>        Initial population value
 *   -r <rate>           Growth rate
 *   -d <dt>             Time step
 *   -I <time_max>       Total simulation time
 *   -o <out.csv>        Output CSV file
 *   -p <out.png>        Output PNG file
 *
 * @param argc  Number of command-line arguments.
 * @param argv  Argument list.
 * @return      Pointer to the filled logistic_buffer, or NULL on error.
 */
struct logistic_buffer *logistic_simulation(int argc, char *argv[])
{
    struct logistic_task lt = {0};
    int opt;

    // --- Parse command-line options ---
    while ((opt = getopt(argc, argv, "K:N:r:d:I:o:p:")) != -1)
    {
        switch (opt)
        {
            case 'K': lt.capacity = atoi(optarg); break;
            case 'N': lt.initial_value = atof(optarg); break;
            case 'r': lt.gr_rate = atof(optarg); break;
            case 'd': lt.dt = atof(optarg); break;
            case 'I': lt.simulation_max = atoi(optarg); break;
            case 'o': buf.file_out_csv = optarg; break;
            case 'p': buf.file_out_png = optarg; break;
            default:
                fprintf(stderr,
                        "Usage: %s -K <capacity> -N <initial> -r <rate> -d <dt> "
                        "-I <simulation_time> -o <out.csv> -p <out.png>\n",
                        argv[0]);
                return NULL;
        }
    }

    // --- Check required arguments ---
    if (!buf.file_out_csv || !buf.file_out_png)
    {
        fprintf(stderr, "Both -o <csv_file> and -p <png_file> must be provided\n");
        return NULL;
    }

    // --- Allocate memory for time and population arrays ---
    int steps = (int)(lt.simulation_max / lt.dt) + 1;
    buf.population = malloc(steps * sizeof(double));
    buf.time = malloc(steps * sizeof(double));
    if (!buf.population || !buf.time)
    {
        free(buf.population);
        free(buf.time);
        buf.population = buf.time = NULL;
        return NULL;
    }

    buf.size = steps;
    buf.head = 0;

    // --- Run the simulation loop ---
    double A = (lt.capacity - lt.initial_value) / lt.initial_value;
    for (double time = 0; time < lt.simulation_max && buf.head < buf.size; time += lt.dt)
    {
        buf.population[buf.head] = get_sample(&lt, A, time);
        buf.time[buf.head++] = time;
    }

    return &buf;
}
