#include <stdio.h>
#include <math.h>
#include "types.h"
#include <unistd.h>
#include <sys/ioctl.h>

void generate_normal_samples(int* array, float mu, float sigma, int num_samples) {
    // Placeholder for generating samples from a normal distribution
    // This function would typically use a random number generator to produce samples
    // For now, we will just print the parameters and return an empty array
    printf("Generating %d samples from N(%.2f, %.2f) (mu, sigma)\n", num_samples, mu, sigma);
    // Replace with actual sample generation logic
}

void print_samples(int* array, int num_samples) {
    printf("Samples:\n");
    for (int i = 0; i < num_samples; i++) {
        printf("%d ", array[i]);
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

void visualize_samples(int* array, int num_samples) {
    // Placeholder for visualization logic
    // This function would typically create a histogram or plot of the samples
    printf("Visualizing %d samples...\n", num_samples);

    int terminal_width = get_terminal_width();
    printf("Terminal width: %d columns\n", terminal_width);
    
    // Replace with actual visualization logic

}


int main(){

    float mu = 0.0;      // Mean
    float sigma = 1.0;   // Standard deviation
    int num_samples = 10;
    int samples[num_samples];

    generate_normal_samples(samples, mu, sigma, num_samples);
    visualize_samples(samples, num_samples);
    return 0;
}