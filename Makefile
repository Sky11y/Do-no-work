NAME		= do_no_work

CXX			= g++
CXXFLAGS	= -Wall -Wextra
DEPFLAGS	= -MMD -MP
LDFLAGS		= -lsfml-graphics -lsfml-system -lsfml-window
INCFLAGS	= -I$(INCDIR)

BUILDDIR	= build/
SRCDIR		= src/
INCDIR		= inc/
OBJDIR		= obj/

SRC			= $(wildcard $(SRCDIR)*.cpp)
OBJ			= $(patsubst $(SRCDIR)%.cpp, $(OBJDIR)%.o, $(SRC))
DEP			= $(OBJ:.o=.d)

all:		$(NAME)

$(NAME):	$(OBJ)
			$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

$(OBJDIR)%.o: $(SRCDIR)%.cpp | $(OBJDIR)
			$(CXX) $(CXXFLAGS) $(DEPFLAGS) $(INCFLAGS) -c $< -o $@

$(OBJDIR):
			mkdir -p $@

-include $(DEP)

clean:
			rm -rf $(OBJDIR)

fclean:		clean
			rm -f $(NAME)

re:			fclean all

debug:		CXXFLAGS += -g -DDEBUG
debug:		$(NAME)

run: $(NAME)
	./$(NAME)

.PHONY:		all clean fclean re debug
