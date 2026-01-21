#pragma once

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

typedef int T;
enum { MAX_ITEMS = 100 };

typedef struct q_t q_t;
struct q_t {
  int size;
  int max;
  T data[MAX_ITEMS];
};

void q_print(const char *name, const q_t *q) {
  printf("%s: ", name);
  for (int i = 0; i < q->size; i++) {
    printf(" %d ", q->data[i]);
  }
  printf("\n");
}

void q_init(q_t *q, int max) {
  q->size = 0;
  q->max = max;
}

bool q_empty(const q_t *q) { return q->size == 0; }

void q_enq(q_t *q, T x) {
  assert(q->size < q->max);
  q->data[q->size] = x;
  q->size++;
}

void q_add_index(q_t *q, T x, int pos) {
  // q_print("before add index", q);
  assert(q->size < q->max);
  for (int i = q->size - 1; i >= pos; i--) {
    q->data[i + 1] = q->data[i];
  }
  q->data[pos] = x;
  q->size++;
  // q_print("after add index", q);
}

T q_remove_index(q_t *q, int pos) {
  // q_print("before remove index", q);
  assert(0 <= pos && pos < q->size);
  T ret = q->data[pos];
  for (int i = pos + 1; i < q->size; i++) {
    q->data[i - 1] = q->data[i];
  }
  q->size--;
  // q_print("after remove index", q);
  return ret;
}

T q_deq(q_t *q) {
  T ret = q_remove_index(q, 0);
  return ret;
}

void q_push_front(q_t *q, T x) { q_add_index(q, x, 0); }
