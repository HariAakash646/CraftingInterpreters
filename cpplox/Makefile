CXX      = g++-15

SRC_DIRS := . scanner parser interpreter
INCLUDES := $(addprefix -I,$(SRC_DIRS))

CXXFLAGS = -std=c++23 -Wall -Wextra $(INCLUDES) -g -O3
SANITIZE = -fsanitize=address,undefined -fno-omit-frame-pointer


MAINS       = main.cpp
SHARED      = $(filter-out $(MAINS), $(foreach d,$(SRC_DIRS),$(wildcard $(d)/*.cpp)))
SHARED_OBJS = $(patsubst %.cpp,build/%.o,$(SHARED))

OBJS       = $(SHARED_OBJS)
DEBUG_OBJS = $(OBJS:.o=.debug.o)

TARGET = build/cpplox
# OTHER  = ast_printer

all: $(TARGET)

debug: $(TARGET)-debug

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(TARGET)-debug: $(DEBUG_OBJS)
	$(CXX) $(CXXFLAGS) $(SANITIZE) -o $@ $^

# $(OTHER): ast_printer.o $(SHARED_OBJS)
# 	$(CXX) $(CXXFLAGS) -o $@ $^

build/%.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/%.debug.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(SANITIZE) -c $< -o $@

clean:
	rm -rf build/ $(TARGET) $(TARGET)-debug $(OTHER)

.PHONY: all debug clean