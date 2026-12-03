%code requires {
  #include <stdlib.h>
  #include "ast.h"
}

%union {
  int    ival;
  double rval;
  char*  sval;
  Expr*  expr;
  Decl*  decl;
  Stmt*  stmt;
}

%token <sval> ID
%token <ival> INT_LIT
%token <rval> REAL_LIT
%token PROGRAM VAR BEGIN_ END
%token WHILE DO IF THEN ELSE
%token INTEGER REAL BOOL TRUE FALSE
%token PLUS MINUS MULT SLASH DIV MOD
%token EQUAL NEQ LESS GREATER LEQ GEQ
%token AND OR NOT
%token READ WRITE
%token ASSIGN SEMICOLON COLON COMMA DOT LPAREN RPAREN

%type <expr> expr
%type <decl> opt_var declarations id_list
%type <stmt> statements statement
%type <ival> type

%nonassoc THEN
%nonassoc ELSE
%nonassoc EQUAL NEQ LESS GREATER LEQ GEQ
%left PLUS MINUS OR
%left MULT SLASH DIV MOD AND
%right NOT

%start program

%code {
  int yylex();
  void yyerror(const char* msg);
  extern Program* root;
}

%%

program:
    PROGRAM ID opt_var BEGIN_ statements END DOT
      { root = ast_program($2, $4, $6); }
  ;

opt_var:
    { $$ = NULL; }
  | VAR declarations    { $$ = $2; }
  ;

declarations:
    id_list COLON type SEMICOLON declarations
      { decl_set_type($1, $3); $$ = decl_append($1, $5); }
  | id_list COLON type SEMICOLON
      { decl_set_type($1, $3); $$ = $1; }
  ;

id_list:
    ID                { $$ = ast_decl($1); }
  | id_list COMMA ID  { $$ = decl_append($1, ast_decl($3)); }
  ;

type:
    INTEGER   { $$ = T_INTEGER; }
  | REAL      { $$ = T_REAL; }
  | BOOL      { $$ = T_BOOL; }
  ;

statements:
    statement                         { $$ = $1; }
  | statements SEMICOLON statement    { $$ = stmt_append($1, $3); }
  ;

statement:
    { $$ = NULL; }
  | ID ASSIGN expr                    { $$ = ast_assign($1, $3); }
  | WHILE expr DO statement           { $$ = ast_while($2, $4); }
  | IF expr THEN statement            { $$ = ast_if($2, $4, NULL); }
  | IF expr THEN statement ELSE statement   { $$ = ast_if($2, $4, $6); }
  | BEGIN_ statements END             { $$ = ast_block($2); }
  | WRITE LPAREN expr RPAREN          { $$ = ast_write($3); }
  | READ LPAREN ID RPAREN             { $$ = ast_read($3); }
  ;

expr:
    INT_LIT              { $$ = ast_integer($1); }
  | REAL_LIT             { $$ = ast_real($1); }
  | TRUE                 { $$ = ast_bool(1); }
  | FALSE                { $$ = ast_bool(0); }
  | ID                   { $$ = ast_var($1); }
  | LPAREN expr RPAREN   { $$ = $2; }
  | MINUS expr           { $$ = ast_operation(MINUS, ast_integer(0), $2); }
  | NOT expr             { $$ = ast_operation(NOT, $2, NULL); }
  | expr PLUS expr       { $$ = ast_operation(PLUS, $1, $3); }
  | expr MINUS expr      { $$ = ast_operation(MINUS, $1, $3); }
  | expr MULT expr       { $$ = ast_operation(MULT, $1, $3); }
  | expr SLASH expr      { $$ = ast_operation(SLASH, $1, $3); }
  | expr DIV expr        { $$ = ast_operation(DIV, $1, $3); }
  | expr MOD expr        { $$ = ast_operation(MOD, $1, $3); }
  | expr EQUAL expr      { $$ = ast_operation(EQUAL, $1, $3); }
  | expr NEQ expr        { $$ = ast_operation(NEQ, $1, $3); }
  | expr LESS expr       { $$ = ast_operation(LESS, $1, $3); }
  | expr GREATER expr    { $$ = ast_operation(GREATER, $1, $3); }
  | expr LEQ expr        { $$ = ast_operation(LEQ, $1, $3); }
  | expr GEQ expr        { $$ = ast_operation(GEQ, $1, $3); }
  | expr AND expr        { $$ = ast_operation(AND, $1, $3); }
  | expr OR expr         { $$ = ast_operation(OR, $1, $3); }
  ;

%%
