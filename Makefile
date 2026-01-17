make:
	gcc inc/* src/* -o obj/dct-image-compression -lm

clean:
	rm obj/*

debug:
	gcc -g -O0 -Wall -Wextra inc/* src/* -o obj/dct-image-compression -lm
