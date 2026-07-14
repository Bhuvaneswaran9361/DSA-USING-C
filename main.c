#include "DoublyLinkedList/doublylinkedlist.h"

int main() {
  struct Node *head = create_node(2);
  add(&head, 1);
  add(&head, 4);
  append(&head, 3);
  to_string(head);
  reverse_loop(&head);
  to_string(head);
  get_length(head);
  sort_list(&head);
  to_string(head);
  return 0;
}
