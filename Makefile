include config.mk

test: test.c test.h test.wav.c
	$(CC) ${CFLAGS} test.c log.c test.wav.c wav.c -lm -o test ${LIBS}

test.wav: test
	./test

notes.txt:
	echo "/*      ampl  freq      start  duration       fade(amplitude and frequency resp.)*/\n\
{    0.5f, 329.628,  0.0f,  3,                      true,      false        },\n\
{    0.5f, 391.995f, 0.0f,  3,                      true,      false        }" >> notes.txt

debug:
	$(MAKE) DEBUG=1

fuzzy:
	clang-tidy *.c

.PHONY: fuzzy debug

