// list/list.c
// 
// Implementation for linked list.
//
// Spencer Clark


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"
#include <stdbool.h>
// empty list
list_t *list_alloc() { 
  list_t *l = malloc(sizeof(list_t));
  if (l == NULL) return NULL;
  l->head = NULL;
  return l;
}
// frees every node, then the list
void list_free(list_t *l) {
  node_t *curr = l->head;
  while (curr) {
      node_t *next = curr->next;
      free(curr);
      curr = next;
  }
  free(l);
}
node_t *getNode(elem value) {
  node_t *n = malloc(sizeof(node_t));
  if (n == NULL) return NULL;
  n->value = value;
  n->next = NULL;
  return n;
}
// prints the list as 1->2->NULL
void list_print(list_t *l) {
  for (node_t *c = l->head; c; c= c->next) printf("%d->", c->value);
  printf("NULL\n");
}

// returns list as string
char * listToString(list_t *l) {
  int size = 5;
  for (node_t *c = l->head; c; c= c->next) size += snprintf(NULL, 0, "%d->", c->value);
  char *buf = malloc(size);
  if (buf == NULL) return NULL;
  int pos = 0;
  for (node_t*c = l->head; c; c = c->next) pos += sprintf(buf + pos, "%d->", c->value);
  sprintf(buf + pos, "NULL");
  return buf;
}
// Counts nodes in list
int list_length(list_t *l) {
  int n = 0;
  for (node_t *c = l->head; c != NULL; c = c->next) n++;
  return n;
}

// adds value at end of list
void list_add_to_back(list_t *l, elem value) {
  node_t **p = &l->head;
  while (*p) p = &(*p)->next;
  *p = getNode(value);
}
// Removes first node and reutns the value
void list_add_to_front(list_t *l, elem value) {
  node_t *n = getNode(value);
  n->next = l->head;
  l->head = n;
}

// Inserts at index at 1
void list_add_at_index(list_t *l, elem value, int index) {
  if (index < 1) return;
  node_t **p = &l->head;
  for (int i = 1; i < index; i++) {
      if (!*p) return;
      p = &(*p)->next;
  }
  node_t *n = getNode(value);
  n->next = *p;
  *p = n;

}

elem list_remove_from_back(list_t *l) {
  return  list_remove_at_index(l, list_length(l));
  
}
elem list_remove_from_front(list_t *l) {
   return list_remove_at_index(l, 1);
  }
  
// removes node at the index and returns its value or -1 if out of range

elem list_remove_at_index(list_t *l, int index) { 
  if (index < 1) return -1;
  node_t **p = &l->head;
  for (int i = 1; i < index && *p; i++) p = &(*p)->next;
  if (!*p) return -1;
  node_t *target = *p;
  elem value = target->value;
  *p = target->next;
  free(target);
  return value;

}

bool list_is_in(list_t *l, elem value) {
  return list_get_index_of(l, value) != -1;
}
elem list_get_elem_at(list_t *l, int index) { 
  if (index < 1) return -1;
  node_t *c = l->head;
  for (int i = 1; i < index && c; i++) c = c->next;
  return c ? c->value : -1;
}
// returns the index of value or -1 if not found
int list_get_index_of(list_t *l, elem value) {
  int i = 1;
  for ( node_t *c = l->head; c; c = c->next, i++)
      if (c->value == value) return i;
  return -1;
}

