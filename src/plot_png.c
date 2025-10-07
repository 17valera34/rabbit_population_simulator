#include "plot_png.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Generate CSV file and PNG plot from simulation buffer
int create_csv_png(struct logistic_buffer *buf)
{
    if (!buf->file_out_csv) return 1;

    // Write simulation data to CSV
    FILE *f = fopen(buf->file_out_csv, "w");
    if (!f) { perror("fopen"); return 1; }
    for (int i = 0; i < buf->head; i++)
        fprintf(f, "%.3f %.3f\n", buf->time[i], buf->population[i]);
    fclose(f);

    // Create PNG plot using gnuplot
    FILE *gp = popen("gnuplot", "w");
    if (!gp) { perror("popen"); return 1; }

    fprintf(gp,
        "set terminal pngcairo size 800,600 background 'black'\n"
        "set output '%s'\n"
        "set title 'Rabbit Population' textcolor rgb 'white'\n"
        "set xlabel 'Time' textcolor rgb 'white'\n"
        "set ylabel 'Population' textcolor rgb 'white'\n"
        "set grid lc rgb '#555555' lt 1\n"
        "set border lc rgb 'white'\n"
        "plot '%s' using 1:2 with linespoints lc rgb 'green' lw 1 pt 0 title 'Growth Curve'\n"
        "unset output\n",
        buf->file_out_png, buf->file_out_csv);

    fflush(gp);
    pclose(gp);

    return 0;
}
