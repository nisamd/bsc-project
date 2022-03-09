# Installing CUDA on Ubuntu

The installatio procedure is based on the [CUDA website](https://docs.nvidia.com/cuda/cuda-installation-guide-linux/index.html) and [this](https://www.if-not-true-then-false.com/2021/install-nvidia-cuda-toolkit-on-ubuntu-debian-linux-mint/?amp=1) website. However, I suggest minor modifications to the installation procedure.

I've installed CUDA on Ubuntu 21.04. But, for other Ubuntu version or other distributions, it shouldn't be a problem theoretically.

## Checking compatibility and Downloading:
1\) Check if your system is compatible with CUDA and find the computational capability of your GPU. To check if you have a NVIDIA GPU, run the following command:

```
lspci | grep -i nvidia
```
then check [this page](https://tech.amikelive.com/node-930/cuda-compatibility-of-nvidia-display-gpu-drivers/) for GPU-CUDA-Driver compatiblity. Then select proper cuda and Nvidia driver version.

2\) Go to the [this page](https://developer.nvidia.com/cuda-gpus) and find your GPU model. There, you can find the compute capability of your GPU (mine is 5.0).

3\) Verify if you have GCC installed by following command:

```shell
gcc --version
```

4\) Next you should install linux kernel headers. To do this, run the following command (in Ubuntu):

```shell
sudo apt-get install linux-headers-$(uname -r)
```

The `uname -r` command returns your current kernel version.

5\) Before installing CUDA toolkit, install NVIDIA driver. There are two ways to do this. My suggestion is to install from Software & Updates program in ubuntu and choose the tested version. For example, see this image:

![alt text](./images/1.png "Software & Updates window")

As you can see I've installed the tested version of the driver. For other methods, refer to [this website](https://www.if-not-true-then-false.com/2021/debian-ubuntu-linux-mint-nvidia-guide/?amp=1).

6\) After installing the driver, reboot your system.

7\) Now open terminal and run `nvidia-smi`. If there is no error, you have successfully installed CUDA. The output must be sth like this:

```shell
nima@nima:~$ nvidia-smi 
Mon Feb  7 10:44:35 2022       
+-----------------------------------------------------------------------------+
| NVIDIA-SMI 470.86       Driver Version: 470.86       CUDA Version: 11.4     |
|-------------------------------+----------------------+----------------------+
| GPU  Name        Persistence-M| Bus-Id        Disp.A | Volatile Uncorr. ECC |
| Fan  Temp  Perf  Pwr:Usage/Cap|         Memory-Usage | GPU-Util  Compute M. |
|                               |                      |               MIG M. |
|===============================+======================+======================|
|   0  NVIDIA GeForce ...  Off  | 00000000:01:00.0 Off |                  N/A |
| N/A   35C    P8    N/A /  N/A |      4MiB /  2004MiB |      0%      Default |
|                               |                      |                  N/A |
+-------------------------------+----------------------+----------------------+
                                                                               
+-----------------------------------------------------------------------------+
| Processes:                                                                  |
|  GPU   GI   CI        PID   Type   Process name                  GPU Memory |
|        ID   ID                                                   Usage      |
|=============================================================================|
|    0   N/A  N/A      1831      G   /usr/lib/xorg/Xorg                  2MiB |
+-----------------------------------------------------------------------------+
```

As you can see the CUDA version is 11.4. You might see similar thing although you haven't installed CUDA yet. This shows the prefered CUDA version. Theoretically, you can install any lower CUDA version, but I had various problems with the installation (give it a try and if you are successful, edit this section).

8\) So you now know the prefered CUDA version. Now, you can install CUDA toolkit. I suggest installing CUDA from `.run` file. In order to download the `.run` file, go to the [CUDA toolkit archive](https://developer.nvidia.com/cuda-toolkit-archive) and find the version specified in last part. For example, I've installed CUDA 11.4 and I've downloaded the `.run` file for CUDA 11.4.

When you want to download the `.run` file, there is no apporiate link for Ubuntu 21.04 and above (the latest vesrion is 20.04). But, this is not a problem and just download the latest version.


9\) There are some dependencies that you might want to install. These are not mentioned in CUDA official website. But, It's no harm to install them:

