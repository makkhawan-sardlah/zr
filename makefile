


build-test:
	rm ./test/zr
	gcc -DDEBUG_MODE src/main.c src/lib/core.c src/lib/compress.c -lpthread -o test/zr
