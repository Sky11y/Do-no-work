NAME		= do_no_work

SFML_ROOT	= $(HOME)/Libraries/SFML-2.5.1-install


CXX			= g++
CXXFLAGS	= -Wall -Wextra
DEPFLAGS	= -MMD -MP
LDFLAGS		= -L$(SFML_ROOT)/lib -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-network -lsfml-system
INCFLAGS	= -I$(INCDIR) -I$(SFML_ROOT)/include

BUILDDIR	= build/
SRCDIR		= src/
INCDIR		= inc/

SRC			= $(wildcard $(SRCDIR)*.cpp)
OBJ			= $(patsubst $(SRCDIR)%.cpp, $(BUILDDIR)%.o, $(SRC))
DEP			= $(OBJ:.o=.d)

all:		$(NAME)

$(NAME):	$(OBJ)
			$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

$(BUILDDIR)%.o: $(SRCDIR)%.cpp | $(BUILDDIR)
			$(CXX) $(CXXFLAGS) $(DEPFLAGS) $(INCFLAGS) -c $< -o $@

$(BUILDDIR):
			mkdir -p $@

-include $(DEP)

clean:
			rm -rf $(BUILDDIR)

fclean:		clean
			rm -f $(NAME)

re:			fclean all

run: $(NAME)
	export LD_LIBRARY_PATH="${HOME}/Libraries/SFML-2.5.1-install/lib" && ./$(NAME)

debug:		CXXFLAGS += -g -DDEBUG
debug:		$(NAME)

.PHONY:		all clean fclean re debug
