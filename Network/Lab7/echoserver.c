#include "extension.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

#define SIZE 1024

void *echo(void *arg) {
  int cfd = *(int *)arg;
  free(arg);
  pthread_detach(pthread_self());

  char data[SIZE];
  for (;;) {
    int rlen = recv(cfd, data, SIZE - 1, 0);
    data[rlen] = '\0';
    send(cfd, data, rlen, 0);
  }
  close(cfd);
  return NULL;
}

int main() {
  int fd = xsocket(SOCK_STREAM);

  xreuse(fd);
  if (xbind(fd, 9999) != 0)
    perror("Error: bind()\n");

  listen(fd, 10);
  printf("Echo Server listening on port: 9999\n");

  // Main client handlet to spawn threads
  for (;;) {
    struct sockaddr_in caddr;
    socklen_t caddrlen = sizeof(caddr);
    int cfd = accept(fd, (struct sockaddr *)&caddr, &caddrlen);
    if (cfd < 0)
      continue;

    int *pclient = malloc(sizeof(int));
    *pclient = cfd;
    pthread_t tid;

    if (pthread_create(&tid, NULL, echo, pclient) != 0) {
      perror("Error: pthread_create()");
      close(cfd);
      free(pclient);
    }
  }

  close(fd);
  return 0;
}
