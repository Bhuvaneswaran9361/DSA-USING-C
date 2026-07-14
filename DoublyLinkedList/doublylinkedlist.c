#include "doublylinkedlist.h"
#include <stdio.h>
#include <stdlib.h>
static struct Node *middele_node(struct Node *head);

int is_empty(struct Node *head) { return head == NULL; }

static int len(struct Node *head) {
  if (is_empty(head))
    return 0;
  int length = 0;
  while (head != NULL) {
    head = head->next;
    length++;
  }
  return length;
}

struct Node *create_node(int data) {
  struct Node *new_node = (Node *)malloc(sizeof(Node));
  if (new_node == NULL) {
    fprintf(stderr, "Memory Not Allocated!\n");
    exit(1);
  }
  new_node->data = data;
  new_node->next = NULL;
  new_node->prev = NULL;
  return new_node;
}

void add(struct Node **head, int data) {
  if (is_empty(*head)) {
    (*head) = create_node(data);
    return;
  }
  struct Node *new_node = create_node(data);
  new_node->next = (*head);
  (*head)->prev = new_node;
  (*head) = new_node;
}

void append(struct Node **head, int data) {
  if (is_empty((*head))) {
    (*head) = create_node(data);
    return;
  }
  struct Node *temp = (*head);
  while (temp->next != NULL) {
    temp = temp->next;
  }
  temp->next = create_node(data);
  temp->next->prev = temp;
}

void to_string(struct Node *head) {
  if (is_empty(head)) {
    printf("List is Empty!\n");
    return;
  }
  struct Node *t = head;
  printf("[ ");
  while (t != NULL) {
    printf("%d,", t->data);
    t = t->next;
  }
  printf(" ]\n");
}

void free_nodes(struct Node **head) {
  if (is_empty(*head))
    return;

  struct Node *t = *head;

  while (t != NULL) {
    struct Node *ft = t;
    t = t->next;
    free(ft);
  }
  (*head) = NULL;
}

void free_node_start(struct Node **head) {
  if (is_empty(*head))
    return;

  struct Node *t = (*head);
  (*head) = (*head)->next;
  free(t);
}

void free_node_end(struct Node **head) {
  if (is_empty(*head))
    return;
  if ((*head)->next == NULL) {
    free(*head);
    *head = NULL;
    return;
  }
  struct Node *t = (*head);
  while (t->next != NULL) {
    t = t->next;
  }
  t->prev->next = NULL;
  free(t);
}

void get_length(struct Node *head) {
  if (is_empty(head)) {
    printf("List is Empty!.\n");
    return;
  }
  printf("Size : %d\n", len(head));
}

void reverse_loop(struct Node **head) {
  if (is_empty(*head) || (*head)->next == NULL) {
    return;
  }
  struct Node *curr = (*head);
  struct Node *temp = NULL;

  while (curr != NULL) {
    temp = curr->prev;
    curr->prev = curr->next;
    curr->next = temp;
    curr = curr->prev;
  }

  if (temp != NULL)
    (*head) = temp->prev;
}

void insert(struct Node **head, int pos, int data) {
  if (pos < 0 || pos > len(*head)) {
    fprintf(stderr, "Invalid Position!\n");
    return;
  }
  // Insert at start
  if (pos == 0) {
    add(head, data);
    return;
  }
  // Insert at end
  if (pos == len(*head)) {
    append(head, data);
    return;
  }
  // Insert at middle
  struct Node *new_node = create_node(data);
  struct Node *temp = (*head);
  for (int i = 0; i < pos - 1; i++)
    temp = temp->next;
  new_node->next = temp->next;
  new_node->prev = temp;
  if (temp->next != NULL)
    temp->next->prev = new_node;
  temp->next = new_node;
}

void free_node_position(struct Node **head, int pos) {
  if (is_empty(*head))
    return;
  if (pos < 0 || pos >= len(*head)) {
    fprintf(stderr, "Invalid Position!\n");
    return;
  }
  // Delete at start
  if (pos == 0) {
    free_node_start(head);
    return;
  }
  // Delete at end
  if (pos == len(*head) - 1) {
    free_node_end(head);
    return;
  }
  // Delete at middle
  struct Node *temp = (*head);
  for (int i = 0; i < pos; i++)
    temp = temp->next;
  temp->prev->next = temp->next;
  temp->next->prev = temp->prev;
  free(temp);
}

