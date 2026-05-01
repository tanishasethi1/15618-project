APP_NAME = wu_manber benchmark_wu_manber_seq

OBJS = wu_manber.o benchmark_wu_manber_seq.o

CXX = g++
CXXFLAGS = -Wall -O3 -std=c++20 -m64 -I. -Wno-unknown-pragmas

all: $(APP_NAME)

$(APP_NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f *.o $(APP_NAME)
