CC=gcc -w -lgsl -lgslcblas -O3

all: kpzgpu clean

kpzgpu: kpzgpu.o calc.o data.o list.o loop.o plot.o rng.o run.o save.o set.o step.o
	${CC} kpzgpu.o calc.o data.o list.o loop.o plot.o rng.o run.o save.o set.o step.o -o kpzgpu -L /opt/AMDAPP/lib/ -l OpenCL -lm

kpzgpu.o: kpzgpu.c
	${CC} -c -I /opt/AMDAPP/include/ kpzgpu.c -o kpzgpu.o

calc.o: calc.c
	${CC} -c -I /opt/AMDAPP/include/ calc.c -o calc.o

data.o: data.c
	${CC} -c -I /opt/AMDAPP/include/ data.c -o data.o

list.o: list.c
	${CC} -c -I /opt/AMDAPP/include/ list.c -o list.o

loop.o: loop.c
	${CC} -c -I /opt/AMDAPP/include/ loop.c -o loop.o

plot.o: plot.c
	${CC} -c -I /opt/AMDAPP/include/ plot.c -o plot.o

rng.o: rng.c
	${CC} -c -I /opt/AMDAPP/include/ rng.c -o rng.o

run.o: run.c
	${CC} -c -I /opt/AMDAPP/include/ run.c -o run.o

save.o: save.c
	${CC} -c -I /opt/AMDAPP/include/ save.c -o save.o

set.o: set.c
	${CC} -c -I /opt/AMDAPP/include/ set.c -o set.o

step.o: step.c
	${CC} -c -I /opt/AMDAPP/include/ step.c -o step.o

clean:
	rm *.o