```shell
sudo apt install build-essential libglu1-mesa-dev libx11-dev libxi-dev libxmu-dev

## Dependencies for 2_Graphics examples ##
sudo apt install freeglut3 freeglut3-dev
```

Now we are ready to install CUDA!

## Installing CUDA:
The installation procedure is not very complicated. First add execute permission to the `.run` file:

```shell
chmod +x [path to .run file]
```

Then run the `.run` file:

```shell
sudo ./[path to .run file]
```

When installation begins, first accept to the license agreement. Next, **uncheck installing NVIDIA drivers** as we have installed them before. However, it seems to me that there must not be any problem, but I'm not sure. This image is from `if-not-true-then-false` website:

![alt text](./images/2.jpg "Installation window")


After installation finishes, run the following command to change the ownership of CUDA examples:

```shell
chown -R username:username /home/<username>/NVIDIA_CUDA-11.5_Samples
```

Now we are ready to do some post-installation work!

## Post-installation tasks:
We should add the CUDA path to the `PATH` environment variable and add the CUDA dynamic library to the `LD_LIBRARY_PATH` environment variable. To do so, the `if-not-true-then-false` website has mentioned a quite complicated procedure. But, I didn't follow that. Insted, the only things you souhld do is:

```shell
PATH=$PATH:$HOME/bin:$HOME:/usr/local/cuda-11.4/bin/
export PATH

## LD_LIBRARY_PATH for CUDA:
LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/usr/local/cuda-11.4/lib64
export LD_LIBRARY_PATH
```

Your path might be different, but the only difference is in the version of the CUDA toolkit.

You can add this two lines to your `.bashrc` file in your home directory

## Testing CUDA:
To test CUDA, first run `nvcc --vesrion`. You must see something like this:

```shell
nima@nima:~$ nvcc --version
nvcc: NVIDIA (R) Cuda compiler driver
Copyright (c) 2005-2021 NVIDIA Corporation
Built on Wed_Jun__2_19:15:15_PDT_2021
Cuda compilation tools, release 11.4, V11.4.48
Build cuda_11.4.r11.4/compiler.30033411_0
```

But this doesn't necessarily mean that you have installed CUDA successfully. To make sure, compile and run the `test1.cu` and `test2.cu` file in `./cuda_test/` directory.
Compiltation, run and output should be like this:

```
nima@nima:~/bsc-project/cuda_test$ nvcc test1.cu -o test1 -arch=sm_50
nima@nima:~/bsc-project/cuda_test$ ./test1
Max error: 0.000000
nima@nima:~/bsc-project/cuda_test$ nvcc test2.cu -o test2 -arch=sm_50
nima@nima:~/bsc-project/cuda_test$ ./test2
Done! 
```

There might be some warning about deprecated architecture. This is not a problem. Furthermore, set the `-arch` flage to your GPU compute capability. Mine is 5.0 and thus `-arch=sm_50`. You can find more about this in [CUDA toolkit documentation](https://docs.nvidia.com/cuda/cuda-compiler-driver-nvcc/index.html#ptxas-options-gpu-name). 

### A minor problem:
After installing NVIDIA driver, my windows were flickering. There are lots of suggestions but non of the worked for me except the following:

Open NVIDIA driver settings. In the left pane, click on PRIME profile. Then check NVIDIA on-demand. Next reboot and check if the problem is still there. 

By checking this, Xorg will use INTEL driver instead of NVIDIA driver and plus your NVIDIA GPU will be only reserved for important tasks such as CUDA or gaming. Another benefit is that your PC will be cooler as you don't use the GPU for anything else.

Have fun using CUDA!


