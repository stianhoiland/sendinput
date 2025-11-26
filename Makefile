.POSIX:
.SUFFIXES:
.PHONY: clean run debug zip release install start

CC         = c99
NOLIBC     = -nostartfiles -fno-builtin
WARNINGS   = -Wall -Wextra -pedantic -Wno-unused-parameter
EXE        = sendinput.exe

ifdef RELEASE
CFLAGS    += $(NOLIBC) -Os -DNDEBUG=1
LDFLAGS   += -s
else
CFLAGS    += $(NOLIBC) $(WARNINGS) -ggdb3 -Og -D_DEBUG=1 -DDEBUG=1
endif

$(EXE): src/sendinput.c # res/sendinput.o
	$(CC) $(CFLAGS) $(LDFLAGS) $(INCLUDE) -o $@ $^ $(LDLIBS)

%.o: %.rc
	windres -I res/ -o $@ $^

clean:
	rm $(EXE) res/main.o || true

run: $(EXE)
	pkill $(EXE) || true
	gdb --batch --ex=run --args $(EXE)

debug: $(EXE)
	pkill $(EXE) || true
	gdb --ex=start --args $(EXE)

release: clean
	make RELEASE=1
	@printf '%s\n' $$'\x1b[31mREMEMBER TO UPDATE <insert> and <insert>\x1b[0m'

zip: $(EXE)
	zip -9 sendinput-v0.0.0-win-x86_64.zip $(EXE)

install: release
	pkill $(EXE) || true
	cp $(EXE) $(PREFIX)/"$(EXE)"

start:
	ystart $(PREFIX)/"$(EXE)"
