# -*- MakeFile -*-


main: main.cpp
	g++ main.cpp \
		-I onnxGPU -L ./onnxGPU/lib -lonnxruntime -o main

clean: 
	rm -f main
