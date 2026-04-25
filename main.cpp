#include <iostream>
#include <vector>
#include <chrono>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;
using namespace std::chrono;

void print_result(string name, double elapsed, int reference) {
    cout << left << setw(30) << name 
         << "Time: " << setw(8) << fixed << setprecision(2) << elapsed << "s "
         << "(Ref: " << reference << "s)" << endl;

         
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
    const long long operations = 5000000000LL;
    const size_t buffer_size = 1000000; 
    vector<int> arr(buffer_size, 0);
    volatile int sink;

    // 5 * 10^9 Reads
    for (long long i = 0; i < operations; ++i) sink = arr[i % buffer_size];
    // 5 * 10^9 Writes
    for (long long i = 0; i < operations; ++i) arr[i % buffer_size] = 1;
}

void drive_benchmark(string filename, size_t blockSize){
    const long long totalBytes = 1000000000LL; // 1 GB
    vector<char> buffer(blockSize, 'x');

    // Write
    ofstream outFile(filename, ios::binary);
    for (long long i = 0; i < totalBytes; i += blockSize) {
        outFile.write(buffer.data(), blockSize);
    }
    outFile.close();

    // Read
    ifstream inFile(filename, ios::binary);
    for (long long i = 0; i < totalBytes; i += blockSize) {
        inFile.read(buffer.data(), blockSize);
    }
    inFile.close();
    
    remove(filename.c_str()); 
}

int main() {
    auto start = high_resolution_clock::now();
    auto end = high_resolution_clock::now();
    duration<double> elapsed;

    cout << "--- Starting Benchmarks ---" << endl;

    // Integer calculations benchmark
    start = high_resolution_clock::now();
    integer_benchmark();
    end = high_resolution_clock::now();
    print_result("Integer Operations", duration_cast<duration<double>>(end - start).count(), 100);

    // Float calculations benchmark
    start = high_resolution_clock::now();
    float_benchmark();
    end = high_resolution_clock::now();
    print_result("Floating Point (Double)", duration_cast<duration<double>>(end - start).count(), 100);

    // Memory calculations benchmark
    start = high_resolution_clock::now();
    memory_benchmark();
    end = high_resolution_clock::now();
    print_result("Memory (Read/Write)", duration_cast<duration<double>>(end - start).count(), 100);

    start = high_resolution_clock::now();
    drive_benchmark("test_small.bin", 100);
    end = high_resolution_clock::now();
    print_result("Disk (100B blocks)", duration_cast<duration<double>>(end - start).count(), 250);

    start = high_resolution_clock::now();
    drive_benchmark("test_large.bin", 10000);
    end = high_resolution_clock::now();
    print_result("Disk (10000B blocks)", duration_cast<duration<double>>(end - start).count(), 10);

    cout << "--- Benchmarks Complete ---" << endl;

    return 0;
}