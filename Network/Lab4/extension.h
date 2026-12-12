#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

typedef struct sockaddr_in sockaddr_in;

int xsocket(int type) { return socket(AF_INET, type, 0); }

int xbind(int fd, int port) {
  sockaddr_in addr = {.sin_family = AF_INET,
                      .sin_port = htons(port),
                      .sin_addr.s_addr = INADDR_ANY};

  return bind(fd, (struct sockaddr *)&addr, sizeof(addr));
}

int xlisten(int fd, int backlog) { return listen(fd, backlog); }

int xaccept(int fd, sockaddr_in *addr) {
  socklen_t addrlen = sizeof(sockaddr_in);
  return accept(fd, (struct sockaddr *)addr, &addrlen);
}

int xrecv(int cfd, char data[], int datamax) {
  int len = recv(cfd, data, datamax - 1, 0);
  printf("rec: %d\n", len);
  return len;
}

int xsend(int cfd, char data[], int datalen) {
  return send(cfd, data, datalen, 0);
}

int xclose(int fd) {
  close(fd);
  return 0;
}
