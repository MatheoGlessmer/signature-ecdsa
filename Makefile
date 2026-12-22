CXX = g++
CXXFLAGS = -Wall -Wextra 
CPPFLAGS = -Iheader

SRCS      := $(wildcard src/*.cpp)
TEST_SRCS := $(wildcard tests/*.cpp)
OBJS      := $(SRCS:src/%.cpp=build/%.o)
TEST_OBJS := $(TEST_SRCS:tests/%.cpp=build/tests/%.o)



.PHONY: clean all

all: $(OBJS) $(TEST_OBJS)
	$(CXX) $(CPPFLAGS) $(CXXFLAG) $^ -o ecdsa_test.exe

build/%.o : src/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

build/tests/%.o : tests/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf build
	rm ecdsa_test.exe

