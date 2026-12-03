%option noyywrap yylineno case-insensitive

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "parser.tab.h"
%}

%%

[ \t\n\r]+              { }
\{[^}]*\}               { }

"program"               { return PROGRAM; }
"var"                   { return VAR; }
"begin"                 { return BEGIN_; }
"end"                   { return END; }
"while"                 { return WHILE; }
"do"                    { return DO; }
"if"                    { return IF; }
"then"                  { return THEN; }
"else"                  { return ELSE; }
"integer"               { return INTEGER; }
"real"                  { return REAL; }
"boolean"               { return BOOL; }
"true"                  { return TRUE; }
"false"                 { return FALSE; }
"not"                   { return NOT; }
"and"                   { return AND; }
"or"                    { return OR; }
"div"                   { return DIV; }
"mod"                   { return MOD; }
"read"                  { return READ; }
"write"                 { return WRITE; }

[0-9]+\.[0-9]+          { yylval.rval = atof(yytext); return REAL_LIT; }
[0-9]+                  { yylval.ival = atoi(yytext); return INT_LIT; }
[a-zA-Z][a-zA-Z0-9]*    { yylval.sval = strdup(yytext); return ID; }

":="                    { return ASSIGN; }
"<>"                    { return NEQ; }
"<="                    { return LEQ; }
">="                    { return GEQ; }
"="                     { return EQUAL; }
"<"                     { return LESS; }
">"                     { return GREATER; }
"+"                     { return PLUS; }
"-"                     { return MINUS; }
"*"                     { return MULT; }
"/"                     { return SLASH; }
"("                     { return LPAREN; }
")"                     { return RPAREN; }
";"                     { return SEMICOLON; }
":"                     { return COLON; }
","                     { return COMMA; }
"."                     { return DOT; }

.                       { printf("Line %d: unknown character '%s'\n", yylineno, yytext); exit(1); }

%%
