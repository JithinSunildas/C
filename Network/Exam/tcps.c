#include <arpa/inet.h>
#include <netinet/in.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

void process(char input[], char output[], size_t out_size) {
  char op[32];
  int a, b;

  if (sscanf(input, "%31s %d %d", op, &a, &b) == 3) {
    if (strcmp(op, "add") == 0)
      snprintf(output, out_size, "%d\n", a + b);
  } else
    snprintf(output, out_size, "Error: Expected '<op> <num1> <num2>'\n");
}

void *handle_client(void *arg) {
  int cfd = *(int *)arg;
  free(arg);
  pthread_detach(pthread_self());
  char rdata[256], wdata[256];

  while (1) {
    int len = recv(cfd, rdata, sizeof(rdata) - 1, 0);
    if (len <= 0)
      break;
    rdata[len] = '\0';

    process(rdata, wdata, sizeof(wdata));
    send(cfd, wdata, strlen(wdata), 0);
  }

  close(cfd);
  return NULL;
}

int main() {
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  // int opt = 1;
  // setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

  struct sockaddr_in addr = {.sin_family = AF_INET,
                             .sin_port = htons(9999),
                             .sin_addr.s_addr = INADDR_ANY};

  bind(fd, (const struct sockaddr *)&addr, sizeof(addr));
  listen(fd, 10);
  printf("Multi-threaded TCP Server listening on port 9999...\n");

  while (1) {
    struct sockaddr_in raddr;
    socklen_t raddrlen = sizeof(raddr);

    int cfd = accept(fd, (struct sockaddr *)&raddr, &raddrlen);
    if (cfd < 0)
      continue;

    int *pclient = malloc(sizeof(int));
    *pclient = cfd;

    pthread_t tid;
    if (pthread_create(&tid, NULL, handle_client, pclient) != 0) {
      perror("Failed to create thread");
      close(cfd);
      free(pclient);
    }
  }

  close(fd);
  return 0;
}
