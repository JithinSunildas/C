#include "extension.h"
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int main() {
  int fd = xsocket(SOCK_STREAM);
  xbind(fd, 9999);
  listen(fd, 10);
  printf("TCP socket listening on 9999\n");

  while (1) {
    struct sockaddr_in raddr;
    socklen_t raddrlen = sizeof(raddr);
    int cfd = accept(fd, (struct sockaddr *)&raddr, &raddrlen);
    if (cfd < 0)
      continue;

    char rdata[256], wdata[256];

    while (1) {
      int rdatalen = xrecv(cfd, rdata, sizeof(rdata) - 1);
      if (rdatalen <= 0)
        break;

      process(rdata, rdatalen, wdata);
      xsend(cfd, wdata, strlen(wdata));
    }

    close(cfd);
  }

  close(fd);
  return 0;
}
