# -*- MakeFile -*-


main: main.cpp
	g++ main.cpp \
		-L ./onnxGPU/lib -lonnxruntime -o main

clean: 
	rm -f main
