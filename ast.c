#include <stdlib.h>
#include "ast.h"

Expr* ast_integer(int v) {
  Expr* node = (Expr*) malloc(sizeof(Expr));
  node->kind = E_INTEGER;
  node->attr.intValue = v;
  return node;
}

Expr* ast_real(double v) {
  Expr* node = (Expr*) malloc(sizeof(Expr));
  node->kind = E_REAL;
  node->attr.realValue = v;
  return node;
}

Expr* ast_bool(int v) {
  Expr* node = (Expr*) malloc(sizeof(Expr));
  node->kind = E_BOOL;
  node->attr.boolValue = v;
  return node;
}

Expr* ast_var(char* name) {
  Expr* node = (Expr*) malloc(sizeof(Expr));
  node->kind = E_VAR;
  node->attr.name = name;
  return node;
}

Expr* ast_operation(int operator, Expr* left, Expr* right) {
  Expr* node = (Expr*) malloc(sizeof(Expr));
  node->kind = E_OPERATION;
  node->attr.op.operator = operator;
  node->attr.op.left = left;
  node->attr.op.right = right;
  return node;
}

Decl* ast_decl(char* name) {
  Decl* node = (Decl*) malloc(sizeof(Decl));
  node->name = name;
  node->type = T_INTEGER;
  node->next = NULL;
  return node;
}

Decl* decl_append(Decl* list, Decl* item) {
  if (list == NULL) return item;
  Decl* last = list;
  while (last->next != NULL) {
    last = last->next;
  }
  last->next = item;
  return list;
}

void decl_set_type(Decl* list, int type) {
  Decl* d = list;
  while (d != NULL) {
    d->type = type;
    d = d->next;
  }
}

Stmt* new_stmt(int kind) {
  Stmt* node = (Stmt*) malloc(sizeof(Stmt));
  node->kind = kind;
  node->name = NULL;
  node->expr = NULL;
  node->body = NULL;
  node->elseBody = NULL;
  node->next = NULL;
  return node;
}

Stmt* ast_assign(char* name, Expr* e) {
  Stmt* node = new_stmt(S_ASSIGN);
  node->name = name;
  node->expr = e;
  return node;
}

Stmt* ast_while(Expr* cond, Stmt* body) {
  Stmt* node = new_stmt(S_WHILE);
  node->expr = cond;
  node->body = body;
  return node;
}

Stmt* ast_if(Expr* cond, Stmt* thenPart, Stmt* elsePart) {
  Stmt* node = new_stmt(S_IF);
  node->expr = cond;
  node->body = thenPart;
  node->elseBody = elsePart;
  return node;
}

Stmt* ast_block(Stmt* body) {
  Stmt* node = new_stmt(S_BLOCK);
  node->body = body;
  return node;
}

Stmt* ast_read(char* name) {
  Stmt* node = new_stmt(S_READ);
  node->name = name;
  return node;
}

Stmt* ast_write(Expr* e) {
  Stmt* node = new_stmt(S_WRITE);
  node->expr = e;
  return node;
}

Stmt* stmt_append(Stmt* list, Stmt* item) {
  if (list == NULL) return item;
  Stmt* last = list;
  while (last->next != NULL) {
    last = last->next;
  }
  last->next = item;
  return list;
}

Program* ast_program(char* name, Decl* decls, Stmt* body) {
  Program* node = (Program*) malloc(sizeof(Program));
  node->name = name;
  node->decls = decls;
  node->body = body;
  return node;
}
