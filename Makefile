all: main

main: y.tab.c lex.yy.c main.c data.c env.c eval.c bop.c error.c
	gcc -Wall y.tab.c lex.yy.c main.c data.c env.c eval.c bop.c error.c -o main

y.tab.c y.tab.h: ast.y
	bison -dy ast.y

lex.yy.c: token.l
	flex token.l

clean:
	rm -f main y.tab.c lex.yy.c y.tab.h lex.yy.o

zip:
	zip -r main.zip Makefile README.md tests.txt ast.y token.l main.c data.c data.h env.c env.h eval.c eval.h bop.c bop.h error.c error.h
