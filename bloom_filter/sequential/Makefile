APP_NAME = bloom_filter_seq test_bloom_advanced test_bloom test_bloom_seq

OBJS = bloom_filter_seq.o test_bloom_advanced.o test_bloom.o test_bloom_seq.o

CXX = g++
CXXFLAGS = -Wall -O3 -std=c++20 -m64 -I. -Wno-unknown-pragmas

all: $(APP_NAME)

$(APP_NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f *.o $(APP_NAME)
