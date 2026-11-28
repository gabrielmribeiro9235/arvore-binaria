#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include"binary_tree.h"

static char* remove_spaces(char *string) {
    if (string == NULL) {
        return NULL;
    }

    int len = strlen(string);
    char *new = malloc((len + 1) * sizeof(char));

    if (new == NULL) {
        return NULL;
    }

    int j = 0;
    for (int i = 0; i < len; i++) {
        if (string[i] != ' ') {
            new[j++] = string[i];
        }
    }

    new[j] = '\0';

    return new;
}

static int valid_node(char *string, int *index) {
    if (string[*index] != '(') {
        return 0;
    }
    (*index)++;

    if (string[*index] == ')') {
        (*index)++;
        return 1;
    }

    if (!isalpha(string[*index])) {
        return 0;
    }
    (*index)++;

    if (string[*index] != ',') {
        return 0;
    }
    (*index)++;

    if (!valid_node(string, index)) {
        return 0;
    }

    if (string[*index] != ',') {
        return 0;
    }
    (*index)++;

    if (!valid_node(string, index)) {
        return 0;
    }

    if (string[*index] != ')') {
        return 0;
    }
    (*index)++;

    return 1;
}

static int valid_tree(char *string) {
    if (string == NULL) {
        return 0;
    }

    char *string_without_spaces = remove_spaces(string);

    int index = 0;
    int is_valid = valid_node(string_without_spaces, &index);

    return is_valid && string_without_spaces[index] == '\0';
}

static t_node* build_tree(char *string, int *index) {
    (*index)++;

    if (string[*index] == ')') {
        (*index)++;
        return NULL;
    }

    t_node *node = create_node(string[*index]);
    (*index) += 2;

    node->left = build_tree(string, index);

    (*index)++;

    node->right = build_tree(string, index);

    (*index)++;

    return node;
}

t_binary_tree* create_tree(char *string) {
    if (!valid_tree(string)) {
        return NULL;
    }

    t_binary_tree *tree = malloc(sizeof(t_binary_tree));

    if (tree == NULL) {
        exit(1);
    }

    int index = 0;
    tree->root = build_tree(string, &index);

    return tree;    
}


t_node* create_node(char item) {
    t_node *node = malloc(sizeof(t_node));

    if (node == NULL) {
        return NULL;
    }

    node->item = item;
    node->left = NULL;
    node->right = NULL;

    return node;
}

static void destroy_branch(t_node *node) {
    if (node == NULL) {
        return;
    }

    destroy_branch(node->left);
    destroy_branch(node->right);

    free(node);
}

void destroy_tree(t_binary_tree *tree) {
    if (tree == NULL) {
        return;
    }

    destroy_branch(tree->root);

    free(tree);
}

int is_empty(t_binary_tree *tree) {
    return tree == NULL || tree->root == NULL;
}

int insert_root(t_binary_tree *tree, char item) {
    if (tree == NULL || !is_empty(tree)) {
        return 0;
    }

    t_node *root = create_node(item);

    if (root == NULL) {
        return 0;
    }

    tree->root = root;

    return 1;
}

int insert_left(t_node *parent, char item) {
    if (parent == NULL || parent->left != NULL) {
        return 0;
    }

    t_node *node = create_node(item);

    if (node == NULL) {
        return 0;
    }

    parent->left = node;

    return 1;
}

int insert_right(t_node *parent, char item) {
    if (parent == NULL || parent->right != NULL) {
        return 0;
    }

    t_node *node = create_node(item);

    if (node == NULL) {
        return 0;
    }

    parent->right = node;

    return 1;
}

static int remove_node_recursive(t_node **root, t_node *target) {
    if (*root == NULL) {
        return 0;
    }

    if (*root == target) {
        destroy_branch(*root);
        *root = NULL;
        return 1;
    }

    return remove_node_recursive(&((*root)->left), target) || remove_node_recursive(&((*root)->right), target);
}

int remove_node(t_binary_tree *tree, t_node *node) {
    if (tree == NULL || tree->root == NULL || node == NULL) {
        return 0;
    }

    return remove_node_recursive(&(tree->root), node);
}

int height(t_binary_tree *tree) {
    if (is_empty(tree)) {
        return 0;
    }

    t_binary_tree left, right;
    left.root = tree->root->left;
    right.root = tree->root->right;
    int a = 1 + height(&left);
    int b = 1 + height(&right);

    if (a > b) {
        return a;
    }

    return b;
}

int total_nodes(t_binary_tree *tree) {
    if (is_empty(tree)) {
        return 0;
    }

    t_binary_tree left, right;
    left.root = tree->root->left;
    right.root = tree->root->right;

    return 1 + total_nodes(&left) + total_nodes(&right);
}

t_node* search(t_node *root, char item) {
    if (root == NULL) {
        return NULL;
    }

    if (root->item == item) {
        return root;
    }

    t_node *left_search = search(root->left, item);

    if (left_search != NULL) {
        return left_search;
    }

    return search(root->right, item);
}

void pre_order(t_node *root) {
    if (root == NULL) {
        return;
    }

    printf("%c ", root->item);
    pre_order(root->left);
    pre_order(root->right);
}

void in_order(t_node *root) {
    if (root == NULL) {
        return;
    }

    in_order(root->left);
    printf("%c ", root->item);
    in_order(root->right);
}

void post_order(t_node *root) {
    if (root == NULL) {
        return;
    }

    post_order(root->left);
    post_order(root->right);
    printf("%c ", root->item);
}
