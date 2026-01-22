#pragma once

#include "include.h"

#include "types.h"
#include "const.h"
#include "list_for_operators/list_operators.h"
#include "tree_differ/tree_differ.h"

extern Operators oper_info[];

Tree* get_g(char** ptr, bool* syntax_error, List_oper* oper_table);
Node* get_e(char** ptr, bool* syntax_error, List_oper* oper_table);
Node* get_t(char** ptr, bool* syntax_error, List_oper* oper_table);
Node* get_u(char** ptr, bool* syntax_error, List_oper* oper_table);
Node* get_p(char** ptr, bool* syntax_error, List_oper* oper_table);
Node* get_f(char** ptr, bool* syntax_error, List_oper* oper_table);
Node* get_n(char** ptr, List_oper* oper_table);
Node* get_v(char** ptr, List_oper* oper_table);
