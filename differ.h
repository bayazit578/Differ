#pragma once

#include "include.h"
#include "tree_differ/tree_differ.h"

#define dL               differ_node(node->left, arg, oper_table)
#define dR               differ_node(node->right, arg, oper_table)
#define cL               copy_tree (node->left, oper_table)
#define cR               copy_tree (node->right, oper_table)
#define DIV_(var1, var2) new_node_differ(node->parent,                   \
                                         (Tagged_val){oper, {.str = "/"}},\
                                         var1, var2, oper_table)
#define MUL_(var1, var2) new_node_differ(node->parent,                   \
                                         (Tagged_val){oper, {.str = "*"}},\
                                         var1, var2, oper_table)
#define SUB_(var1, var2) new_node_differ(node->parent,                   \
                                         (Tagged_val){oper, {.str = "-"}},\
                                         var1, var2, oper_table)
#define ADD_(var1, var2) new_node_differ(node->parent,                   \
                                         (Tagged_val){oper, {.str = "+"}},\
                                         var1, var2, oper_table)
#define POW_(var1, var2) new_node_differ(node->parent,                   \
                                         (Tagged_val){oper, {.str = "^"}},\
                                         var1, var2, oper_table)
#define SIN_(var1)       new_node_differ(node->parent,                     \
                                         (Tagged_val){oper, {.str = "sin"}},\
                                         NULL, var1, oper_table)
#define COS_(var1)       new_node_differ(node->parent,                     \
                                         (Tagged_val){oper, {.str = "cos"}},\
                                         NULL, var1, oper_table)
#define TG_(var1)        new_node_differ(node->parent,                    \
                                         (Tagged_val){oper, {.str = "tg"}},\
                                         NULL, var1, oper_table)
#define CTG_(var1)       new_node_differ(node->parent,                     \
                                         (Tagged_val){oper, {.str = "сtg"}},\
                                         NULL, var1, oper_table)
#define SH_(var1)        new_node_differ(node->parent,                    \
                                         (Tagged_val){oper, {.str = "sh"}},\
                                         NULL, var1, oper_table)
#define CH_(var1)        new_node_differ(node->parent,                    \
                                         (Tagged_val){oper, {.str = "ch"}},\
                                         NULL, var1, oper_table)
#define TH_(var1)        new_node_differ(node->parent,                    \
                                         (Tagged_val){oper, {.str = "th"}},\
                                         NULL, var1, oper_table)
#define CTH_(var1)       new_node_differ(node->parent,                     \
                                         (Tagged_val){oper, {.str = "cth"}},\
                                         NULL, var1, oper_table)
#define LN_(var1)        new_node_differ(node->parent,                    \
                                         (Tagged_val){oper, {.str = "ln"}},\
                                         NULL, var1, oper_table)
#define EXP_(var1)       new_node_differ(node->parent,                     \
                                         (Tagged_val){oper, {.str = "exp"}},\
                                         NULL, var1, oper_table)
#define MINUS_(var1)     new_node_differ(node->parent,                   \
                                         (Tagged_val){oper, {.str = "-"}},\
                                         NULL, var1, oper_table)
#define NUM_(value)      new_node_differ(node->parent,                    \
                                         (Tagged_val){num, {.num = value}},\
                                         NULL, NULL, oper_table)
// #define NUM_VALUE(x) ((union NodeValue){.number = (x)})
// #define VAR_VALUE(x) ((union NodeValue){.variable_code = (x)})
// #define OP_VALUE(x)  ((union NodeValue){.operator_type = (x)})
//
// #define VAR_(code)          CreateVariableNode(tree, code)

Tree* differ_tree(Tree* exp_tree, List_oper* oper_table);
Node* copy_tree(Tree* tree, Node* node, List_oper* oper_table);
Node* differ_node(Node* node, char* arg, List_oper* oper_table);
Node* differ_oper(Node* node, char* arg, List_oper* oper_table);
