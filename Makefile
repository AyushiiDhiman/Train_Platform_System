CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET   = train_system

SRCS = main.cpp \
       time_utils.cpp \
       file_handler.cpp \
       input_module.cpp \
       sorting_module.cpp \
       priority_queue_module.cpp \
       platform_manager.cpp \
       allocation_module.cpp \
       output_module.cpp \
       query_module.cpp \
       delay_module.cpp \
       reallocation_module.cpp \
       add_train_module.cpp

OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TARGET)

run: all
	./$(TARGET)

.PHONY: all clean run
