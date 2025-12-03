CXX = g++


CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic -D_GLIBCXX_USE_NANOSLEEP


TARGET = main

	
OBJS = main.o modAlphaCipher.o


$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)


main.o: main.cpp modAlphaCipher.h
	$(CXX) $(CXXFLAGS) -c main.cpp


modAlphaCipher.o: modAlphaCipher.cpp modAlphaCipher.h
	$(CXX) $(CXXFLAGS) -c modAlphaCipher.cpp


clean:
	rm -f $(TARGET) $(OBJS)
