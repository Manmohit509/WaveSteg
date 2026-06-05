##
## EPITECH PROJECT, 2026
## Stone Analysis
## File description:
## Makefile

CXX	?=	g++

SRC     =   src/main.cpp	\
			src/DFT.cpp 	\
			src/Mode.cpp 	\
			src/WavFile.cpp

TESTS_SRC	=	tests/test_dft.cpp		\
				tests/test_wavfile.cpp	\
				src/DFT.cpp 			\
				src/Mode.cpp 			\
				src/WavFile.cpp

OBJ     =       $(SRC:.cpp=.o)

NAME    =       stone_analysis

CPPFLAGS	=	-iquote include

CRITERION_FLAGS	=	-lcriterion

all:    $(NAME)

$(NAME):        $(OBJ)
		$(CXX) $(CPPFLAGS) -o $(NAME) $(OBJ)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re:     fclean all

unit_tests: fclean
	$(CXX) $(CPPFLAGS) -o unit_tests $(TESTS_SRC) $(CRITERION_FLAGS)

tests_run: unit_tests
	-./unit_tests

.PHONY = all clean fclean re unit_tests tests_run