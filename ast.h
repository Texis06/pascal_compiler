#ifndef __ast_h__
#define __ast_h__

struct _Expr {
  enum { E_INTEGER, E_REAL, E_BOOL, E_VAR, E_OPERATION } kind;
  union {
    int    intValue;
    double realValue;
    int    boolValue;
    char*  name;
    struct {
      int operator;
      struct _Expr* left;
      struct _Expr* right;
    } op;
  } attr;
};
typedef struct _Expr Expr;

enum { T_INTEGER, T_REAL, T_BOOL };

struct _Decl {
  char* name;
  int   type;
  struct _Decl* next;
};
typedef struct _Decl Decl;

struct _Stmt {
  enum { S_ASSIGN, S_WHILE, S_IF, S_BLOCK, S_READ, S_WRITE } kind;
  char* name;
  Expr* expr;
  struct _Stmt* body;
  struct _Stmt* elseBody;
  struct _Stmt* next;
};
typedef struct _Stmt Stmt;

struct _Program {
  char* name;
  Decl* decls;
  Stmt* body;
};
typedef struct _Program Program;

Expr* ast_integer(int v);
Expr* ast_real(double v);
Expr* ast_bool(int v);
Expr* ast_var(char* name);
Expr* ast_operation(int operator, Expr* left, Expr* right);

Decl* ast_decl(char* name);
Decl* decl_append(Decl* list, Decl* item);
void  decl_set_type(Decl* list, int type);

Stmt* ast_assign(char* name, Expr* e);
Stmt* ast_while(Expr* cond, Stmt* body);
Stmt* ast_if(Expr* cond, Stmt* thenPart, Stmt* elsePart);
Stmt* ast_block(Stmt* body);
Stmt* ast_read(char* name);
Stmt* ast_write(Expr* e);
Stmt* stmt_append(Stmt* list, Stmt* item);

Program* ast_program(char* name, Decl* decls, Stmt* body);

#endif
