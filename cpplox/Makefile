CXX      = g++-15
CXXFLAGS = -std=c++23 -Wall -Wextra -g

MAINS       = main.cpp
SHARED      = $(filter-out $(MAINS), $(wildcard *.cpp))
SHARED_OBJS = $(SHARED:.cpp=.o)

TARGET = cpplox
# OTHER  = ast_printer

all: $(TARGET) $(OTHER)

$(TARGET): main.o $(SHARED_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# $(OTHER): ast_printer.o $(SHARED_OBJS)
# 	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f *.o $(TARGET) $(OTHER)

.PHONY: all clean