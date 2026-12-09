CXX      = g++-15
CXXFLAGS = -std=c++23 -Wall -Wextra -g
SANITIZE = -fsanitize=address,undefined -fno-omit-frame-pointer

MAINS       = main.cpp
SHARED      = $(filter-out $(MAINS), $(wildcard *.cpp))
SHARED_OBJS = $(SHARED:.cpp=.o)

OBJS       = main.o $(SHARED_OBJS)
DEBUG_OBJS = $(OBJS:.o=.debug.o)

TARGET = cpplox
# OTHER  = ast_printer

all: $(TARGET) $(OTHER)

debug: $(TARGET)-debug

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(TARGET)-debug: $(DEBUG_OBJS)
	$(CXX) $(CXXFLAGS) $(SANITIZE) -o $@ $^

# $(OTHER): ast_printer.o $(SHARED_OBJS)
# 	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

%.debug.o: %.cpp
	$(CXX) $(CXXFLAGS) $(SANITIZE) -c $< -o $@

clean:
	rm -f *.o $(TARGET) $(TARGET)-debug $(OTHER)

.PHONY: all debug clean