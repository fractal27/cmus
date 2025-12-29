# CMus

> Warning: this is not ready for production, its just a test
> so use this aware that it may have bugs that I haven't fully tested.

You can make simple music with c editing the notes.txt and re-compiling, then `make run` will
run mpv on the newly generated (uncompressed) `test.wav`.
Later I will probably implement different formats, like mp3, mp4, avi, ecc.. but not now, this is just a test.

The library is very general and bloat-free, the only dependency is the math library and libc. Feel free to contribute whichever way you want.


## Supports

- Wav integer format
- smoothstep fade(amplitude and frequency)
- different notes in parallelal.

## May implement

- Upscaling
- Other different fade functions
- different channel notes.
- note macros?
