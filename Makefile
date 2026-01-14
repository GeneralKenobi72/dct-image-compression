make:
	gcc inc/* src/* -o obj/dct-image-compression -lm

clean:
	rm obj/*
