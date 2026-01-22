#pragma once

#include "include.h"
#include "types.h"
#include "list_for_operators/list_operators.h"

List_oper* hash_table(Operators oper_info[]);
uint32_t   hash_func(const char* name);
Oper       oper_search(const char* targ_name, List_oper* oper_table);
void       distruct_oper_table(List_oper* oper_table);

