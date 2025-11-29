CXX = g++
CXXFLAGS = -std=c++17 -O2

OBJS = main.o pipeline.o filters.o utils.o

all: mega

mega: $(OBJS)
	$(CXX) $(CXXFLAGS) -o mega $(OBJS)

main.o: main.cpp pipeline.h filters.h utils.h
pipeline.o: pipeline.cpp pipeline.h filters.h
filters.o: filters.cpp filters.h utils.h
utils.o: utils.cpp utils.h pipeline.h

clean:
	rm -f *.o mega
