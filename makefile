CC       = clang
CFLAGS   = -Wall -Wextra -Iinclude
DEBUG    = -g -O0
RELEASE  = -O3 -mcpu=native -ffast-math
LDLIBS   = -lm

PYINC    = $(shell python3-config --includes)
PYLIBS   = $(shell python3-config --ldflags --embed)

OBJS = build/main.o build/fourier_transform.o build/miniaudio.o build/graph.o

all: build/main

build/main: $(OBJS)
	$(CC) $(RELEASE) -o $@ $^ $(LDLIBS) $(PYLIBS)

build/main.o: src/main.c include/fourier_transform.h include/graph.h include/miniaudio.h | build
	$(CC) $(RELEASE) -Iinclude -w -c $< -o $@

build/fourier_transform.o: src/fourier_transform.c include/fourier_transform.h include/graph.h include/miniaudio.h | build
	$(CC) $(RELEASE) -Iinclude -w -c $< -o $@

build/graph.o: src/graph.c include/graph.h | build
	$(CC) $(RELEASE) -Iinclude $(PYINC) -w -c $< -o $@

build/miniaudio.o: src/miniaudio.c include/miniaudio.h | build
	$(CC) $(RELEASE) -Iinclude -w -c $< -o $@

debug: src/main.c src/fourier_transform.c src/miniaudio.c src/graph.c | build
	$(CC) $(CFLAGS) $(DEBUG) $(PYINC) -o build/main_debug $^ $(LDLIBS) $(PYLIBS)

clean:
	rm -rf build