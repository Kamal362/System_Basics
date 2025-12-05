#include <stdio.h>

// Function to determine if n is a power of 2
int is_power_of_two(int n) {
    return (n > 0) && ((n & (n - 1)) == 0);
}

// Function that returns the number of steps before reaching a power of 2
int steps_to_power_of_two(int n) {
    int steps = 0;

    while (!is_power_of_two(n)) {
        if (n % 2 == 0)
            n = n / 2;
        else
            n = 3 * n + 1;

        steps++;
    }

    return steps;
}

int main() {
    printf("n\tsteps\n");
    printf("---------------\n");

    for (int n = 1; n <= 100; n++) {
        printf("%d\t%d\n", n, steps_to_power_of_two(n));
    }

    return 0;
}

