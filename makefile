


build-test:
	gcc -DDEBUG_MODE src/main.c src/lib/core.c src/lib/compress.c src/lib/zero.c -lpthread -o test/zr
