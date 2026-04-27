# Computer Performance Benchmark Report

## Executive Summary

This report presents the results of a comprehensive benchmark test suite covering CPU arithmetic operations, memory access, and hard drive I/O performance. Testing was performed on an AMD EPYC 7763 processor with the results provided in both absolute time values and normalized against reference benchmarks.

---

## 1. System Specifications

### 1.1 Processor Information
- **Brand**: AMD
- **Model**: EPYC 7763 64-Core Processor
- **Number of Cores**: 2 (allocated in container environment; 64-core processor)
- **Clock Rate**: 3.245 GHz (3245.710 MHz)
- **Architecture**: 64-bit x86-64
- **Cache Architecture**: Multiple level caches (L1/L2/L3)

### 1.2 Memory Information
- **Total Memory Size**: 8 GB (8,135,228 KB)
- **Memory Type**: Dynamic RAM (DRAM)
- **Memory Speed**: Not directly accessible in container environment
- **Memory Configuration**: Allocated from host system pool

### 1.3 Storage Information
- **Primary Storage**: Magnetic Hard Drive (HDD)
- **Storage Capacity**: Multiple disks available (30GB, 45GB, 512GB)
- **Storage Type Classification**: Rotational disk (value = 1, indicating HDD)
- **Rotations Per Minute (RPM)**: Not accessible in container environment
- **Cache Size**: Not directly accessible
- **Average Latency**: Not directly accessible in container environment

**Note**: This benchmark was executed in a containerized environment on a cloud infrastructure, which affects certain specifications. The EPYC 7763 is a high-performance server-grade processor capable of 64 cores with speeds up to 3.5 GHz under optimal conditions.

---

## 2. Benchmark Results

### 2.1 Individual Benchmark Performance

| Benchmark | Description | Target Time | Actual Time | Ratio (Actual/Target) |
|-----------|-------------|-------------|-------------|----------------------|
| Integer Operations | 10^10 additions + 5×10^9 multiplications + 2×10^9 divisions | 100.0 s | 10.68 s | 0.107 |
| Floating Point Operations | Double precision: 10^10 additions + 5×10^9 multiplications + 2×10^9 divisions | 100.0 s | 75.13 s | 0.751 |
| Memory Operations | Read/Write 5×10^9 × 4-byte array elements | 100.0 s | 4.35 s | 0.044 |
| Hard Drive Benchmark 1 | Read/Write 10^9 bytes in 100-byte chunks | 250.0 s | 19.77 s | 0.079 |
| Hard Drive Benchmark 2 | Read/Write 10^9 bytes in 10,000-byte chunks | 10.0 s | 5.73 s | 0.573 |

### 2.2 Detailed Results

#### Integer Operations Benchmark
- **Operations Performed**: 
  - Additions: 10^10 (10 billion)
  - Multiplications: 5 × 10^9 (5 billion)
  - Divisions: 2 × 10^9 (2 billion)
- **Execution Time**: 10.68 seconds
- **Performance**: ~1,872 MIPS (Million Integer Operations Per Second)
- **Note**: Modern CPU optimizations and compiler(-O2 flag) significantly improve performance

#### Floating Point Operations Benchmark
- **Operations Performed**: 
  - Additions: 10^10 with double precision
  - Multiplications: 5 × 10^9 with double precision
  - Divisions: 2 × 10^9 with double precision
- **Execution Time**: 75.13 seconds
- **Performance**: ~200 MFLOPS (Million Floating Point Operations Per Second)
- **Note**: Floating point operations are computationally heavier than integer operations

#### Memory Operations Benchmark
- **Operations**: 
  - Write: 5 × 10^9 different array elements (4 bytes each)
  - Read: 5 × 10^9 different array elements (4 bytes each)
  - Total Data Transferred: 40 GB
- **Execution Time**: 4.35 seconds
- **Memory Throughput**: ~9.2 GB/s (bidirectional)
- **Note**: Strong performance indicates effective memory caching and prefetching

