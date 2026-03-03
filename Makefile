TARGET = nanotekspice

CXX = clang++
TXX = g++
CXXFLAGS = -Wall -Wextra -std=c++20 -g

INC = -I include
INC += -I include/Component

SRC = src/main.cpp

SRC += src/logger/logger.cpp

## Shell
SRC += src/shell/constructor.cpp
SRC += src/shell/executeCommand.cpp
SRC += src/shell/run.cpp
SRC += src/shell/commands/display.cpp
SRC += src/shell/commands/exit.cpp
SRC += src/shell/commands/helper.cpp
SRC += src/shell/commands/inputValue.cpp
SRC += src/shell/commands/loop.cpp
SRC += src/shell/commands/simulate.cpp

## Gate
SRC += src/Gate/nor.cpp

## Component Clock
SRC += src/Component/Clock/ClockCompute.cpp
SRC += src/Component/Clock/ClockSimulate.cpp
SRC += src/Component/Clock/Constructor.cpp

## Component False
SRC += src/Component/False/Constructor.cpp
SRC += src/Component/False/FalseCompute.cpp
SRC += src/Component/False/FalseSimulate.cpp

## Component Input
SRC += src/Component/Input/Constructor.cpp
SRC += src/Component/Input/InputCompute.cpp
SRC += src/Component/Input/InputSimulate.cpp

## Component Output
SRC += src/Component/Output/Constructor.cpp
SRC += src/Component/Output/OutputCompute.cpp
SRC += src/Component/Output/OutputSimulate.cpp

## Component True
SRC += src/Component/True/Constructor.cpp
SRC += src/Component/True/TrueCompute.cpp
SRC += src/Component/True/TrueSimulate.cpp

## Component Advanced
SRC += src/Component/advanced/C4013.cpp
SRC += src/Component/advanced/C2716.cpp
SRC += src/Component/advanced/C4040.cpp
SRC += src/Component/advanced/logger.cpp

##Factory
SRC += src/factory/getComponent.cpp
SRC += src/factory/circuit/circuit.cpp
SRC += src/bluePrint/bluePrintParser.cpp

##Circuit
SRC += src/circuit/circuit.cpp
SRC += src/nano.cpp

##Utils
SRC += src/utils/split.cpp

SRC_EXCLUDE_MAIN	=	$(filter-out src/main.cpp, $(SRC))

OBJ = $(SRC:.cpp=.o)


all: $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $(TARGET) 

clean:
	@ $(RM) $(OBJ)
	@ find . -name "*.gcno" -delete
	@ find . -name "*.gcda" -delete
	@ $(LOG_TIME) "$(C_YELLOW) RM $(C_PURPLE) $(OBJ) $(C_RESET)"

fclean: clean
	@ $(RM) $(TARGET)
	@ $(RM) $(TEST_TARGET)
	@ $(LOG_TIME) "$(C_YELLOW) RM $(C_PURPLE) $(TARGET) & $(TEST_TARGET) $(C_RESET)"
	rm -f tests/*.o
	rm -f unit_tests



.NOTPARALLEL: re
re:	fclean all

.PHONY: all clean fclean re tests tests_run

TEST_TARGET = unit_tests
SRC_TESTS = tests/test.cpp
SRC_NO_MAIN = $(filter-out src/main.cpp, $(SRC))
LIBS_TESTS = -lcriterion --coverage

tests: fclean
	$(TXX) $(SRC_TESTS) $(SRC_NO_MAIN) $(CXXFLAGS) $(INC) -o $(TEST_TARGET) $(LIBS_TESTS)
	gcovr --exclude ./tests

tests_run: tests
	./$(TEST_TARGET)

PREFIX ?=
BINDIR ?= $(PREFIX)/bin

.PHONY: install uninstall
install: $(NAME_release)
	install -Dm755 -t $(BINDIR) $(NAME_release)

uninstall:
	$(RM) $(BINDIR)/$(NAME_release)

V ?= 0
ifneq ($(V),0)
  Q :=
else
  Q := @
endif

ifneq ($(shell command -v tput),)
  ifneq ($(shell tput colors),0)

mk-color = \e[$(strip $1)m

C_BEGIN := \033[A
C_RESET := $(call mk-color, 00)

C_RED := $(call mk-color, 31)
C_GREEN := $(call mk-color, 32)
C_YELLOW := $(call mk-color, 33)
C_BLUE := $(call mk-color, 34)
C_PURPLE := $(call mk-color, 35)
C_CYAN := $(call mk-color, 36)

  endif
endif

NOW = $(shell date +%s%3N)

ifndef STIME
STIME := $(call NOW)
endif

TIME_NS = $(shell expr $(call NOW) - $(STIME))
TIME_MS = $(shell expr $(call TIME_NS))

BOXIFY = "[$(C_BLUE)$(1)$(C_RESET)] $(2)"

ifneq ($(shell command -v printf),)
  LOG_TIME = printf $(call BOXIFY, %6s ,$(strip %b\n)) "$(call TIME_MS)"
else
  LOG_TIME = echo -e $(call BOXIFY, $(call TIME_MS) ,)
endif
