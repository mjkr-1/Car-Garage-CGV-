CC = cc
CFLAGS = -std=c11 -Wall -Wextra -O2
UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
  GUI_LIBS = -framework OpenGL -framework GLUT -lm
  CFLAGS += -DGL_SILENCE_DEPRECATION
else
  GUI_LIBS = -lglut -lGLU -lGL -lm
endif

.PHONY: all test clean
all: nightshift_ultimate
nightshift_ultimate: nightshift_ultimate.c race_physics.h
	$(CC) $(CFLAGS) nightshift_ultimate.c -o $@ $(GUI_LIBS)

test: 
	$(CC) -std=c11 -Wall -Wextra -Werror tests/test_physics.c -o tests/test_physics -lm
	./tests/test_physics

clean:
	rm -f nightshift_ultimate tests/test_physics