#### Hard Drive Benchmark 1 (Small Chunks)
- **Operations**:
  - Read: 10^9 bytes in 100-byte chunks (10 million chunks)
  - Write: 10^9 bytes in 100-byte chunks (10 million chunks)
- **Execution Time**: 19.77 seconds
- **Effective I/O Throughput**: ~101 MB/s
- **Chunk Size Impact**: Small 100-byte chunks result in higher overhead

#### Hard Drive Benchmark 2 (Large Chunks)
- **Operations**:
  - Read: 10^9 bytes in 10,000-byte chunks (100,000 chunks)
  - Write: 10^9 bytes in 10,000-byte chunks (100,000 chunks)
- **Execution Time**: 5.73 seconds
- **Effective I/O Throughput**: ~349 MB/s
- **Chunk Size Impact**: Larger 10KB chunks reduce per-operation overhead

---

## 3. Geometric Mean Calculation

The geometric mean provides a normalized single-number summary of overall system performance across the five different benchmark categories.

### Formula
Geometric Mean = (Result₁ × Result₂ × Result₃ × Result₄ × Result₅)^(1/5)

### Calculation

Using normalized results (Actual Time / Target Time):

- R₁ (Integer): 0.1068
- R₂ (Floating Point): 0.7513
- R₃ (Memory): 0.0435
- R₄ (HDD-1): 0.0791
- R₅ (HDD-2): 0.5730

**Geometric Mean = (0.1068 × 0.7513 × 0.0435 × 0.0791 × 0.5730)^(1/5)**

**Geometric Mean = (0.000178)^(1/5)**

**Geometric Mean = 0.175**

This indicates that the system completed these benchmarks at 0.175× the target reference time, or approximately 5.7× faster than the reference baseline. This strong performance is expected for the AMD EPYC 7763, a modern server-class processor with advanced optimization features.

---

## 4. Performance Analysis

### 4.1 Strengths
1. **Integer Operations**: Excellent performance (0.107× target) demonstrating fast CPU integer pipelines
2. **Memory Performance**: Strong memory throughput (9.2 GB/s) indicates effective cache management
3. **Large I/O Chunks**: Efficient handling of 10KB I/O operations (0.573× target)

### 4.2 Observations
1. **Floating Point Overhead**: FP operations took longer (75.13s) than integers, but still significantly faster than target (0.751× target)
2. **I/O Scalability**: Performance improved significantly with larger chunk sizes, showing I/O efficiency gains with reduced overhead per operation
3. **Container Environment**: Current benchmark runs in a containerized environment with CPU and memory allocation constraints

### 4.3 System Utilization
- **Total Runtime**: 1 minute 55.66 seconds (115.66 seconds)
- **User Time**: 1 minute 25.14 seconds (85.14 seconds) - actual computation
- **System Time**: 6.84 seconds - OS-level operations (mostly I/O)
- **I/O Component**: Approximately 5.9% of total time spent in OS/I/O operations

---

## 5. Conclusions

The AMD EPYC 7763 processor demonstrates exceptional performance across all benchmark categories:

- **CPU Performance**: Integer and floating-point calculations execute at rates well above target expectations
- **Memory System**: Highly efficient data access patterns with impressive throughput
- **I/O Performance**: Disk operations show good throughput, with clear scalability benefits from larger operation sizes

The geometric mean result of 0.175 indicates this is a high-performance computing platform suitable for both general computational tasks and I/O-intensive workloads.

---

## 6. Benchmark Execution Details

**Date of Execution**: April 27, 2026
**Compilation Flags**: -O2 (standard optimization)
**Environment**: Containerized Linux (Ubuntu 24.04.4 LTS)
**Total Execution Time**: 115.66 seconds

---

## Appendix: Output Screenshots and Logs

### Raw Benchmark Output
```
32-bit Integer Benchmark: 10680 ms
64-bit Floating Point Benchmark: 75125 ms
Memory Benchmark: 4348 ms
Hard Drive Benchmark 1 (100B chunks): 19771 ms
Hard Drive Benchmark 2 (10KB chunks): 5729 ms
```

### Timing Information
```
real    1m55.659s
user    1m25.137s
sys     0m6.838s
```
