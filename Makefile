# -*- MakeFile -*-


main: main.cpp
	g++ main.cpp \
		-L ./onnxGPU/lib -lonnxruntime -lonnxruntime_providers_cuda \
		-lonnxruntime_providers_shared -lonnxruntime_providers_tensorrt \
		`pkg-config --cflags --libs opencv4` \
		 -o main

clean: 
	rm -f main