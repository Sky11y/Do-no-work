NAME		= do_no_work

CXX			= g++
CXXFLAGS	= -Wall -Wextra
DEPFLAGS	= -MMD -MP
LDFLAGS		= -lsfml-graphics -lsfml-system -lsfml-window
INCFLAGS	= -I$(INCDIR)

BUILLDDIR	= build/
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

debug:		CXXFLAGS += -g -DDEBUG
debug:		$(NAME)

.PHONY:		all clean fclean re debug
