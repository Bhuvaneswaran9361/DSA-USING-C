#include "linkedlist.h"
#include <stdio.h>
#include <stdlib.h>

static int len(struct Node *head);
static void swap(int *a, int *b);
static struct Node *middle_node(struct Node *head);

struct Node *create_node(int data) {
  struct Node *new_node = (struct Node *)malloc(sizeof(Node));
  if (new_node == NULL) {
    fprintf(stderr, "Memory allocation failed!\n");
    exit(1);
  }
  new_node->data = data;
  new_node->next = NULL;
  return new_node;
}

void append(struct Node **head, int data) {
  struct Node *new_node = create_node(data);
  if (*head == NULL) {
    *head = new_node;
    return;
  }
  struct Node *temp = *head;
  while (temp->next != NULL) {
    temp = temp->next;
  }
  temp->next = new_node;
  return;
}

void free_nodes(struct Node **head) {
  struct Node *temp;
  while (*head != NULL) {
    temp = *head;
    *head = (*head)->next;
    free(temp);
  }
}

void add(struct Node **head, int data) {
  struct Node *new_node = create_node(data);
  new_node->next = *head;
  *head = new_node;
  return;
}

void insert(struct Node **head, int pos, int data) {
  struct Node *new_node = create_node(data);
  if (*head == NULL || pos == 1) {
    new_node->next = *head;
    *head = new_node;
    return;
  }
  struct Node *temp = *head;
  for (int i = 1; i < pos - 1 && temp->next != NULL; i++) {
    temp = temp->next;
  }
  new_node->next = temp->next;
  temp->next = new_node;
}

void to_string(struct Node *head) {
  if (head == NULL) {
    printf("List is Empty!.");
    return;
  }
  struct Node *temp = head;
  printf("[");
  while (temp->next != NULL) {
    printf(" %d,", temp->data);
    temp = temp->next;
  }
  printf(" %d ]\n", temp->data);
}

void free_node_start(struct Node **head) {
  if ((*head) == NULL)
    return;
  struct Node *temp = *head;
  *head = (*head)->next;
  free(temp);
}

void free_node_end(struct Node **head) {
  if ((*head) == NULL)
    return;

  if ((*head)->next == NULL) {
    (*head) = NULL;
    return;
  }
  struct Node *temp = *head;

  while (temp->next->next != NULL) {
    temp = temp->next;
  }
  struct Node *t = temp->next;
  temp->next = NULL;
  free(t);
}

void free_node_position(struct Node **head, int pos) {
  if (pos == 1) {
    free_node_start(head);
    return;
  }
  if (len((*head)) < pos) {
    printf("List size is Less than the delete position!.\n");
    return;
  }
  if (len((*head)) == pos) {
    free_node_end(head);
    return;
  }
  struct Node *temp = (*head);
  for (int i = 1; i < pos - 1; i++) {
    temp = temp->next;
  }
  struct Node *t = temp->next;
  temp->next = temp->next->next;
  printf("Value %d is remove from the Position : %d\n", t->data, pos);
  free(t);
}

int len(struct Node *head) {
  if (head == NULL)
    return 0;
  int length = 0;
  struct Node *temp = head;
  while (temp != NULL) {
    temp = temp->next;
    length++;
  }
  return length;
}

void get_length(struct Node *head) {
  printf("Size of List : %d\n", len(head));
  return;
}

void reverse_list_recursive(struct Node **head) {
  if ((*head) == NULL || (*head)->next == NULL)
    return;

  struct Node *fast = (*head);
  struct Node *prev = fast->next;

  reverse_list_recursive(&prev);

  fast->next->next = fast;
  fast->next = NULL;

  (*head) = prev;
}

void reverse_list_loop(struct Node **head) {
  if ((*head) == NULL || (*head)->next == NULL)
    return;

  struct Node *curr = (*head);
  struct Node *prev = NULL;
  struct Node *nxt = NULL;
  while (curr != NULL) {
    nxt = curr->next;
    curr->next = prev;
    prev = curr;
    curr = nxt;
  }
  (*head) = prev;
}

static void swap(int *a, int *b) {
  int t = *a;
  *a = *b;
  *b = t;
}

int is_empty(struct Node *head) {
  if (head == NULL)
    return 1;
  return 0;
}

int find_by_position(struct Node *head, int pos) {
  if (is_empty(head))
    return -1;
  if (pos < 0 || pos > len(head))
    return -1;
  struct Node *temp = head;
  for (int i = 0; i < pos - 1; i++) {
    temp = temp->next;
  }
  return temp->data;
}

int find_by_value(struct Node *head, int val) {
  if (is_empty(head))
    return -1;
  struct Node *temp = head;
  int i = 0;
  while (temp != NULL) {
    if (temp->data == val)
      return i;
    i++;
    temp = temp->next;
  }
  return -1;
}

int cycle_detection(struct Node *head) {
  if (is_empty(head) || head->next == NULL)
    return 0;
  struct Node *fast = head;
  struct Node *slow = head;

  while (fast != NULL && fast->next != NULL) {
    fast = fast->next->next;
    slow = slow->next;
    if (slow == fast)
      return 1;
  }
  return 0;
}

int middle(struct Node *head) {
  if (is_empty(head) || head->next == NULL)
    return -1;

  struct Node *fast = head;
  struct Node *slow = head;

  while (fast != NULL && fast->next != NULL) {
    fast = fast->next->next;
    slow = slow->next;
  }
  return slow->data;
}

static struct Node *middle_node(struct Node *head) {
  if (is_empty(head) && head->next == NULL)
    return NULL;

  struct Node *fast = head;
  struct Node *slow = head;

  while (fast->next != NULL && fast->next->next != NULL) {
    fast = fast->next->next;
    slow = slow->next;
  }
  return slow;
}

static struct Node *merge(struct Node *a, struct Node *b) {
  if (is_empty(a))
    return b;
  if (is_empty(b))
    return a;

  struct Node *temp = NULL;
  struct Node *dummy = create_node(0);
  temp = dummy;

  while (a != NULL && b != NULL) {
    if (a->data <= b->data) {
      temp->next = a;
      a = a->next;
    } else {
      temp->next = b;
      b = b->next;
    }
    temp = temp->next;
  }
  if (a != NULL) {
    temp->next = a;
  }
  if (b != NULL) {
    temp->next = b;
  }
  struct Node *t = dummy->next;
  free(dummy);
  return t;
}

void sort_list(struct Node **head) {
  if (is_empty((*head)) || (*head)->next == NULL)
    return;

  struct Node *mid = middle_node(*head);
  if (mid == NULL)
    return;
  struct Node *next_to_mid = mid->next;

  // Disconnect the left half from the right half
  mid->next = NULL;

  // Sort the two halves recursively and merge them
  struct Node *left = *head;
  struct Node *right = next_to_mid;

  sort_list(&left);
  sort_list(&right);

  *head = merge(left, right);
}
