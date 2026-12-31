#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "types.h"
#include <unistd.h>
#include <sys/ioctl.h>
#include <time.h>

//gcc main.c -lm -o main

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void generate_normal_samples(float* array, float mu, float sigma, int num_samples) {
    printf("Generating %d samples from N(%.2f, %.2f) (mu, sigma)\n", num_samples, mu, sigma);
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
        array[i] = (float)(mu + sigma * z0);

        // Guard against out-of-bounds write when num_samples is odd
        if (i + 1 < num_samples) {
            array[i + 1] = (float)(mu + sigma * z1);
        }
    }
}

void print_samples(float* array, int num_samples) {
    printf("Samples:\n");
    for (int i = 0; i < num_samples; i++) {
        printf("%f ", array[i]);
    }
    printf("\n");
}

int get_terminal_width(void) {
    struct winsize w;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == -1) {
        return 80; // Fallback if stdout is piped/redirected
    }
    return w.ws_col;
}

void visualize_samples(float* array, int num_samples, int mu, int sigma) {
    // Placeholder for visualization logic
    // This function would typically create a histogram or plot of the samples
    printf("Visualizing %d samples...\n", num_samples);

    int terminal_width = get_terminal_width();
    printf("Terminal width: %d columns\n", terminal_width);

    float min, max = array[0];
    for(int i=1; i<num_samples; i++){
        if (min>array[i])
            min=array[i];
        if (max>array[i])
            max=array[i];
    }
    float interval_start=min-sigma;
    float interval_end=max+sigma;
    float total_interval_legnth=interval_end-interval_start;

    for(int i=0; i<terminal_width; i++){
        
    }

    
    // Replace with actual visualization logic

}


int main(){
    srand((unsigned int)time(NULL)); // Seed the RNG once at program start

    float mu = 0.0;      // Mean
    float sigma = 1.0;   // Standard deviation
    int num_samples = 10;
    float samples[num_samples];

    generate_normal_samples(samples, mu, sigma, num_samples);
    print_samples(samples, num_samples);
    visualize_samples(samples, num_samples, mu, sigma);
    return 0;
}