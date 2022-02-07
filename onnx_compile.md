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