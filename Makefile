CC=gcc
CXX=g++
CFLAGS=-I./simulator -I./drivers -Wall -Wextra -std=gnu11
CXXFLAGS=-I./simulator -Wall -Wextra -std=gnu++17
AR=ar

all: bin/led_app

simulator/virtual_hw.o: simulator/virtual_hw.cpp simulator/virtual_hw.h
	$(CXX) $(CXXFLAGS) -c simulator/virtual_hw.cpp -o simulator/virtual_hw.o

drivers/led_driver.o: drivers/led_driver.c drivers/led_driver.h simulator/virtual_hw.h
	$(CC) $(CFLAGS) -c drivers/led_driver.c -o drivers/led_driver.o

bin/led_app: simulator/virtual_hw.o drivers/led_driver.o apps/led_app.c
	mkdir -p bin
	$(CC) $(CFLAGS) apps/led_app.c drivers/led_driver.o simulator/virtual_hw.o -lstdc++ -o bin/led_app

clean:
	rm -f simulator/*.o drivers/*.o bin/led_app

test: all
	python3 tests/test_led.py
