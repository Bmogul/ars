compiler := gcc
targets := main.c miniaudio.h

build: main.c
	echo "Creating executable"
	$(compiler) $(targets) -o app.o -lm
