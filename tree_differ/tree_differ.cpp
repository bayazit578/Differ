#include "tree_differ.h"

#include "include.h"
#include "const.h"
#include "hash_table/hash_table.h"

void tree_create(Tree* tree, Node* root) {
    tree->root = root;
    tree->size = 1;
}

void burn_the_tree(Node* node) {
    if(node) {
        if(node->left)
            burn_the_tree(node->left);

        if(node->right)
            burn_the_tree(node->right);

        if(node->type == var || node->type == oper) {
            free(node->value.str);
        }

        free(node);
    }
}

Node* new_node_differ(Node* parent, Tagged_val tagged_value,
                      Node* left, Node* right, List_oper* oper_table) {
    Node* new_node = (Node*)calloc(1, sizeof(Node));

    assert(new_node && "Error of new_node allocation.");

    switch(tagged_value.type) {
        case oper:  {
                    new_node->value.str = strdup(tagged_value.value.str);
                    break;
        }

        case num:   {
                    new_node->value.num = tagged_value.value.num;
                    break;
        }

        case var:   {
                    new_node->value.str = strdup(tagged_value.value.str);
                    break;
        }

        default:    {
                    fprintf(stderr,
                            RED "Syntax error because of unknown function.\n" RESET);
                    return NULL;
        }
    }

    new_node->parent = parent;
    new_node->left = left;
    new_node->right = right;
    new_node->type = tagged_value.type;

    new_node->rank = 0;

    return new_node;
}

