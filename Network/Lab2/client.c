#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int xsocket(int protocol) { return socket(AF_INET, protocol, 0); }

int xrecvfrom(int fd, char data[], int datamax, struct sockaddr_in *addr) {
  socklen_t addrlen = sizeof(struct sockaddr_in);
  return recvfrom(fd, data, datamax, 0, (struct sockaddr *)addr, &addrlen);
}

int main() {
  int fd = xsocket(SOCK_DGRAM);
  struct sockaddr_in addr = {.sin_family = AF_INET,
                             .sin_port = htons(9999),
                             .sin_addr.s_addr = inet_addr("127.0.0.1")};

  char rdata[1000], wdata[1000];
  struct sockaddr_in raddr;

  for (;;) {
    fgets(rdata, sizeof(rdata), stdin);
    int rdatalen = strlen(rdata);
    if (rdatalen <= 0)
      break;
    int status = sendto(fd, rdata, strlen(rdata), 0,
                        (const struct sockaddr *)&raddr, sizeof(raddr));
    int wdatalen = xrecvfrom(fd, wdata, sizeof(wdata), &raddr);
    wdata[wdatalen] = '\0';
    printf("%s\n", wdata);
  }

  close(fd);

  return 0;
}
