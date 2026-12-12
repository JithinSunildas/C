#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define SIZE 1024

int main() {
  struct sockaddr_in addr = {.sin_addr.s_addr = inet_addr("127.0.0.1"),
                             .sin_family = AF_INET,
                             .sin_port = htons(9999)};
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  if (connect(fd, (const struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("Error: connecting to server\n");
    return 1;
  }
  char rdata[SIZE], wdata[SIZE];
  printf("Give file name: ");
  scanf("%s", rdata);
  send(fd, rdata, strlen(rdata), 0);
  for (;;) {
    int wdatalen = recv(fd, wdata, sizeof(wdata) - 1, 0);
    wdata[wdatalen] = '\0';
    printf("%s", wdata);
  }

  close(fd);
  return 0;
}
