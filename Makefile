CC = clang
CFLAGS = -O2 -Wall -Wextra -std=c11
FRAMEWORKS = -framework IOKit -framework CoreFoundation -framework ApplicationServices

mouse-gesto: main.c
	$(CC) $(CFLAGS) -o $@ main.c $(FRAMEWORKS)

clean:
	rm -f mouse-gesto

.PHONY: clean
