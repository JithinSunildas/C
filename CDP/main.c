#include <stdlib.h>

#define N 64

typedef struct {
  int id;
  int neighbours[N];
} Node;

typedef struct {
  int nodes[N];
  int clique;
} Clique;

void initG(Node nodes[], Clique cliques[]) {
  for (int i = 0; i < N; i++) {
    cliques[i].clique = -1;
    nodes[i].id = i;
    for (int j = 0; j < N; j++) {
      nodes[i].neighbours[j] = -1;
      cliques[i].nodes[j] = -1;
    }
  }
}

void makeG(Node nodes[]) {
  int pool[N];
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++)
      pool[j] = j;
    int rndconn = rand() % (N - 1), j = 0;
    while (j < rndconn) {
      int rndnode = rand() % N;
      if (pool[rndnode] == rndnode && rndnode != i) {
        nodes[i].neighbours[j++] = rndnode;
        pool[rndnode] = -1;
      }
    }
  }
}

int main() {
  Clique cliques[N];
  Node nodes[N];
  initG(nodes, cliques);
  makeG(nodes);

  return 0;
}
