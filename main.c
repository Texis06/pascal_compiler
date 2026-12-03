#include <stdio.h>
#include "ast.h"
#include "parser.tab.h"

extern FILE* yyin;
extern int yylineno;
extern char* yytext;
Program* root = NULL;

void yyerror(const char* msg) {
  printf("Line %d: %s - '%s'\n", yylineno, msg, yytext);
}

void indent(int level) {
  int i;
  for (i = 0; i < level; i++) {
    printf("  ");
  }
}

const char* op_name(int op) {
  switch (op) {
    case PLUS:    return "+";
    case MINUS:   return "-";
    case MULT:    return "*";
    case SLASH:   return "/";
    case DIV:     return "div";
    case MOD:     return "mod";
    case EQUAL:   return "=";
    case NEQ:     return "<>";
    case LESS:    return "<";
    case GREATER: return ">";
    case LEQ:     return "<=";
    case GEQ:     return ">=";
    case AND:     return "and";
    case OR:      return "or";
    case NOT:     return "not";
  }
  return "?";
}

const char* type_name(int type) {
  if (type == T_INTEGER) return "integer";
  if (type == T_REAL)    return "real";
  return "boolean";
}

void print_expr(Expr* e, int level) {
  indent(level);
  if (e->kind == E_INTEGER) {
    printf("Integer %d\n", e->attr.intValue);
  } else if (e->kind == E_REAL) {
    printf("Real %g\n", e->attr.realValue);
  } else if (e->kind == E_BOOL) {
    printf("Bool %s\n", e->attr.boolValue ? "true" : "false");
  } else if (e->kind == E_VAR) {
    printf("Var %s\n", e->attr.name);
  } else {
    printf("Op %s\n", op_name(e->attr.op.operator));
    print_expr(e->attr.op.left, level + 1);
    if (e->attr.op.right != NULL) {
      print_expr(e->attr.op.right, level + 1);
    }
  }
}

void print_stmt_list(Stmt* s, int level);

void print_stmt(Stmt* s, int level) {
  indent(level);
  if (s->kind == S_ASSIGN) {
    printf("Assign %s\n", s->name);
    print_expr(s->expr, level + 1);
  } else if (s->kind == S_WHILE) {
    printf("While\n");
    indent(level + 1);
    printf("Condition:\n");
    print_expr(s->expr, level + 2);
    indent(level + 1);
    printf("Body:\n");
    print_stmt_list(s->body, level + 2);
  } else if (s->kind == S_IF) {
    printf("If\n");
    indent(level + 1);
    printf("Condition:\n");
    print_expr(s->expr, level + 2);
    indent(level + 1);
    printf("Then:\n");
    print_stmt_list(s->body, level + 2);
    if (s->elseBody != NULL) {
      indent(level + 1);
      printf("Else:\n");
      print_stmt_list(s->elseBody, level + 2);
    }
  } else if (s->kind == S_WRITE) {
    printf("Write\n");
    print_expr(s->expr, level + 1);
  } else if (s->kind == S_READ) {
    printf("Read %s\n", s->name);
  } else {
    printf("Block\n");
    print_stmt_list(s->body, level + 1);
  }
}

void print_stmt_list(Stmt* s, int level) {
  if (s == NULL) {
    indent(level);
    printf("(empty)\n");
    return;
  }
  while (s != NULL) {
    print_stmt(s, level);
    s = s->next;
  }
}

void print_program(Program* p) {
  Decl* d;
  printf("Program %s\n", p->name);
  indent(1);
  printf("Declarations:\n");
  for (d = p->decls; d != NULL; d = d->next) {
    indent(2);
    printf("%s : %s\n", d->name, type_name(d->type));
  }
  indent(1);
  printf("Statements:\n");
  print_stmt_list(p->body, 2);
}

int main(int argc, char** argv) {
  if (argc > 1) {
    yyin = fopen(argv[1], "r");
    if (yyin == NULL) {
      printf("'%s': could not open file\n", argv[1]);
      return 1;
    }
  }
  if (yyparse() == 0) {
    print_program(root);
  }
  return 0;
}
