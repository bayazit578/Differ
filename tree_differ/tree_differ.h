#pragma once

#include "include.h"

#include "types.h"
#include "list_for_operators/list_operators.h"

typedef struct Node Node;

struct Node {
        Typesymb type;
        Val      value;
        Node*    parent;
        Node*    left;
        Node*    right;
        uint32_t rank;
        };

typedef struct Tree {
        Node*  root;
        size_t size;
        } Tree;

void  tree_create(Tree* tree, Node* root);
Node* insert_elem(Node* node, Val value, size_t rank);
void  burn_the_tree(Node* node);
// void  tree_printf(Node* node, FILE* out_file);
Node* new_node_differ(Node* parent, Tagged_val tagged_value, Node* left,
                      Node* right, List_oper* oper_table);
void  optimize_tree(Node* node, List_oper* oper_table);
