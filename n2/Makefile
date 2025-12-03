# Компилятор
CXX = g++

CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic -D_GLIBCXX_USE_NANOSLEEP


TARGET = table_cipher


SRCS = main.cpp table_cipher.cpp


OBJS = $(SRCS:.cpp=.o)


HEADERS = table_cipher.h


$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)


%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@


clean:
	rm -f $(TARGET) $(OBJS)
