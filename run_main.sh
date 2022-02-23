#/usr/bin/bash
for ((x = 0; x < $1; x++ ))
do
	./main 640 640 1 1 &
done

