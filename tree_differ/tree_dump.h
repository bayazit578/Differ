#pragma once

#include "include.h"
#include "tree_differ/tree_differ.h"

void tree_dump_differ(Tree* tree, const char* filename);
void node_dump_differ(Node* node, FILE* dot_file);
