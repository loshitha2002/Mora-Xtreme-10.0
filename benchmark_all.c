#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to run a test case and time it
void run_test(const char* program_name, int n, int m, int iterations) {
    char command[256];
    
    printf("Testing %s with n=%d, m=%d (%d iterations):\n", program_name, n, m, iterations);
    
    // Generate input file
    FILE* input = fopen("test_input.txt", "w");
    fprintf(input, "%d %d\n", n, m);
    fclose(input);
    
    // Start timing
    clock_t start = clock();
    
    // Run program multiple times
    for (int i = 0; i < iterations; i++) {
        sprintf(command, "%s < test_input.txt > test_output.txt", program_name);
        system(command);
    }
    
    clock_t end = clock();
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    
    // Read output
    FILE* output = fopen("test_output.txt", "r");
    int result;
    fscanf(output, "%d", &result);
    fclose(output);
    
    printf("Result: %d\n", result);
    printf("Time: %.6f seconds (%.6f per iteration)\n\n", time_taken, time_taken / iterations);
}

int main() {
    // Test case parameters
    int iterations = 10;  // Run each test multiple times for accuracy
    
    // Test n=3, m=3 (the critical case)
    run_test("extreme_speed.exe", 3, 3, iterations);
    run_test("maximum_speed.exe", 3, 3, iterations);
    run_test("n3_specialist.exe", 3, 3, iterations);
    
    // Test larger cases
    run_test("extreme_speed.exe", 1000, 100, 1);
    run_test("maximum_speed.exe", 1000, 100, 1);
    
    // Clean up
    system("del test_input.txt test_output.txt");
    
    return 0;
}