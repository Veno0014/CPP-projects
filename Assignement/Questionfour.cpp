#include <bits/stdc++.h>
using namespace std;

/*
In a recent court case, a judge cited a city for contempt and ordered a fine of R10 
for the first day. Each subsequent day, until the city followed the judge’s order, 
the fine was squared (i.e., the fine progressed as follows: R10, R100, R10 000, R100 000 000,...).

a) What would be the fine on day N?
b) How many days would it take for the fine to reach D Rands (a Big-Oh answer will do)?
*/

// ---------------------------------------------------------------------------
// (a) Function to calculate the fine on day N
// Formula: a_N = 10^(2^(N-1))
// We return it as a symbolic string (to avoid overflow for large N).
string fine_on_day(unsigned long long N) {
    if (N == 0) return "undefined"; // days start at 1
    if (N == 1) return "10";        // base case: first day = R10

    ostringstream oss;
    oss << "10^(2^(" << (N - 1) << "))";  // e.g., Day 3 -> 10^(2^2) = 10^4
    return oss.str();
}

// ---------------------------------------------------------------------------
// (b) Function to calculate how many days it takes for the fine to reach at least D.
// Solve 10^(2^(N-1)) >= D
// Rearranging gives: N >= 1 + log2(log10(D))
unsigned long long days_to_reach(double D) {
    if (D <= 10.0) return 1ULL; // already satisfied on day 1
    long double need = 1.0L + log2l(log10l((long double)D));
    return (unsigned long long)ceill(need);
}

// ---------------------------------------------------------------------------
// Demo program
int main() {
    // Example for part (a)
    cout << "=== Part (a): Fine on day N ===" << endl;
    for (unsigned long long n : {1, 2, 3, 4, 5}) {
        cout << "Day " << n << " fine: " << fine_on_day(n) << endl;
    }

    cout << endl;

    // Example for part (b)
    cout << "=== Part (b): Days to reach D ===" << endl;
    double D1 = 1e6; // target fine of 1,000,000
    cout << "Minimum days for D = 1,000,000: " << days_to_reach(D1) << endl;

    double D2 = 1e12; // target fine of 1,000,000,000,000
    cout << "Minimum days for D = 1,000,000,000,000: " << days_to_reach(D2) << endl;

    return 0;
}
