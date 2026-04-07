#include <iostream>
#include <vector>
#include <chrono>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;
using namespace std::chrono;

void print_result(string name, double elapsed, int reference) {



}

void integer_benchmark(){
    volatile int a = 100, b=2, res;
    for (long long i = 0; i < 10000000000LL; ++i) res = a + b;
    // 5 * 10^9 multiplications
    for (long long i = 0; i < 5000000000LL; ++i) res = a * b;
    // 2 * 10^9 divisions
    for (long long i = 0; i < 2000000000LL; ++i) res = a / b;
}

void float_benchmark(){
    volatile double a = 100.5, b = 2.5, res;
    // 10^10 additions
    for (long long i = 0; i < 10000000000LL; ++i) res = a + b;
    // 5 * 10^9 multiplications
    for (long long i = 0; i < 5000000000LL; ++i) res = a * b;
    // 2 * 10^9 divisions
    for (long long i = 0; i < 2000000000LL; ++i) res = a / b;
}

void memory_benchmark(){

}

void drive_benchmark(string filename, size_t block_size){

}