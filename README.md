# CUDA Mandelbrot Renderer
Simple program to render the Mandelbrot set using a GPU. Use the mouse wheel to zoom, and middle mouse button to pan. 

![alt text](image.png)

## Requirements
- gcc 13.3.0
- nvcc 12.8, V12.8.93
- cmake 3.28.3
- SDL2 2.30.0
- NVIDIA driver

## Build
```
cmake -S . -B build \
    -DCMAKE_CXX_COMPILER=/usr/bin/g++-12 \
    -DCMAKE_CUDA_COMPILER=/usr/local/cuda-12.8/bin/nvcc \
    -DCMAKE_CUDA_HOST_COMPILER=/usr/bin/g++-12
cmake --build build -j$(nproc)
```

## Run
```
./build/cuda_image_processing
```

## Build & Run
```
chmod +x run.sh
./run.sh
```