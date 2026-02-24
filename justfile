CFLAGS := "-Iinclude -Wall -Wextra -Werror"

build_lib:
        gcc {{CFLAGS}} -c src/*.c
        ar rc libstu.a *.o
        rm -f *.o

test: build_lib
        gcc {{CFLAGS}} test/*.c -L. -lstu -lcriterion -o unit_test.out
        ./unit_test.out

clean:
        find . -name "*~" -delete -print -o -name "*#" -delete -print -o -name "*.o" -delete -print -o -name "*.gch" -delete -print -o -name "a.out" -delete -print -o -name "vgcore*" -delete -print
        rm -f libstu.a unit_test.out
