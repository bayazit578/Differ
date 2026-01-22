#include "differ.h"

#include "include.h"
#include "tree_differ/tree_differ.h"
#include "hash_table/hash_table.h"
#include "types.h"

Tree* differ_tree(Tree* exp_tree, List_oper* oper_table) {
    Node* root = differ_node(exp_tree->root, "x", oper_table);
    printf(GREEN "%p\n" RESET, root);

    Tree* der_tree = (Tree*)calloc(1, sizeof(Tree));
    tree_create(der_tree, root);

    return der_tree;
}

Node* copy_tree(Node* node, List_oper* oper_table) {
    if (!node) {
        return NULL;
    }

    Node* new_node = new_node_differ(node->parent,
                                     (Tagged_val){node->type, node->value},
                                     node->left, node->right, oper_table);

    new_node->left = copy_tree(node->left, oper_table);
    new_node->right = copy_tree(node->right, oper_table);

    return new_node;
}

Node* differ_node(Node* node, char* arg, List_oper* oper_table) {
    if (!node) {
        // printf("hui1\n");
        return NULL;
    }

    switch (node->type) {
        case num: {
            printf(YELLO "%0.2lf\n" RESET, node->value.num);
            return new_node_differ(node->parent,
                                   (Tagged_val){num, {.num = 0.0}},
                                   NULL, NULL, oper_table);
        }

        case var: {
            printf(YELLO "%s\n" RESET, node->value.str);

            if (!strcmp(arg, node->value.str)) {
                printf("hui3\n");
                return new_node_differ(node->parent,
                                       (Tagged_val){num, {.num = 1.0}},
                                       NULL, NULL, oper_table);
            }

            else {
                return new_node_differ(node->parent,
                                       (Tagged_val){num, {.num = 0.0}},
                                       NULL, NULL, oper_table);
            }
        }

        case oper:  {
            printf(YELLO "%s\n" RESET, node->value.str);
            return differ_oper(node, arg, oper_table);
        }

        default: {
            // printf("hui2\n");
            return NULL;
        }
    }
}

Node* differ_oper(Node* node, char* arg, List_oper* oper_table) {
    Tagged_val tagged_value = {};

    Oper op = oper_search(node->value.str, oper_table);
    printf("%s\n", node->value.str);
    Node* der = NULL;

    switch (op) {
        case add_func: {
            der = ADD_(dL, dR);
            break;
        }

        case sub_func: {
            der = SUB_(dL, dR);
            break;
        }

        case mul_func: {
            if (node->left->type == num) {
                der = MUL_(cL, dR);
            }

            else if (node->right->type == num) {
                der = MUL_(dL, cR);
            }

            else {
                der = ADD_(MUL_(dL, cR), MUL_(cL, dR));
            }

            break;
        }

        case div_func: {
            der = DIV_(SUB_(MUL_(dL, cR), MUL_(cL, dR)), POW_(cR, NUM_(2)));
            break;
        }

        case pow_func: {
            if (node->right->type == num) {
                der = MUL_(MUL_(NUM_(node->right->value.num),
                            POW_(cL, NUM_(node->right->value.num - 1))),
                            dL);
            }

            else if (node->left->type == num) {
                der = MUL_(MUL_(POW_(cL, cR), LN_(cL)), dR);
            }

            else {
                Node* y = POW_(cL, cR);
                Node* term1 = MUL_(dR, LN_(cL));
                Node* term2 = MUL_(cR, DIV_(dL, cL));
                der = MUL_(y, ADD_(term1, term2));
            }

            break;
        }

        case sin_func: {
            der = MUL_(COS_(cR), dR);
            break;
        }

        case cos_func: {
            der = MUL_(MINUS_(SIN_(cR)), dR);
            break;
        }

        case tg_func: {
            der = DIV_(dR, POW_(COS_(cR), NUM_(2.0)));
            break;
        }

        case ctg_func: {
            der = MINUS_(DIV_(dR, POW_(SIN_(cR), NUM_(2.0))));
            break;
        }
        case sh_func: {
            der = MUL_(CH_(cR), dR);
            break;
        }

        case ch_func: {
            der = MUL_(SH_(cR), dR);
            break;
        }

        case th_func: {
            der = DIV_(dR, POW_(CH_(cR), NUM_(2.0)));
            break;
        }

        case cth_func: {
            der = MINUS_(DIV_(dR, POW_(SH_(cR), NUM_(2.0))));
            break;
        }

        case ln_func: {
            der = DIV_(dR, cR);
            break;
        }

        case exp_func: {
            der = MUL_(EXP_(cR), dR);
            break;
        }

        case asin_func: {
            der = DIV_(dR, POW_(SUB_(NUM_(1.0), POW_(cR, NUM_(2.0))),
                                NUM_(0.5)));
            break;
        }

        case acos_func: {
            der = MINUS_(DIV_(dR, POW_(SUB_(NUM_(1.0), POW_(cR, NUM_(2.0))),
                                       NUM_(0.5))));
            break;
        }

        case atg_func: {
            der = DIV_(dR, ADD_(NUM_(1.0), POW_(cR, NUM_(2.0))));
            break;
        }

        case actg_func: {
            der = MINUS_(DIV_(dR, ADD_(NUM_(1.0), POW_(cR, NUM_(2.0)))));
            break;
        }

        case ash_func: {
            der = DIV_(dR, POW_(ADD_(POW_(cR, NUM_(2.0)), NUM_(1.0)),
                                NUM_(0.5)));
            break;
        }

        case ach_func: {
            der = DIV_(dR, POW_(SUB_(POW_(cR, NUM_(2.0)), NUM_(1.0)),
                                NUM_(0.5)));
            break;
        }

        case ath_func: {
            der = DIV_(dR, SUB_(NUM_(1.0), POW_(cR, NUM_(2.0))));
            break;
        }

        case acth_func: {
            der = DIV_(dR, SUB_(NUM_(1.0), POW_(cR, NUM_(2.0))));
            break;
        }

        default: {
            return NULL;
        }
    }

    optimize_tree(der, oper_table);

    return der;
}
