#include "list_operators.h"

#include "include.h"

const Operators POISON = {};

void oper_list_init(List_oper* cnucok) {
    cnucok->contents = (Node_list_oper*)calloc(1, sizeof(Node_list_oper));
    cnucok->free = -1;
    cnucok->size = 1;
    cnucok->capacity = 1;

    Node_list_oper* node = cnucok->contents;
    node[0].value = {};
    node[0].next = 0;
    node[0].prev = 0;
}

List_oper* oper_list_create() {
    List_oper* cnucok = (List_oper*)calloc(1, sizeof(List_oper));
    if (cnucok == NULL) {
        fprintf(stderr, RED "List allocation error." RESET);
        return NULL;
    }

    cnucok->contents = (Node_list_oper*)calloc(1, sizeof(Node_list_oper));
    cnucok->free = -1;
    cnucok->size = 1;
    cnucok->capacity = 1;

    Node_list_oper* node = cnucok->contents;
    node[0].value = {};
    node[0].next = 0;
    node[0].prev = 0;

    return cnucok;
}

void oper_list_destroy(List_oper* cnucok) {//free
    free(cnucok->contents);
    cnucok->capacity = 0;
    cnucok->size = 0;
    cnucok->free = 0;
    free(cnucok);
}

void oper_list_insert_after(List_oper* cnucok, size_t ind, Operators value) {
    uint32_t new_next_ind = cnucok->size;
    cnucok->size++;
    cnucok->free++;

    if (cnucok->size >= cnucok->capacity) {
        oper_realloc_n_get_free(cnucok);
    }

    uint32_t old_next_ind = cnucok->contents[ind].next;

    cnucok->contents[new_next_ind].value = value;
    cnucok->contents[new_next_ind].next = cnucok->contents[ind].next;
    cnucok->contents[new_next_ind].prev = cnucok->contents[old_next_ind].prev;

    cnucok->contents[ind].next = new_next_ind;
    cnucok->contents[old_next_ind].prev = new_next_ind;
    // printf("node%d: value: %d, next: %d, prev: %d\n",
    //                 new_next_ind, cnucok->contents[new_next_ind].value,
    //                 cnucok->contents[new_next_ind].next,
    //                 cnucok->contents[new_next_ind].prev);
}

Operators oper_list_erase(List_oper* cnucok, uint32_t ind) {
    Operators value = cnucok->contents[ind].value;

    cnucok->contents[ind].value = POISON;
    uint32_t ind_prev = cnucok->contents[ind].prev;
    uint32_t ind_next = cnucok->contents[ind].next;

    cnucok->contents[ind_prev].next = ind_next;
    cnucok->contents[ind_next].prev = ind_prev;

    int first_empty_ind = cnucok->free;
    uint32_t last_empty_ind = cnucok->contents[first_empty_ind].prev;
    cnucok->contents[ind].next = (uint32_t)cnucok->free;
    cnucok->contents[ind].prev = last_empty_ind;

    cnucok->contents[first_empty_ind].prev = ind;
    cnucok->contents[last_empty_ind].next = ind;

    cnucok->free = (int)ind;

    return value;
}

void oper_list_push_front(List_oper* cnucok, Operators value) {
    oper_list_insert_after(cnucok, 0, value);
}

void oper_list_push_back(List_oper* cnucok, Operators value) {
    oper_list_insert_after(cnucok, cnucok->contents[0].prev, value);
}

Operators oper_list_pop_front(List_oper* cnucok) {
    Operators value = oper_list_erase(cnucok, cnucok->contents[0].next);
    return value;
}

Operators oper_list_pop_back(List_oper* cnucok) {
    Operators value = oper_list_erase(cnucok, cnucok->contents[0].prev);
    return value;
}

void oper_realloc_n_get_free(List_oper* cnucok) {
    cnucok->capacity *= 2;
    cnucok->contents = (Node_list_oper*)realloc(cnucok->contents,
                                      cnucok->capacity* sizeof(Node_list_oper));

    for (uint32_t i = cnucok->size; i < cnucok->capacity; i++) {
        cnucok->contents[i].value = POISON;
        cnucok->contents[i].next = i + 1;
        cnucok->contents[i].prev = i - 1;

        if (i + 1 >= cnucok->capacity)
            cnucok->contents[i].next = cnucok->size;

        if (i - 1 < cnucok->size)
            cnucok->contents[i].prev = cnucok->capacity - 1;
    }

    cnucok->free = (int)cnucok->size;
}
