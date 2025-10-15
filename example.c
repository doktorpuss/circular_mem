#include <stdio.h>
#include "circular_mem.h"

/**
 * Example: Simple 1D convolution (moving average)
 * 
 * Input:  sequence x[n]
 * Kernel: h[n] = [1/3, 1/3, 1/3]
 * 
 * Output: y[n] = (x[n] + x[n-1] + x[n-2]) / 3
 */

#define WINDOW_SIZE 3

int main(void)
{
    // Step 1. Define default node data type (each node holds one float)
    float default_value = 0.0f;

    // Step 2. Create circular memory with 3 elements
    circular_node *ring = new_circular_mem(&default_value, sizeof(float), WINDOW_SIZE);
    circular_node *ptr = ring;

    // Step 3. Define input data and convolution kernel
    float input[] = {1, 2, 3, 4, 5, 6};
    float kernel[WINDOW_SIZE] = {1.0f / 3, 1.0f / 3, 1.0f / 3};
    int len = sizeof(input) / sizeof(input[0]);

    // Step 4. Perform convolution
    for (int n = 0; n < len; n++)
    {
        // Push new sample into circular buffer
        circular_push_value(&ptr, &input[n], sizeof(float));

        // Compute convolution result (dot product)
        float result = 0.0f;
        circular_node *temp = ptr;
        for (int k = 0; k < WINDOW_SIZE; k++)
        {
            float *x = (float *)temp->value;
            result += (*x) * kernel[k];
            temp = temp->next;
        }

        printf("y[%d] = %.3f\n", n, result);
    }

    // Step 5. Free memory
    free_circular_mem(ring, WINDOW_SIZE);

    return 0;
}
