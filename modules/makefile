CXXFLAGS += -std=gnu++11
.PHONY: all test clean

all: KMP

KMP: KMP.cpp KMP.hpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o KMP KMP.cpp

test: tests.out
	./tests.out

tests.out: tests.cpp $(wildcard *.hpp)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -UNDEBUG -o $@ $<

clean:
	$(RM) KMP tests.out
