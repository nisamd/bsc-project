# ONNX Release donwload

To download ONNX realease, head over to [ONNX website](https://onnxruntime.ai/). Choose the apporpriate settings and download the ONNX release. For example:

![alt text](./images/5.png "ONNX homepage")

You will be redirected to the download page. Choose the appropriate version and download the `.tar.gz` file. There are various versions for different architectures. For using x64, Linux and CUDA download the following:

![alt text](./images/6.png "ONNX release download page")

After downloading the file, extract it to the current root directory of **git** project, aside the `main.cpp` file. Plus, rename the folder to `onnxGPU`. The make file has been written based on the `onnxGPU` folder. So, in order to build correctly, make sure you have changed the folder name to `onnxGPU`. However, you can change the Makefile. We only need include and lib directories as include directory contains header files and lib contains executables. 

One last step must be taken to ensure you can run the project. You need to provide path to the `libonnxruntime.so` file in your `.bashrc` file. As it is dynamically linked, OS must be aware of its place. Add the following line to your `.bashrc` file:

```
LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/[path to project root folder]/onnxGPU/lib
export LD_LIBRARY_PATH
```

Rerun the terminal to configure the environment. However, you can also run the previous command every time you open a terminal. By doing this, you make sure that your library path doesn't change.

Now you are ready to run the project!
