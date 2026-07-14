#ifndef LINKEDLIST_H
#define LINKEDLIST_H

typedef struct Node {
  int data;
  struct Node *next;
} Node;

struct Node *create_node(int data);
void append(struct Node **head, int data);
void to_string(struct Node *head);
void free_nodes(struct Node **head);
void add(struct Node **head, int data);
void insert(struct Node **head, int pos, int data);
void free_node_start(struct Node **head);
void free_node_end(struct Node **head);
void free_node_position(struct Node **head, int pos);
void get_length(struct Node *head);
void reverse_list_recursive(struct Node **head);
void reverse_list_loop(struct Node **head);
void sort_list(struct Node **head);
int is_empty(struct Node *head);
int find_by_value(struct Node *head, int val);
int find_by_position(struct Node *head, int pos);
int cycle_detection(struct Node *head);
int middle(struct Node *head);
#endif // !LINKEDLIST_H
