#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define SIZE 1024
#define CMAX SIZE / 8

typedef struct {
  int fd;
  struct sockaddr_in addr;
  pthread_t tid;
} Connection;
Connection Conn[CMAX];

void initConn() {
  for (int i = 0; i < CMAX; i++)
    Conn[i].fd = -1;
}

int give_slot() {
  for (int i = 0; i < CMAX; i++)
    if (Conn[i].fd < 0)
      return i;
  return -1;
}

void *echo(void *arg) {
  int slot = *(int *)arg;
  free(arg);
  char rdata[SIZE];
  for (;;) {
    int rdatalen = recv(Conn[slot].fd, rdata, SIZE - 1, 0);
    if (rdatalen <= 0)
      break;
    rdata[rdatalen] = '\0';
    fputs(rdata, stdout);
    for (int i = 0; i < CMAX; i++)
      if (i != slot && Conn[i].fd > 0)
        send(Conn[i].fd, rdata, strlen(rdata), 0);
  }
  close(Conn[slot].fd);
  Conn[slot].fd = -1;
  return NULL;
}

int main() {
  int fd = socket(AF_INET, SOCK_STREAM, 0), opt = 1;
  setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
  struct sockaddr_in addr = {.sin_family = AF_INET,
                             .sin_port = htons(9999),
                             .sin_addr.s_addr = INADDR_ANY};
  if (bind(fd, (struct sockaddr *)&addr, sizeof(addr)) < 0)
    return 1;
  listen(fd, 8);
  initConn();
  for (;;) {
    int slot = give_slot();
    if (slot < 0) {
      sleep(3);
      continue;
    }
    socklen_t caddrlen = sizeof(Conn[slot].addr);
    Conn[slot].fd = accept(fd, (struct sockaddr *)&Conn[slot].addr, &caddrlen);
    int *tocken = malloc(sizeof(int));
    *tocken = slot;
    pthread_t tid;
    pthread_create(&tid, NULL, echo, tocken);
    pthread_detach(tid);
  }

  close(fd);
  return 0;
}
