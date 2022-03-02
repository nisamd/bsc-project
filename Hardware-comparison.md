# Embedded Hardware Comparison


Three embedded hardware are compared in this file. The results are gathered from the web. I will mention the sources at each section.

The hardwares are **Nvidia Jetson Nano 2GB**, **Intel compute stick 2** and **Google Coral dev board**.

## Nvidia Jetson Nano 2GB
Here are some technical specifications about Nvidia Jetson nano board. More information can be found on the [NVIDIA Jetson Nano](https://developer.nvidia.com/embedded/jetson-nano-2gb-developer-kit) website:

| GPU | 128-core NVIDIA Maxwell |
|:---:|:---:|
| CPU | Quad-core ARM A57 @ 1.43 GHz|
| Memory | 2 GB 64-bit LPDDR4 25.6 GB/s |
| Storage | microSD card |
| Power Input | 5.0V|
| Module Power | 5 - 10W|

## Intel compute stick 2
There are not much information available about this hardware (at least I couldn't find more). These are the specifications I found on the [Intel ncs2 datasheet](https://www.intel.com/content/dam/support/us/en/documents/boardsandkits/neural-compute-sticks/NCS2_Datasheet-English.pdf):

| VPU | Intel Movidius Myriad X VPU|
|:---:|:---:|
| Processor Base Frequency | 700 MHz |

## Google Coral dev board
The information are gathered from the [Google Coral dev board](https://coral.ai/products/dev-board/). These are some details about the board:

| CPU | NXP i.MX 8M SoC (quad Cortex-A53, Cortes-M4F) |
| :----: | :----: |
| GPU | Integrated GC7000 Lite Graphics |
| RAM | 1 GB LPDDR4 |
| Flash memory | 8 GB eMMc, MiroSD slot |
| Power | 5V DC (USB Type-C) |


## Price

| Hardware | Price (USD) | Price (TOMAN) |
| :------: | :---: | :---: |
| Nvidia Jetson Nano 2GB | $59 | 16,061,245 (based on [this](https://bir-robotic.ir/product/%D8%A8%D8%B1%D8%AF-%D8%AA%D9%88%D8%B3%D8%B9%D9%87-%D8%AC%D8%AA%D8%B3%D8%A7%D9%86-%D9%86%D8%A7%D9%86%D9%88-jetson-nano-%D9%85%D8%AD%D8%B5%D9%88%D9%84-%D8%A7%D9%86%D9%88%DB%8C%D8%AF%DB%8C%D8%A7/)|
| Intel compute stick 2 | $99 | 5,320,754 (based on [this](https://bir-robotic.ir/product/%DA%A9%DB%8C%D8%AA-%D9%87%D9%88%D8%B4-%D9%85%D8%B5%D9%86%D9%88%D8%B9%DB%8C-intel-neural-compute-stick-2/)) 
| Google Coral dev Borad | $129 | 8,751,400 (based on [this](https://esys.ir/Product_Detail.aspx?Type=3&Id=1657)) 

However, because of recent global chip shortage, Nvidia jetson is not available in Amazon and the prices are not stable.

## Size Comparison

In this picture you can see the size of each hardware.

![Size comparison](./instructions/images/7.jpeg)


This table compares each hardware in terms of the size of the board.

| NCS2 | Coral Dev board | Nvidia Jetson Nano 2GB |
| :---: | :---: | :---: |
| 72.5 mm x 27 mm | 88 mm x 60 mm x 24 mm | 100 mm x 80 mm x 29 mm

## Benchmark 
Nvidia has performed some benchmark that can be found in the [nvidia developer website](https://developer.nvidia.com/embedded/jetson-nano-dl-inference-benchmarks). This image shows a summarized result of the benchmark. The results has been measurd in FPS (frames per second). 

![benchmark results](./instructions/images/7.png)

Some results are not available (mostly for the Coral dev board). That's because of the limited software support of the Coral dev board. One can only use **TensorFlow lite** to develop a neural network. Plus, not all of its features are available. You can only use **INT8** for quantization. 

## Software
As I mentioned in the previous section, Coral dev board is pretty limited in software. You can only use TensorFlow lite (not all of its features) and Ubuntu as the host OS. 

NCS2 uses OpenVino as the inference engine. You can use almost any framework you want as you can use ONNX with OpenVino. So, the software isn't strictly limited.

However, the best software support belongs to the Nvidia Jetson Nano. You can use CUDA, Tensorrt and ONNX. So, you can do almost anything you can do with a PC! Nvidia provides a OS image that you can install on the board. So, you don't need another host PC. But, NCS2 and Coral dev board need another host PC. For example you can use Raspberry Pi as the host PC.

## Summary
I summarize all three hardware in terms of their advantages and disadvantages.

### NCS2:
pros: Support Windows, fast deployment, good selection of models.

cons: Relatively slower inference speed and higher price

### Coral Dev Board:
pros: Better performance in some cased, comes with Wifi

cons: Limited training resources, AI models and software libraries e.g. OpenCV is not supported

### Nvidia Jetson Nano 2GB:
pros: Good software ecosystem and resources, additional software libraries

cons: Slightly bulky

___

Another test has been performed on all of the hardware by Imran Bangash. You can refer to [here](https://towardsdatascience.com/nvidia-jetson-nano-vs-google-coral-vs-intel-ncs-a-comparison-9f950ee88f0d) for more information. 
