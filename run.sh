cmake -S . -B build \
    -DCMAKE_CXX_COMPILER=/usr/bin/g++-12 \
    -DCMAKE_CUDA_COMPILER=/usr/local/cuda-12.8/bin/nvcc \
    -DCMAKE_CUDA_HOST_COMPILER=/usr/bin/g++-12
cmake --build build -j$(nproc)

./build/cuda_image_processing