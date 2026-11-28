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
t_node* create_node(char);
void destroy_tree(t_binary_tree*);
int is_empty(t_binary_tree*);
int insert_root(t_binary_tree*, char);
int insert_left(t_node*, char);
int insert_right(t_node*, char);
int remove_node(t_binary_tree*, t_node*);
int height(t_binary_tree*);
int total_nodes(t_binary_tree*);
t_node* search(t_node*, char);
void pre_order(t_node*);
void in_order(t_node*);
void post_order(t_node*);

#endif