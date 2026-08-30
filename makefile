CXX = g++
CC = gcc
CXXFLAGS = -std=c++11 -Wall -O2
CFLAGS = -Wall -O2

TARGET = search_engine
OBJS = main.o preprocessing.o indexing.o search.o porter.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp preprocessing.h indexing.h search.h
	$(CXX) $(CXXFLAGS) -c main.cpp

preprocessing.o: preprocessing.cpp preprocessing.h porter.h
	$(CXX) $(CXXFLAGS) -c preprocessing.cpp

indexing.o: indexing.cpp indexing.h
	$(CXX) $(CXXFLAGS) -c indexing.cpp

search.o: search.cpp search.h preprocessing.h
	$(CXX) $(CXXFLAGS) -c search.cpp

porter.o: porter.c porter.h
	$(CC) $(CFLAGS) -c porter.c

# Run command to execute the compiled program
run: $(TARGET)
	./$(TARGET)

clean:
	rm -f *.o $(TARGET) *_processed.all *_cran.index *_search_results.txt