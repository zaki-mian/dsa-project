CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -O2 -Iinclude

TARGET   := campus_assistant
SRCS     := src/StudentList.cpp \
            src/ServiceDesk.cpp \
            src/LookupEngine.cpp \
            src/CourseCatalog.cpp \
            src/CampusGraph.cpp \
            src/HuffmanCodec.cpp \
            src/SeedData.cpp \
            tests/TestRunner.cpp \
            src/main.cpp

OBJS     := $(SRCS:.cpp=.o)

.PHONY: all test eval clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

test: $(TARGET)
	./$(TARGET) --test

eval: $(TARGET)
	./$(TARGET) --eval

clean:
	rm -f $(OBJS) $(TARGET)
