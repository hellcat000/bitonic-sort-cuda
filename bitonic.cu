#include <stdio.h>
#include <stdlib.h>
#include <cuda_runtime.h>
#include <math.h>

__device__ void cmpAndSwap(int* A, int i, int j, int direction){
    if ((A[i] > A[j]) == direction){
        int temp = A[i];
        A[i] = A[j];
        A[j] = temp;
    }
}

__global__ void bitonicKernal(int* A, int stage, int pass){
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    int distance = 1 << (pass-1);
    int blockSize = 1 << stage;
    int j = i ^ distance;

    if (i < j){
        int direction = ((i & blockSize) == 0);
        cmpAndSwap(A, i, j, direction);
    }
}

void generateRandom(int* A, int n){
    for (int i = 0; i < n; i++){
        A[i] = rand() % 100000;
    }
}

int main (){
    int sizes[3] = {1<<10, 1<<15, 1<<20};

    for(int iter=0; iter<3; iter++){
        int n = sizes[iter];
        int* A = (int*)malloc(n * sizeof(int));
        generateRandom(A, n);

        int* d;
        cudaMalloc(&d, n*sizeof(int));
        cudaMemcpy(d, A, n*sizeof(int), cudaMemcpyHostToDevice);

        dim3 blocks((n + 255) / 256);
        dim3 threads(256);

        cudaEvent_t t1, t2;
        cudaEventCreate(&t1);
        cudaEventCreate(&t2);

        cudaEventRecord(t1);

        int stages = log2(n);
        for (int stage = 1; stage <= stages; stage++){
            for (int pass = stage; pass > 0; pass--){
                bitonicKernal<<<blocks, threads>>>(d, stage, pass);
                cudaDeviceSynchronize();
            }
        }

        cudaEventRecord(t2);
        cudaEventSynchronize(t2);

        float elapsedTime = 0;
        cudaEventElapsedTime(&elapsedTime, t1, t2);

        printf("Number of Items = %d \nTime for Cuda Bitonic Sort = %f ms\n", n, elapsedTime);

        cudaMemcpy(A, d, n*sizeof(int), cudaMemcpyDeviceToHost);

        cudaFree(d);
        free(A);

        cudaEventDestroy(t1);
        cudaEventDestroy(t2);
    }

    return 0;
}
