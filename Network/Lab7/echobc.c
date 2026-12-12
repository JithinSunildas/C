#include "extension.h"
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int main() {
  int fd = xsocket(SOCK_STREAM);
  struct sockaddr_in raddr = {
      .sin_family = AF_INET,
      .sin_port = htons(9999),
      .sin_addr.s_addr = inet_addr("127.0.0.1"),
  };
  int status = connect(fd, (struct sockaddr *)&raddr, sizeof(raddr));
  if (status < 0) {
    perror("Error: connect()\n");
    exit(1);
  }

  char rdata[128], wdata[128];

  for (;;) {
    fgets(wdata, sizeof(rdata), stdin);
    send(fd, wdata, strlen(wdata), 0);
    int rdatalen = recv(fd, rdata, sizeof(rdata), 0);
    rdata[rdatalen] = '\0';
    printf("%s", rdata);
  }
  close(fd);
  return 0;
}
