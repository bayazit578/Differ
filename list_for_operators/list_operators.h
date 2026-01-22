#pragma once

#include "include.h"
#include "types.h"

typedef struct {
            Operators value;
            uint32_t next;
            uint32_t prev;
            } Node_list_oper;

typedef struct {
            int free;
            Node_list_oper* contents;
            uint32_t size;
            uint32_t capacity;
            } List_oper;

void       oper_list_init(List_oper* cnucok);
List_oper* oper_list_create();
void       oper_list_destroy(List_oper* cnucok);
void       oper_list_insert_after(List_oper* cnucok,
                                  size_t ind, Operators value);
Operators  oper_list_erase(List_oper* cnucok, uint32_t ind);
void       oper_list_push_front(List_oper* cnucok, Operators value);
void       oper_list_push_back(List_oper* cnucok, Operators value);
Operators  oper_list_pop_front(List_oper* cnucok);
Operators  oper_list_pop_back(List_oper* cnucok);
void       oper_realloc_n_get_free(List_oper* cnucok);
