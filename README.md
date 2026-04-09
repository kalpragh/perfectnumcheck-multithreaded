Assignment 2: Multithreaded Perfect Number Checker

Name: Kalpana Raghuram
Roll Number: B240056CS
Class: CS03

Description:
This program checks whether a given number N is a perfect number using P threads.

A perfect number is a number whose proper factors (excluding itself) sum up to N.

The program uses multithreading to divide the work among multiple threads and uses a mutex to safely update a shared sum.

Compilation:

gcc B240056CS_A2.c -o perfect -lpthread -lm

Execution:

./perfect <N> <P>

Where:
N = number to check
P = number of threads

Example:

./perfect 28 4

Output:
true

Test Cases Used:

./perfect 6 2 -> true
./perfect 28 4 -> true
./perfect 10 3 -> false
./perfect 12 4 -> false
./perfect 1 2 -> false

Notes:

- The program checks factors only up to sqrt(N) for efficiency.
- Mutex is used to avoid race conditions when updating the shared sum.
- Proper synchronization is implemented using pthreads.
