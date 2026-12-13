# OG Deathstar Makefile!

CC      = gcc
CFLAGS  = -Wall -Wextra -g -Iengine/include -Igame/include
LDLIBS  = -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf

BDIR       = build
ENG_SRC		= $(wildcard engine/src/*.c)
GAME_SRC   = $(wildcard game/src/*.c)
OBJ        = $(patsubst %.c,$(BDIR)/%.o,$(ENG_SRC) $(GAME_SRC))
DEP        = $(OBJ:.o=.d)


ds.exe: $(OBJ)
	$(CC) $(OBJ) $(LDLIBS) -o $@

$(BDIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -rf $(BDIR) ds.exe

.PHONY: clean

-include $(DEP)