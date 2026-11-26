CXX ?= g++
CXXFLAGS ?= -Wall -O2

hamurabi: Hamurabi.cpp
	$(CXX) $(CXXFLAGS) -o $@ Hamurabi.cpp

clean:
	rm -f hamurabi hamurabi-draft

.PHONY: clean
