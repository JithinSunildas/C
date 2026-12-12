#include <netinet/in.h>
#include <netinet/tcp.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define SIZE 1024

void process(int cfd, char rdata[], char name[]) {
  char wdata[SIZE];
  FILE *fp = fopen(name, "r");
  if (!fp) {
    snprintf(wdata, SIZE, "Error: file not found: %s\n", name);
    send(cfd, wdata, strlen(wdata), 0);
  } else {
    snprintf(wdata, SIZE, "Success: sending file: %s\n", name);
    send(cfd, wdata, strlen(wdata), 0);
    while (fgets(wdata, sizeof(wdata), fp))
      send(cfd, wdata, strlen(wdata), 0);
    fclose(fp);
  }
}

void *handleclient(void *arg) {
  int cfd = *(int *)arg;
  free(arg);

  for (;;) {
    char rdata[SIZE], name[32];
    int rdatalen = recv(cfd, rdata, sizeof(rdata) - 1, 0);
    if (rdatalen <= 0)
      break;
    rdata[rdatalen] = '\0';
    sscanf(rdata, "%31s", name);
    process(cfd, rdata, name);
  }

  close(cfd);
  return NULL;
}

int main() {
  struct sockaddr_in addr = {.sin_family = AF_INET,
                             .sin_port = htons(9999),
                             .sin_addr.s_addr = INADDR_ANY};
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  int stat = bind(fd, (struct sockaddr *)&addr, sizeof(addr));
  listen(fd, 10);

  for (;;) {
    struct sockaddr_in raddr;
    socklen_t raddrlen = sizeof(raddr);
    int cfd = accept(fd, (struct sockaddr *)&raddr, &raddrlen);
    int *tocken = malloc(sizeof(int));
    *tocken = cfd;
    pthread_t tid;
    pthread_create(&tid, 0, handleclient, tocken);
    pthread_detach(tid);
  }

  close(fd);
  return 0;
}
