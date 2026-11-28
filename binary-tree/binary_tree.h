#ifndef BINARY_TREE_H
#define BINARY_TREE_H

typedef struct _node {
    char item;
    struct _node *left;
    struct _node *right;
} t_node;

typedef struct {
    t_node *root;
} t_binary_tree;

t_binary_tree* create_tree(char*);
void destroy_tree(t_binary_tree*);
int height(t_binary_tree*, char);
void pre_order(t_node*);
void in_order(t_node*);
void post_order(t_node*);
void print(t_binary_tree*);

#endif