#include "hash_table.h"

#include "include.h"
#include "list_operators.h"
#include "const.h"

List_oper* hash_table(Operators oper_info[]) {
    List_oper* table = (List_oper*)calloc(OPER_TABLE_SIZE, sizeof(List_oper));

    for(uint32_t i = 0; i < OPER_COUNT; i++) {
        uint32_t ind = hash_func(oper_info[i].name);

        if(!table[ind].contents) {
            oper_list_init(&(table[ind]));
            oper_list_push_back(&(table[ind]), oper_info[i]);
        }

        else {
            oper_list_push_back(&(table[ind]), oper_info[i]);
        }
    }

    return table;
}

uint32_t hash_func(const char* name) {
    uint32_t hash = 0;
    const char* ptr = name;
    while (*ptr) {
        hash = (hash << 5) - hash + (uint32_t)*ptr++;
    }
    uint32_t index = hash & (OPER_TABLE_SIZE - 1);

    return index;
}

Oper oper_search(const char* targ_name, List_oper* oper_table){
    uint32_t hash_ind = hash_func(targ_name);

    if (!oper_table[hash_ind].contents) {
        return not_found;
    }

    uint32_t ind_list = 1;
    while (ind_list < oper_table[hash_ind].size) {
        if(!strcmp(oper_table[hash_ind].contents[ind_list].value.name, targ_name)) {
            Oper target_type = oper_table[hash_ind].contents[ind_list].value.type;
            return target_type;
        }

        ind_list++;
    }

    return not_found;
}

void distruct_oper_table(List_oper* oper_table) {
    for (uint32_t i = 0; i < OPER_TABLE_SIZE; i++) {
        if (oper_table[i].contents) {
            free(oper_table[i].contents);
        }
    }

    free(oper_table);
}
