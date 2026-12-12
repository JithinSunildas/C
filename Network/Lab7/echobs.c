#include "extension.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

#define SIZE 1024
#define MAX_CONN (SIZE / 8)

typedef struct {
  int fd;
  struct sockaddr_in addr;
  pthread_t tid;
} Connection;
Connection C[MAX_CONN];

void *echo(void *arg) {
  int idx = *(int *)arg;
  free(arg);
  pthread_detach(pthread_self());

  char data[SIZE];
  for (;;) {
    int rlen;
    if ((rlen = recv(C[idx].fd, data, SIZE - 1, 0)) <= 0)
      break;
    data[rlen] = '\0';
    for (int i = 0; i < MAX_CONN; i++) {
      if (i != idx && C[i].fd > 0)
        send(C[i].fd, data, rlen, 0);
    }
  }
  close(C[idx].fd);
  C[idx].fd = -1;
  return NULL;
}

void init_Conn() {
  for (int i = 0; i < MAX_CONN; i++)
    C[i].fd = -1;
}

int give_slot() {
  for (int i = 0; i < MAX_CONN; i++) {
    if (C[i].fd <= 0)
      return i;
  }
  return -1;
}

int main() {
  int fd = xsocket(SOCK_STREAM);

  xreuse(fd);
  if (xbind(fd, 9999) != 0)
    perror("Error: bind()\n");

  listen(fd, 10);
  printf("Echo Server listening on port: 9999\n");

  // Main client handler to spawn threads
  init_Conn();
  for (;;) {
    int slot = give_slot();
    if (slot < 0) {
      sleep(3);
      continue;
    }
    socklen_t caddrlen = sizeof(C[slot].addr);
    C[slot].fd = accept(fd, (struct sockaddr *)&C[slot].addr, &caddrlen);
    if (C[slot].fd < 0)
      continue;

    int *pclient = malloc(sizeof(int));
    *pclient = slot;
    pthread_t tid;

    if (pthread_create(&tid, NULL, echo, pclient) != 0) {
      perror("Error: pthread_create()");
      close(C[slot].fd);
      free(pclient);
    }
  }

  close(fd);
  return 0;
}
