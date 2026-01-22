#include "include.h"

#include "types.h"
#include "const.h"

#include "hash_table/hash_table.h"
#include "list_for_operators/list_operators.h"
#include "tree_differ/tree_differ.h"
#include "tree_differ/tree_dump.h"

#include "chitalka.h"
#include "differ.h"
#include "read_file.h"
#include "error_handling/verify.h"

int main(int argc, char* argv[]) {
    if(argc < 2) {
        fprintf(stderr, RED "No input file. Enter it.\n" RESET);
        return 1;
    }

    if(argc > 2) {
        fprintf(stderr, RED "Invalid filename. Enter it correctly.\n" RESET);
        return 1;
    }

    FILE* in_file = fopen(argv[1], "r");
    if(!in_file) {
        fprintf(stderr, RED "No such file or directory.\n" RESET);
        return 1;
    }

    List_oper* oper_table = hash_table(oper_info);
    printf("Oper table contents:\n");

    for (uint32_t i = 0; i < OPER_TABLE_SIZE; i++) {
        printf("[%u]:(%u) ", i, oper_table[i].size);

        if (oper_table[i].contents) {
            for (size_t n = 1; n < oper_table[i].size; n++) {
                printf("%s-", oper_table[i].contents[n].value.name);
            }
        }

        else {
            printf("(nil)");
        }
        printf("\n");
    }
    printf("\n");

    // printf(RED "%d\n" RESET, oper_search("sin", oper_table));

    bool syntax_error = false;
    uint32_t size_buff = 0;
    char* buff = read_file(in_file, &size_buff);
    if (!buff) {
        free(buff);
        distruct_oper_table(oper_table);
        return 1;
    }

    char* ptr = buff;

    Tree* exp_tree = get_g(&ptr, &syntax_error, oper_table);
    if(syntax_error) {
        print_error((uint32_t)(ptr - buff));
        distruct_oper_table(oper_table);
        burn_the_tree(exp_tree->root);
        free(exp_tree);
        free(buff);
        return 1;
    }

    tree_dump_differ(exp_tree, "dump_tree.dot");

    Tree* der_tree = differ_tree(exp_tree, oper_table);
    tree_dump_differ(der_tree, "dump_differ.dot");

    distruct_oper_table(oper_table);
    burn_the_tree(exp_tree->root);
    burn_the_tree(der_tree->root);
    free(exp_tree);
    free(der_tree);
    free(buff);

    return 0;
}
