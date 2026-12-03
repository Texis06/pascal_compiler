all: pascal

parser.tab.c parser.tab.h: parser.y
	bison -d parser.y

lex.yy.c: lexer.l parser.tab.h
	flex lexer.l

pascal: parser.tab.c lex.yy.c ast.c main.c
	gcc -o pascal parser.tab.c lex.yy.c ast.c main.c

clean:
	rm -f pascal parser.tab.c parser.tab.h lex.yy.c
