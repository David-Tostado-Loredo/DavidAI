CXX ?= g++
CXXFLAGS ?= -Wall -Werror -pedantic -g --std=c++17 -Wno-sign-compare -Wno-comment

test: davidAi.cpp
	$(CXX) $(CXXFLAGS) davidAI.cpp -o test.exe