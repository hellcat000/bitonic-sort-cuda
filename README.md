# Bitonic Sort: Sequential (C++) vs. Parallel (CUDA)

Team project for **CSC 453: Parallel Processing** at King Saud University ( 2026).

We implemented Bitonic Sort sequentially in C++ and in parallel on the GPU with CUDA, then compared their execution times on arrays of 2^10, 2^15 and 2^20 random integers.

## my contribution

* sequential version.

## Files

|File|Description|
|-|-|
|`bitonic\_sequential.cpp`|Recursive Bitonic Sort in C++. Times 10 runs for each array size, then a demo sorts 8 numbers entered by the user.|
|`bitonic.cu`|CUDA version. Each thread compares and swaps one pair of elements (partner index = `i XOR distance`), with one kernel launch per stage and pass. Timing uses CUDA events.|

## How to run

**Sequential:**

```bash
g++ -O2 bitonic\_sequential.cpp -o bitonic\_seq
./bitonic\_seq
```

**CUDA** (needs an NVIDIA GPU, e.g. Google Colab with a T4 GPU):

```bash
nvcc bitonic.cu -o bitonic\_sort
./bitonic\_sort
```

## Results

Each array size was sorted 10 times on random inputs, and both versions produced correctly sorted output. The CUDA version (NVIDIA Tesla T4) was slower than the sequential version (Intel Xeon, 1 core) at 2^10 because of GPU overhead, but 5× faster at 2^15 and 34× faster at 2^20.

