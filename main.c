#include<stdio.h>
#include<string.h>
#include"binary-tree/binary_tree.h"

int main() {
    printf("------------------------------------------\n");
    printf("Commands:\n");
    printf("create <tree>  - Create a binary tree\n");
    printf("pre            - Pre-order traversal\n");
    printf("in             - In-order traversal\n");
    printf("post           - Post-order traversal\n");
    printf("height <node>  - Get node height\n");
    printf("print          - Print the tree\n");
    printf("exit           - Exit the program\n");
    printf("------------------------------------------\n");
    t_binary_tree *tree = NULL;

    char line[100];
    while (1) {
        fgets(line, sizeof(line), stdin);
        line[strcspn(line, "\n")] = '\0';

        int length = strlen(line);
        while (line[0] == ' ') {
            for (int i = 0; i < length; i++) {
                line[i] = line[i + 1];
            }
        }

        if (strcmp(line, "") == 0) {
            continue;
        }

        char *command = strtok(line, " ");
        char *parameter = strtok(NULL, "");

        if (strcmp("exit", command) == 0) {
            break;
        }

        if (parameter != NULL) {
            while (parameter[0] == ' ') {
                parameter++;
            }
        }

        if (strcmp("create", command) == 0) {
            destroy_tree(tree);

            tree = create_tree(parameter);

            if (tree == NULL) {
                printf("Invalid\n");
            }
        } else if (tree != NULL && strcmp("pre", command) == 0) {
            pre_order(tree->root);
            printf("\n");
        } else if (tree != NULL && strcmp("in", command) == 0) {
            in_order(tree->root);
            printf("\n");
        } else if (tree != NULL && strcmp("post", command) == 0) {
            post_order(tree->root);
            printf("\n");
        } else if (strcmp("height", command) == 0) {
            int h = height(tree, parameter[0]);

            if (h == 0) {
                printf("There's no %c in the tree\n", parameter[0]);
            } else {
                printf("%d\n", height(tree, parameter[0]));
            }
        } else if (strcmp("print", command) == 0) {
            print(tree);
        } else {
            printf("Invalid command!\n");
        }
    }

    destroy_tree(tree);

    return 0;
}
