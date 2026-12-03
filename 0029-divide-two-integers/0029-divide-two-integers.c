
#include <limits.h>

int divide(int dividend, int divisor) {
    // Handle integer overflow
    if (dividend == INT_MIN && divisor == -1) {
        return INT_MAX;
    }

    // Convert to long long to safely handle INT_MIN
    long long a = dividend;
    long long b = divisor;

    // Determine the sign
    int negative = (a < 0) ^ (b < 0);

    // Work with positive values
    if (a < 0) a = -a;
    if (b < 0) b = -b;

    long long quotient = 0;

    // Subtract the largest possible multiples of divisor
    for (int i = 31; i >= 0; i--) {
        if ((a >> i) >= b) {
            a -= (b << i);
            quotient += (1LL << i);
        }
    }

    // Apply the sign
    if (negative) {
        quotient = -quotient;
    }

    return (int)quotient;
}
