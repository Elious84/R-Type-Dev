##
## EPITECH PROJECT, 2025
## R-Type
## File description:
## Makefile
##

# Compiler
CXX	=	g++

# Flags
CXXFLAGS	=	-std=c++17 -Wall -Wextra -Werror -g3
CPPFLAGS	=	-Isrc

# Source files
MAIN_SRC	=	src/Main.cpp
MAIN_OBJ	=	$(MAIN_SRC:src/%.cpp=bin/%.o)
SRC	=	src/Entity.cpp	\
		src/Exceptions.cpp
OBJ	=	$(SRC:src/%.cpp=bin/%.o)

# Tests
TEST_SRC	=
TEST_OBJ	=	$(TEST_SRC:tests/%.cpp=bin/%.o)
CRITERION	=	--coverage -lcriterion

# Binaries
EXEC	=	rtype
TEST_EXEC	=	unit_tests

all:	$(EXEC)

$(EXEC):	$(MAIN_OBJ) $(OBJ)
	$(CXX) -o $(EXEC) $(MAIN_OBJ) $(OBJ) -lsfml-graphics -lsfml-window -lsfml-system

tests_run:	$(OBJ) $(TEST_OBJ)
	$(CXX) -o $(TEST_EXEC) $(OBJ) $(TEST_OBJ) $(CRITERION)
	./$(TEST_EXEC)

bin/%.o:	src/%.cpp | bin
	$(CXX) -c $< -o $@ $(CXXFLAGS) $(CPPFLAGS)

bin/%.o:	tests/%.cpp | bin
	$(CXX) -c $< -o $@ $(CXXFLAGS) $(CPPFLAGS)

bin:
	mkdir -p bin

clean:
	rm -rf bin
	rm -f *gcno
	rm -f *gcda

fclean:	clean
	rm -rf $(EXEC)
	rm -f $(TEST_EXEC)

re:	fclean all

.PHONY:	all clean fclean re tests_run
