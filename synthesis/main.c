#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "types.h"
#include <unistd.h>
#include <sys/ioctl.h>
#include <time.h>

//gcc main.c -lm -o main
//gcc -g -O0 main.c -lm -o main //debug symbols


#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void generate_normal_samples1d(sample1d* array, float mu, float sigma, int num_samples, int class) {
    printf("Generating %d samples1d from N(%.2f, %.2f) (mu, sigma)\n", num_samples, mu, sigma);
    for (int i = 0; i < num_samples; i += 2) {
        // 1. Generate two uniform random numbers in (0, 1]
        double u1 = ((double)rand() + 1.0) / ((double)RAND_MAX + 1.0);
        double u2 = ((double)rand() + 1.0) / ((double)RAND_MAX + 1.0);

        // 2. Box-Muller transform -> two independent N(0, 1) samples
        double radius = sqrt(-2.0 * log(u1));
        double angle  = 2.0 * M_PI * u2;

        double z0 = radius * cos(angle);
        double z1 = radius * sin(angle);

        // 3. Scale and shift from N(0, 1) to N(mu, sigma^2), then store as float
        array[i].features.x = (float)(mu + sigma * z0);
        array[i].class = class;

        // Guard against out-of-bounds write when num_samples is odd
        if (i + 1 < num_samples) {
            array[i + 1].features.x = (float)(mu + sigma * z1);
            array[i + 1].class = class;

        }
    }
}

void print_samples1d(sample1d* array, int num_samples) {
    printf("Samples1d:\n");
    for (int i = 0; i < num_samples; i++) {
        printf("%f ", array[i].features.x);
    }
    printf("\n");
}

// int get_terminal_width(void) {
//     struct winsize w;
//     if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == -1) {
//         return 80; // Fallback if stdout is piped/redirected
//     }
//     return w.ws_col;
// }


int save_samples1d_csv(const char* filename, sample1d* array, int num_samples) {
    FILE* fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Error opening CSV file");
        return -1;
    }

    // Header row
    fprintf(fp, "x,class\n");

    // Data rows
    for (int i = 0; i < num_samples; i++) {
        fprintf(fp, "%.6f,%d\n", array[i].features.x, array[i].class);
    }

    fclose(fp);
    return 0;
}

void plot_samples1d_gnuplot(const char* csv_filename, int num_samples, float mu, float sigma) {
    // On Windows, replace popen/pclose with _popen/_pclose
    FILE* gp = popen("gnuplot -persistent", "w");
    if (gp == NULL) {
        perror("Error launching gnuplot (is it installed and in your PATH?)");
        return;
    }

    fprintf(gp, "set datafile separator ','\n");
    fprintf(gp, "set title '1-D Samples vs Theoretical Gaussian (mu=%.2f, sigma=%.2f)'\n", mu, sigma);
    fprintf(gp, "set xlabel 'x'\n");
    fprintf(gp, "set ylabel 'Density'\n");
    fprintf(gp, "set grid\n");

    // Histogram binning setup (normalized so total area = 1, matching the PDF)
    fprintf(gp, "binwidth = %.4f\n", sigma / 3.0f);
    fprintf(gp, "bin(x, w) = w * floor(x / w) + w / 2.0\n");
    fprintf(gp, "set boxwidth binwidth * 0.9\n");
    fprintf(gp, "set style fill solid 0.4 border -1\n");

    // Theoretical Gaussian PDF
    fprintf(gp, "mu = %f\n", mu);
    fprintf(gp, "sigma = %f\n", sigma);
    fprintf(gp, "gauss(x) = (1.0 / (sigma * sqrt(2.0 * pi))) * exp(-0.5 * ((x - mu) / sigma)**2)\n");

    // Plot: 1) normalized histogram, 2) theoretical curve, 3) raw 1-D points colored by class along y=0
    fprintf(gp,
        "plot '%s' skip 1 using (bin($1, binwidth)):(1.0 / (%d * binwidth)) smooth freq with boxes title 'Histogram', "
        "gauss(x) with lines lw 2 lc rgb 'red' title 'Theoretical PDF', "
        "'%s' skip 1 using 1:(0):($2 + 1) with points pt 7 ps 1.2 lc variable title 'Samples (by class)'\n",
        csv_filename, num_samples, csv_filename
    );

    fflush(gp);
    pclose(gp);
}

int main(){
    srand((unsigned int)time(NULL)); // Seed the RNG once at program start
    char s[64];
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(s, sizeof(s), "samples1d_%Y-%m-%d_%H-%M-%S.csv", t);

    float mu = 2.0;      // Mean
    float sigma = 10.0;   // Standard deviation
    int num_samples = 500;
    sample1d samples_w1[num_samples];
    int w1=1;

    float mu2 = -2.0;      // Mean
    float sigma2 = 5.0;   // Standard deviation
    int num_samples2 = 500;
    sample1d samples_w2[num_samples2];
    int w2=2;

    generate_normal_samples1d(samples_w1, mu, sigma, num_samples, w1);
    generate_normal_samples1d(samples_w2, mu2, sigma2, num_samples2, w2);
    //print_samples1d(samples_w1, num_samples);

    if (save_samples1d_csv(s, samples_w1, num_samples) == 0) {
        plot_samples1d_gnuplot(s, num_samples, mu, sigma);
    }
    if (save_samples1d_csv(s, samples_w1, num_samples) == 0) {
        plot_samples1d_gnuplot(s, num_samples, mu, sigma);
    }
    return 0;
}