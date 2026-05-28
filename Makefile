
NAME := myapp
PROJDIR := .

SRCS := main.cpp src/unicode_conversion.cpp
LIBS := 
TEST_NAME := unicode_conversion_test
TEST_SRCS := tests/unicode_conversion_test.cpp src/unicode_conversion.cpp
TEST_LIBS := $(shell pkg-config --libs gtest) -lpthread
TEST_CFLAGS := $(shell pkg-config --cflags gtest)

CC := gcc
CXX := g++
LD := $(CXX)
INCLUDEPATH :=
CFLAGS := -O3 $(INCLUDEPATH)
CXXFLAGS := -O3 -std=c++17 $(INCLUDEPATH)

OBJS := $(SRCS:%.c=%.o)
OBJS := $(OBJS:%.cpp=%.o)
OBJS := $(OBJS:%.cc=%.o)
DEPS := $(SRCS:%.c=%.d)
DEPS := $(DEPS:%.cpp=%.d)
DEPS := $(DEPS:%.cc=%.d)

all: $(NAME)

$(NAME): $(OBJS)
	$(LD) $(OBJS) -o $(NAME) $(LIBS)

$(TEST_NAME): $(TEST_SRCS)
	$(CXX) $(CXXFLAGS) $(TEST_CFLAGS) -I. $(TEST_SRCS) -o $(TEST_NAME) $(TEST_LIBS)

.c.o:
	$(CC) $(CFLAGS) -MMD -MP -MF $(<:%.c=%.d) -c $< -o $(<:%.c=%.o)

.cc.o:
	$(CXX) $(CXXFLAGS) -MMD -MP -MF $(<:%.cc=%.d) -c $< -o $(<:%.cc=%.o)

.cpp.o:
	$(CXX) $(CXXFLAGS) -MMD -MP -MF $(<:%.cpp=%.d) -c $< -o $(<:%.cpp=%.o)

.PHONY: clean
clean:
	-rm $(NAME)
	find $(PROJDIR) -name "*.o" -exec rm {} \;
	find $(PROJDIR) -name "*.d" -exec rm {} \;

.PHONY: run
run:
	./$(NAME)

.PHONY: test
test: $(TEST_NAME)
	./$(TEST_NAME)

.PHONY: install
install:
	install -m 755 $(NAME) ~/.local/bin/

.PHONY: uninstall
uninstall:
	rm ~/.local/bin/$(NAME)

-include $(DEPS)

