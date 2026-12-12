#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>

int xsocket(int protocol) { return socket(AF_INET, protocol, 0); }

int xbind(int fd, int port) {
  struct sockaddr_in addr = {.sin_family = AF_INET,
                             .sin_port = htons(port),
                             .sin_addr.s_addr = INADDR_ANY};
  return bind(fd, (const struct sockaddr *)&addr, sizeof(addr));
}

void xreuse(int fd) {
  int tmp = 1;
  int status = setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &tmp, sizeof(tmp));
  if (status < 0) {
    perror("Error");
    exit(1);
  }
}
