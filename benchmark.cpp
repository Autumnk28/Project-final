#include <iostream>
#include <chrono>
#include <cstdio>
#include <fstream>

int main() {
    long long int_time_ms = 0;
    long long float_time_ms = 0;
    long long mem_time_ms = 0;
    long long hdd1_time_ms = 0;
    long long hdd2_time_ms = 0;
    
    // Integer benchmark - 10^10 additions, 5*10^9 multiplications, 2*10^9 divisions
    {
        auto start = std::chrono::high_resolution_clock::now();
        
        volatile int result = 0;
        // 10^10 additions
        for (long long i = 0; i < 10000000000LL; i++) {
            result += 5 + 3;
        }
        
        // 5 * 10^9 multiplications
        for (long long i = 0; i < 5000000000LL; i++) {
            result = result * 7;
        }
        
        // 2 * 10^9 divisions
        for (long long i = 0; i < 2000000000LL; i++) {
            result = result / 2;
        }
        
        auto end = std::chrono::high_resolution_clock::now();
        int_time_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    }
    
    // Floating point benchmark - same operations with double precision
    {
        auto start = std::chrono::high_resolution_clock::now();
        
        volatile double result = 0.0;
        // 10^10 additions with doubles
        for (long long i = 0; i < 10000000000LL; i++) {
            result += 5.5 + 3.3;
        }
        
        // 5 * 10^9 multiplications with doubles
        for (long long i = 0; i < 5000000000LL; i++) {
            result = result * 7.7;
        }
        
        // 2 * 10^9 divisions with doubles
        for (long long i = 0; i < 2000000000LL; i++) {
            result = result / 2.2;
        }
        
        auto end = std::chrono::high_resolution_clock::now();
        float_time_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    }
    
    // Memory benchmark - read and write 5*10^9 array elements (4 bytes each)
    {
        auto start = std::chrono::high_resolution_clock::now();
        
        // Use smaller array to fit in memory, then iterate
        const int array_size = 1000000;
        volatile int* mem_array = new int[array_size];
        
        // Total iterations needed: 5*10^9 / array_size
        long long iterations = 5000000000LL / array_size;
        
        // Write phase: 5*10^9 elements
        for (long long iter = 0; iter < iterations; iter++) {
            for (int i = 0; i < array_size; i++) {
                mem_array[i] = i;
            }
        }
        
        // Read phase: 5*10^9 elements
        volatile int sum = 0;
        for (long long iter = 0; iter < iterations; iter++) {
            for (int i = 0; i < array_size; i++) {
                sum += mem_array[i];
            }
        }
        
        delete[] mem_array;
        
        auto end = std::chrono::high_resolution_clock::now();
        mem_time_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    }
    
    // Hard drive benchmark 1 - read/write 10^9 bytes in 100-byte chunks
    {
        auto start = std::chrono::high_resolution_clock::now();
        
        const char* filename = "benchmark_test1.bin";
        const long long total_bytes = 1000000000LL;
        const int chunk_size = 100;
        char buffer[chunk_size];
        
        // Initialize buffer
        for (int i = 0; i < chunk_size; i++) {
            buffer[i] = 'A';
        }
        
        // Write phase
        std::ofstream outfile(filename, std::ios::binary);
        for (long long i = 0; i < total_bytes; i += chunk_size) {
            outfile.write(buffer, chunk_size);
        }
        outfile.close();
        
        // Read phase
        std::ifstream infile(filename, std::ios::binary);
        while (infile.read(buffer, chunk_size) || infile.gcount() > 0) {
            // Just read, don't process
        }
        infile.close();
        
        // Clean up
        std::remove(filename);
        
        auto end = std::chrono::high_resolution_clock::now();
        hdd1_time_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    }
    
    // Hard drive benchmark 2 - read/write 10^9 bytes in 10000-byte chunks
    {
        auto start = std::chrono::high_resolution_clock::now();
        
        const char* filename = "benchmark_test2.bin";
        const long long total_bytes = 1000000000LL;
        const int chunk_size = 10000;
        char buffer[chunk_size];
        
        // Initialize buffer
        for (int i = 0; i < chunk_size; i++) {
            buffer[i] = 'B';
        }
        
        // Write phase
        std::ofstream outfile(filename, std::ios::binary);
        for (long long i = 0; i < total_bytes; i += chunk_size) {
            outfile.write(buffer, chunk_size);
        }
        outfile.close();
        
        // Read phase
        std::ifstream infile(filename, std::ios::binary);
        while (infile.read(buffer, chunk_size) || infile.gcount() > 0) {
            // Just read, don't process
        }
        infile.close();
        
        // Clean up
        std::remove(filename);
        
        auto end = std::chrono::high_resolution_clock::now();
        hdd2_time_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    }
    
    // Output results
    std::cout << "32-bit Integer Benchmark: " << int_time_ms << " ms" << std::endl;
    std::cout << "64-bit Floating Point Benchmark: " << float_time_ms << " ms" << std::endl;
    std::cout << "Memory Benchmark: " << mem_time_ms << " ms" << std::endl;
    std::cout << "Hard Drive Benchmark 1 (100B chunks): " << hdd1_time_ms << " ms" << std::endl;
    std::cout << "Hard Drive Benchmark 2 (10KB chunks): " << hdd2_time_ms << " ms" << std::endl;
    
    return 0;
}
#include <iostream>
#include <chrono>
#include <cstring>
#include <fstream>

int main() {
    // Benchmark framework will be built here
    return 0;
}
