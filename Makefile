# -*- MakeFile -*-


main: main.cpp
	g++ main.cpp \
		-L/home/nima/onnxruntime/build/Linux/RelWithDebInfo -lonnxruntime \
		`pkg-config --cflags --libs opencv4` \
		 -o main

clean: 
	rm -f main