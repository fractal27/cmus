
test: test.c test.h test.wav.c
	$(CC) -O3 -march=native test.c test.h log.c test.wav.c wav.c -lm -o test && ./test && mpv test.wav

notes.txt:
	echo "/*      ampl  freq      start  duration       fade(amplitude and frequency resp.)*/\n\
{    0.5f, 329.628,  0.0f,  3,                      true,      false        },\n\
{    0.5f, 391.995f, 0.0f,  3,                      true,      false        }" >> notes.txt