void optimize_tree(Node* node, List_oper* oper_table) {
    if (node == NULL) return;

    if (node->left) optimize_tree(node->left, oper_table);
    if (node->right) optimize_tree(node->right, oper_table);

    if (node->type == oper) {
        Oper oper_type = oper_search((const char*)node->value.str, oper_table);

        if (node->left && node->left->type == num &&
            node->right && node->right->type == num) {
            double result = 0.0;
            int can_calculate = 1;

            switch(oper_type) {
                case add_func:  {
                                result = node->left->value.num +
                                         node->right->value.num;
                                break;
                }

                case sub_func:  {
                                result = node->left->value.num -
                                         node->right->value.num;
                                break;
                }

                case mul_func:  {
                                result = node->left->value.num *
                                         node->right->value.num;
                                break;
                }

                case div_func:  {
                                if (fabs(node->right->value.num) > ACCURACY) {
                                    result = node->left->value.num /
                                             node->right->value.num;
                                } else {
                                    can_calculate = 0;
                                }
                                break;
                }

                case pow_func:  {
                                result = pow(node->left->value.num,
                                             node->right->value.num);
                                break;
                }

                default:        {
                                can_calculate = 0;
                                break;
                }
            }

            if (can_calculate) {
                free(node->value.str);
                burn_the_tree(node->left);
                burn_the_tree(node->right);

                node->type = num;
                node->value.num = result;
                node->left = NULL;
                node->right = NULL;
            }
        }

        else if (!node->left && node->right && node->right->type == num) {
            double result = 0.0;
            int can_calculate = 1;

            switch(oper_type) {
                case sin_func:  {
                                result = sin(node->right->value.num);
                                break;
                }

                case cos_func:  {
                                result = cos(node->right->value.num);
                                break;
                }

                case tg_func:   {
                                result = tan(node->right->value.num);
                                break;
                }

                case ctg_func:  {
                                if (fabs(tan(node->right->value.num)) >
                                    1e-12) {
                                    result = 1.0 / tan(node->right->value.num);
                                } else {
                                    can_calculate = 0;
                                }
                                break;
                }

                case ln_func:   {
                                if (node->right->value.num > 0) {
                                    result = log(node->right->value.num);
                                }

                                else {
                                    can_calculate = 0;
                                }
                                break;
                }

                case exp_func:  {
                                result = exp(node->right->value.num);
                                break;
                }

                case sh_func:   {
                                result = sinh(node->right->value.num);
                }

                case ch_func:   {
                                result = cosh(node->right->value.num);
                }

                case th_func:   {
                                result = tanh(node->right->value.num);
                }

                case cth_func:  {
                                if (fabs(tanh(node->right->value.num)) >
                                    ACCURACY) {
                                    result = 1.0 / tanh(node->right->value.num);
                                }

                                else {
                                    can_calculate = 0;
                                }
                }

                case asin_func: {
                                result = asin(node->right->value.num);
                }

                case acos_func: {
                                result = acos(node->right->value.num);
                }

                case atg_func:  {
                                result = atan(node->right->value.num);
                }

                case actg_func: {
                                if (fabs(node->right->value.num) >
                                    ACCURACY) {
                                    result = atan(1.0 / node->right->value.num);
                                }

                                else {
                                    can_calculate = 0;
                                }
                }

                case ash_func:  {
                                result = asinh(node->right->value.num);

                }

                case ach_func:  {
                                result = acosh(node->right->value.num);
                }

                case ath_func:  {
                                result = atanh(node->right->value.num);
                }

                case acth_func: {
                                if (fabs(node->right->value.num) >
                                    ACCURACY) {
                                    result = atanh(1.0 / node->right->value.num);
                                }

                                else {
                                    can_calculate = 0;
                                }                }

                default:        {
                                can_calculate = 0;
                                break;
                }
            }

            if (can_calculate) {
                free(node->value.str);
                burn_the_tree(node->right);

                node->type = num;
                node->value.num = result;
                node->right = NULL;
            }
        }

        else if (node->left && node->right) {
            int should_simplify = 0;
            Node* simplified_node = NULL;

            switch(oper_type) {
                case add_func:
                    if (node->right->type == num &&
                        fabs(node->right->value.num) < ACCURACY) {
                        should_simplify = 1;
                        simplified_node = node->left;
                        burn_the_tree(node->right);
                    }

                    else if (node->left->type == num &&
                             fabs(node->left->value.num) < ACCURACY) {
                        should_simplify = 1;
                        simplified_node = node->right;
                        burn_the_tree(node->left);
                    }
                    break;

                case sub_func:
                    if (node->right->type == num &&
                        fabs(node->right->value.num) < ACCURACY) {
                        should_simplify = 1;
                        simplified_node = node->left;
                        burn_the_tree(node->right);
                    }
                    break;

                case mul_func:
                    if (node->right->type == num &&
                        fabs(node->right->value.num - 1.0) < ACCURACY) {
                        should_simplify = 1;
                        simplified_node = node->left;
                        burn_the_tree(node->right);
                    }

                    else if (node->left->type == num &&
                             fabs(node->left->value.num - 1.0) < ACCURACY) {
                        should_simplify = 1;
                        simplified_node = node->right;
                        burn_the_tree(node->left);
                    }

                    else if ((node->left->type == num &&
                              fabs(node->left->value.num) < ACCURACY) ||
                             (node->right->type == num &&
                              fabs(node->right->value.num) < ACCURACY)) {
                        should_simplify = 1;
                        Tagged_val tagged_value = {.type = num, {.num = 0.0}};
                        simplified_node =
                            new_node_differ(node->parent, tagged_value,
                                            NULL, NULL, oper_table);
                        burn_the_tree(node->left);
                        burn_the_tree(node->right);
                    }
                    break;

                case div_func:
                    if (node->right->type == num &&
                        fabs(node->right->value.num - 1.0) < ACCURACY) {
                        should_simplify = 1;
                        simplified_node = node->left;
                        burn_the_tree(node->right);
                    }

                    else if (node->left->type == num &&
                             fabs(node->left->value.num) < ACCURACY) {
                        should_simplify = 1;
                        Tagged_val tagged_value = {.type = num, {.num = 0.0}};
                        simplified_node =
                            new_node_differ(node->parent, tagged_value,
                                            NULL, NULL, oper_table);
                        burn_the_tree(node->left);
                        burn_the_tree(node->right);
                    }
                    break;

                case pow_func:
                    if (node->right->type == num &&
                        fabs(node->right->value.num - 1.0) < ACCURACY) {
                        should_simplify = 1;
                        simplified_node = node->left;
                        burn_the_tree(node->right);
                    }

                    else if (node->right->type == num &&
                             fabs(node->right->value.num) < ACCURACY) {
                        should_simplify = 1;
                        Tagged_val tagged_value = {.type = num, {.num = 1.0}};
                        simplified_node =
                            new_node_differ(node->parent, tagged_value,
                                            NULL, NULL, oper_table);
                        burn_the_tree(node->left);
                        burn_the_tree(node->right);
                    }
                    break;
            }

            if (should_simplify && simplified_node) {
                free(node->value.str);

                node->type = simplified_node->type;
                node->value = simplified_node->value;
                node->left = simplified_node->left;
                node->right = simplified_node->right;

                if (simplified_node != node->left &&
                    simplified_node != node->right) {
                    free(simplified_node);
                }

                if (node->left) node->left->parent = node;
                if (node->right) node->right->parent = node;
            }
        }
    }

    if (node->left) optimize_tree(node->left, oper_table);
    if (node->right) optimize_tree(node->right, oper_table);
}
