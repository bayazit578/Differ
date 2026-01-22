#include "chitalka.h"

#include "include.h"

#include "error_handling/verify.h"
#include "types.h"
#include "tree_differ/tree_differ.h"
#include "hash_table/hash_table.h"

Operators oper_info[] = {
    {add_func , "+"     , 1, 2},
    {sub_func , "-"     , 1, 2},
    {mul_func , "*"     , 1, 2},
    {div_func , "/"     , 1, 2},
    {pow_func , "^"     , 1, 2},
    {cos_func , "cos"   , 3, 1},
    {sin_func , "sin"   , 3, 1},
    {tg_func  , "tg"    , 2, 1},
    {ctg_func , "ctg"   , 3, 1},
    {sh_func  , "sh"    , 2, 1},
    {ch_func  , "ch"    , 2, 1},
    {th_func  , "th"    , 2, 1},
    {cth_func , "cth"   , 3, 1},
    {asin_func, "arcsin", 6, 1},
    {acos_func, "arccos", 6, 1},
    {atg_func , "arctg" , 5, 1},
    {actg_func, "arcctg", 5, 1},
    {ash_func , "arcsin", 6, 1},
    {ach_func , "arccos", 6, 1},
    {ath_func , "arctg" , 5, 1},
    {acth_func, "arcctg", 5, 1},
    {ln_func  , "ln"    , 2, 1},
    {exp_func , "exp"   , 3, 1},
    {der_func , "'"     , 1, 1},
    };

Tree* get_g(char** ptr, bool* syntax_error, List_oper* oper_table) {
    Node* val = get_e(ptr, syntax_error, oper_table);
    if (**ptr != '$')
        *syntax_error = true;
    (*ptr)++;

    optimize_tree(val, oper_table);

    Tree* exp_tree = (Tree*)calloc(1, sizeof(Tree));
    tree_create(exp_tree, val);
    return exp_tree;
}

Node* get_e(char** ptr, bool* syntax_error, List_oper* oper_table) {
    Node* val = get_t(ptr, syntax_error, oper_table);

    while (**ptr == '+' || **ptr == '-' || **ptr == '^') {
        int op = **ptr;
        (*ptr)++;
        Node* val2 = get_t(ptr, syntax_error, oper_table);

        if (op == '+') {
            val = new_node_differ(NULL, (Tagged_val){oper, {.str = "+"}},
                                  val, val2, oper_table);
        }

        else {
            val = new_node_differ(NULL, (Tagged_val){oper, {.str = "-"}},
                                  val, val2, oper_table);
        }

        val->left->parent = val;
        val->right->parent = val;
    }

    return val;
}

Node* get_t(char** ptr, bool* syntax_error, List_oper* oper_table) {
    Node* val = get_u(ptr, syntax_error, oper_table);

    while (**ptr == '*' || **ptr == '/') {
        int op = **ptr;
        (*ptr)++;
        Node* val2 = get_u(ptr, syntax_error, oper_table);

        if (op == '*') {
            val = new_node_differ(NULL, (Tagged_val){oper, {.str = "*"}},
                                  val, val2, oper_table);
        }

        else if (op == '^') {
            val = new_node_differ(NULL, (Tagged_val){oper, {.str = "^"}},
                                  val, val2, oper_table);
        }

        else {
            val = new_node_differ(NULL, (Tagged_val){oper, {.str = "/"}},
                                  val, val2, oper_table);
        }

        val->left->parent = val;
        val->right->parent = val;
    }

    return val;
}

Node* get_u(char** ptr, bool* syntax_error, List_oper* oper_table) {
    bool negative = false;

    if (**ptr == '-') {
        (*ptr)++;
        negative = true;
    }

    Node* val = get_p(ptr, syntax_error, oper_table);

    if (negative) {
        val = new_node_differ(NULL, (Tagged_val){oper, {.str = "-"}},
                              NULL, val, oper_table);
    }

    return val;
}

Node* get_p(char** ptr, bool* syntax_error, List_oper* oper_table) {
    if (**ptr == '(') {
        (*ptr)++;

        Node* val = get_e(ptr, syntax_error, oper_table);
        if (val->left) {
            val->left->parent = val;
        }

        if (val->right) {
            val->right->parent = val;
        }

        if (**ptr != ')') {
            *syntax_error = true;
            return NULL;
        }
        (*ptr)++;

        return val;
    }

    else if ('0' <= **ptr && **ptr <= '9') {
        return get_n(ptr, oper_table);
    }

    else {
        return get_f(ptr, syntax_error, oper_table);
    }
}

Node* get_n(char** ptr, List_oper* oper_table) {
    int val = 0;

    while ('0' <= **ptr && **ptr <= '9') {
        val = val * 10 + (**ptr - '0');
        (*ptr)++;
    }

    Tagged_val tagged_value = {num, {}};
    tagged_value.value.num = (double)val;

    return new_node_differ(NULL, tagged_value, NULL, NULL, oper_table);
}

Node* get_v(char** ptr, List_oper* oper_table) {
    char val[32] = {};
    int ind = 0;
    if ('a' <= **ptr && **ptr <= 'z') {
        val[ind] = **ptr;
        (*ptr)++;
        ind++;
    }
    val[ind + 1] = '\0';

    while (('a' <= **ptr && **ptr <= 'z') ||
           ('0' <= **ptr && **ptr <= '9') ||
           (**ptr == '_')) {

        val[ind] = **ptr;
        (*ptr)++;
        ind++;
    }

    Tagged_val tagged_value = {var, {}};
    tagged_value.value.str = (char*)val;

    return new_node_differ(NULL, tagged_value, NULL, NULL, oper_table);
}

Node* get_f(char** ptr, bool* syntax_error, List_oper* oper_table) {
    char* var_ptr = *ptr;

    Oper found = not_found;
    uint32_t found_index = OPER_COUNT;

    for (uint32_t i = 0; i < OPER_COUNT; i++) {
        if (!memcmp(oper_info[i].name, var_ptr,
                    oper_info[i].name_len) && oper_info[i].arg_c == 1) {
            found = oper_info[i].type;
            found_index = i;
            // printf(GREEN "%d %u\n" RESET, oper_info[i].name, i);
            break;
        }
    }

    if (found_index == OPER_COUNT || found == not_found) {
        return get_v(ptr, oper_table);
    }

    var_ptr += oper_info[found_index].name_len;
    if (*var_ptr != '(') {
        return get_v(ptr, oper_table);
    }

    *ptr = var_ptr + 1;
    Node* arg = get_e(ptr, syntax_error, oper_table);
    (*ptr)++;

    return new_node_differ(NULL, (Tagged_val){oper, {.str =
                           (char*)oper_info[found_index].name}},
                           NULL, arg, oper_table);
}
