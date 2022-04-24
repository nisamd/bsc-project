# Compiling ONNX runtime on Jetson
All instructions are derived from [onnxruntime build process](https://onnxruntime.ai/docs/build/eps.html#nvidia-jetson-tx1tx2nanoxavier). Here I summarize the steps and add some comments.

1. Clone the ONNX Runtime repo on the Jetson host
```
git clone --recursive https://github.com/microsoft/onnxruntime
```

2. Make sure you have installed Cmake on the Jetson host. Use cmake below 3.20 version (I used 3.19.3). Jetson doesn't have cmake above 3.18 version in its repository so you have to install manually. Refer to [this website](https://cmake.org/download/) to download cmake and then head over to older releases section.

3. Then install prequisites on the Jetson host. Use the following command:
```
sudo apt install -y --no-install-recommends \
build-essential software-properties-common libopenblas-dev \
libpython3.6-dev python3-pip python3-dev python3-setuptools python3-wheel
```

4. Now change your shell to superuser shell. In Jetson use `sudo -i` command.

5. Cmake can’t automatically find the correct nvcc if it’s not in the PATH.
```
export CUDACXX="/usr/local/cuda/bin/nvcc"
```

6. Also install protoc. I guess it's essential to compile ONNX correctly. 
```
sudo apt install protobuf-compiler
```

7. Finally run this command to build and install ONNX Runtime:
```
./build.sh --config Release --update --build --parallel --build_wheel --build_shared_lib --use_cuda --cuda_home /usr/local/cuda --cudnn_home /usr/lib/aarch64-linux-gnu
```

Don't forget to add `--build_shared_lib` command. Otherwise Cmake wouldn't produce shared library to be used to link with your code.


# Compiling C++ with ONNX runtime library

To compile cpp files using onnx these steps must be taken:

1. Include `experimental_onnxruntime_cxx_api.h` as header file

2. Compile using this command:

`g++ [.cpp file] -L/home/nima/onnxruntime/build/Linux/RelWithDebInfo -lonnxruntime`

after -L comes path to object files and after -l comes onnx library itself. This library is used in linking procedure.

3. Next configure system library path as below:

`export LD_LIBRARY_PATH=/lib:/usr/lib:/usr/local/lib:/home/nima/onnxruntime/build/Linux/RelWithDebInfo`

Two first one are just default path to your libraries in Ubuntu (or any similar distro). The last one is path to dynamic library files.

4) Then run `ldconfig` to config libraries. You might need to have root privileges to do this. However this step is not mandatory.
5) Finally execute the code!


# Compiling C++ with Opencv library

1. First of all locate the opencv library in your system. In my system it is located in `/usr/include/opencv4/opencv2`. I've installed Opencv system wide. But you might not want this. So, be aware of including the correct path to your opencv library.

2. To include header files of opencv, you need to include `opencv2/*.hpp` in your code. For instance, you might want to display images. To do this make sure to include `opencv4/opencv2/highgui.hpp`. It is important to note that, again, you need to include the correct path to your opencv library.

3. As Opencv only needs `*.hpp` correctly configured, you can compile your code using this command:

``g++ [.cpp file] -o [exec file name] `pkg-config --cflags --libs opencv4` ``

Based on the way you installed opencv on your system, you might need to use `opencv` or `opencv4` in the end of the command. Make sure that you have written ` symbol (backtick). You can find it usually on the top left of your keyboard (near key 1).

4. Finally execute the code!