void reverse_recursive(struct Node **head) {
  if (is_empty(*head) || (*head)->next == NULL)
    return;

  struct Node *first = (*head);
  struct Node *rest = first->next;

  reverse_recursive(&rest);

  first->next->next = first;
  first->next->prev = NULL;
  first->next = NULL;
  first->prev = rest;

  (*head) = rest;
}

static struct Node *merge(struct Node *a, struct Node *b) {
  if (a == NULL)
    return b;
  if (b == NULL)
    return a;

  struct Node *dummy = create_node(0);
  struct Node *temp = dummy;

  while (a != NULL && b != NULL) {
    if (a->data <= b->data) {
      temp->next = a;
      a->prev = temp;
      a = a->next;
    } else {
      temp->next = b;
      b->prev = temp;
      b = b->next;
    }
    temp = temp->next;
  }

  if (a != NULL) {
    temp->next = a;
    a->prev = temp;
  }
  if (b != NULL) {
    temp->next = b;
    b->prev = temp;
  }

  struct Node *result = dummy->next;
  if (result != NULL)
    result->prev = NULL; // head has no prev
  free(dummy);
  return result;
}

static struct Node *middle_node(struct Node *head) {
  if (head == NULL || head->next == NULL)
    return head;
  struct Node *fast = head;
  struct Node *slow = head;
  while (fast->next != NULL && fast->next->next != NULL) {
    fast = fast->next->next;
    slow = slow->next;
  }
  return slow;
}

void sort_list(struct Node **head) {
  if (is_empty(*head) || (*head)->next == NULL)
    return;

  struct Node *mid = middle_node(*head);
  struct Node *right = mid->next;

  // Disconnect left and right halves
  mid->next = NULL;
  if (right != NULL)
    right->prev = NULL;

  struct Node *left = *head;

  sort_list(&left);
  sort_list(&right);

  *head = merge(left, right);
}

int search(struct Node *head, int data) {
  if (is_empty(head)) {
    fprintf(stderr, "List is Empty!\n");
    return -1;
  }
  int pos = 0;
  while (head != NULL) {
    if (head->data == data)
      return pos;
    head = head->next;
    pos++;
  }
  return -1; // not found
}

void update(struct Node *head, int pos, int data) {
  if (is_empty(head)) {
    fprintf(stderr, "List is Empty!\n");
    return;
  }
  if (pos < 0 || pos >= len(head)) {
    fprintf(stderr, "Invalid Position!\n");
    return;
  }
  for (int i = 0; i < pos; i++)
    head = head->next;
  head->data = data;
}

void print_reverse(struct Node *head) {
  if (is_empty(head)) {
    printf("List is Empty!\n");
    return;
  }
  // Go to last node
  while (head->next != NULL)
    head = head->next;
  // Print backwards using prev pointer
  printf("[ ");
  while (head != NULL) {
    printf("%d ", head->data);
    head = head->prev;
  }
  printf("]\n");
}

int has_cycle(struct Node *head) {
  if (is_empty(head))
    return 0;
  struct Node *fast = head;
  struct Node *slow = head;
  while (fast != NULL && fast->next != NULL) {
    fast = fast->next->next;
    slow = slow->next;
    if (fast == slow)
      return 1; // cycle detected
  }
  return 0;
}

void remove_duplicates(struct Node **head) {
  if (is_empty(*head))
    return;
  struct Node *curr = (*head);
  while (curr != NULL) {
    struct Node *runner = curr->next;
    while (runner != NULL) {
      if (runner->data == curr->data) {
        struct Node *dup = runner;
        runner = runner->next;
        if (dup->prev != NULL)
          dup->prev->next = dup->next;
        if (dup->next != NULL)
          dup->next->prev = dup->prev;
        free(dup);
      } else {
        runner = runner->next;
      }
    }
    curr = curr->next;
  }
}
