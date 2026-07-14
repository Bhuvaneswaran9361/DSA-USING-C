#ifndef DOUBLYLINKEDLIST_H
#define DOUBLYLINKEDLIST_H

typedef struct Node {
  int data;
  struct Node *next;
  struct Node *prev;
} Node;

struct Node *create_node(int data);
void add(struct Node **head, int data);
void append(struct Node **head, int data);
void insert(struct Node **head, int pos, int data);
void to_string(struct Node *head);
void print_reverse(struct Node *head);
void free_nodes(struct Node **head);
void free_node_start(struct Node **head);
void free_node_end(struct Node **head);
void free_node_position(struct Node **head, int pos);
void get_length(struct Node *head);
void reverse_loop(struct Node **head);
void reverse_recursive(struct Node **head);
void sort_list(struct Node **head);
int search(struct Node *head, int data);
void update(struct Node *head, int pos, int data);
int has_cycle(struct Node *head);
void remove_duplicates(struct Node **head);
int is_empty(struct Node *head);

#endif
