#include <stdio.h>
#include <stdlib.h>
#include "logistic.h"
#include "plot_png.h"

int main(int argc, char *argv[])
{
    // Run logistic simulation with command-line parameters
    struct logistic_buffer *buf = logistic_simulation(argc, argv);
    if(!buf) {
        return 1;
    }

    // Generate CSV and PNG plot
    if(create_csv_png(buf) != 0) {
        return 1;
    }

    // Free allocated memory
    free(buf->population);
    free(buf->time);
    buf->population = NULL;
    buf->time = NULL;

    return 0;
}


