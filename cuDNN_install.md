# cuDNN install

It's fairly straightforward to install cuDNN. You can follow installation trhough the [cuDNN installation guide](https://docs.nvidia.com/deeplearning/cudnn/install-guide/index.html). However, this guid is a bit long. So, I'll just summarize it here. 

## Install CUDA and Driver
First of all make sure you have installed NVIDIA driver and CUDA. You can find the instructions [here](./cuda_install.md). 

## Installing Zlib
Zlib is a tool for compressing data. You can install it by this command:

```
sudo apt install zlib1g
```

## Downloading cuDNN

Before downloading cuDNN, you need to create an account in the NVIDIA developer site. So, first refer to [this](https://developer.nvidia.com/cudnn). For first time, you should do a suvery. Then, you can download cuDNN. It might be frustrating to go through the whole process :)

After doing so, you should find the proper version of cuDNN. 

![alt text](./images/3.jpg "cuDNN download page")

If the suggested versions are not suitable, refer to archive page. There you should download three different `.deb` files according to your system. For instance, my system has CUDA 11.4 and is Ubuntu 21.04. So, I downloaded these three files:

![alt text](./images/4.jpg "proper version")

The files are named as:

```
libcudnn8_8.2.4.15-1+cuda11.4_amd64.deb
libcudnn8-dev_8.2.4.15-1+cuda11.4_amd64
libcudnn8-samples_8.2.4.15-1+cuda11.4_amd64.deb
```

8.2.4.15-1 shows cuDNN version and 11.4 shows CUDA version. Yours might be different. 

## Install cuDNN

Now it's time to install cuDNN. You can install it by this command:

```
sudo dpkg -i libcudnn8=8.x.x.x-1+cudaX.Y
sudo dpkg -i libcudnn8-dev=8.x.x.x-1+cudaX.Y
sudo dpkg -i libcudnn8-samples=8.x.x.x-1+cudaX.Y
```

So, first install libcudnn8, then libcudnn8-dev, and finally libcudnn8-samples. 

## Verifying cuDNN (based on NVIDIA)
To verify that cuDNN is installed and is running properly, compile the mnistCUDNN sample located in the `/usr/src/cudnn_samples_v8` directory in the Debian file.

1\. Copy the cuDNN samples to a writable path (for example your `$HOME` directory):

```
cp -r /usr/src/cudnn_samples_v8/ $HOME
```

2\. Compile the mnistCUDNN sample:

```
make clean && make
```

3\. Run the mnistCUDNN sample:

```
./mnistCUDNN
```

4\. The final result must be similar to this:

```
Test passed!
```

Which shows that cuDNN is working properly.

However you might have problem while compiling the mnistCUDNN sample. If you see the following error:

```
FreeImage is not set up correctly
```

You can install some libraries by this commands:

```
sudo apt-get install g++ freeglut3-dev build-essential libx11-dev libxmu-dev libxi-dev libglu1-mesa libglu1-mesa-dev

sudo apt-get install libfreeimage3 libfreeimage-dev
```

The last one solved my problem.



























