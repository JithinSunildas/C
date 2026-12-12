#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <sys/socket.h>

int main() {
  int fd = socket(AF_INET, SOCK_DGRAM, 0);
  struct sockaddr_in addr = {.sin_family = AF_INET,
                             .sin_port = htons(9999),
                             .sin_addr.s_addr = INADDR_ANY};

  int status;

  char rdata[1001];
  struct sockaddr_in raddr;
  socklen_t raddrlen;
  int len;

  for (;;) {
    status = bind(fd, (const struct sockaddr *)&addr, sizeof(addr));
    raddrlen = sizeof(raddr);
    len = recvfrom(fd, rdata, sizeof(rdata) - 1, 0, (struct sockaddr *)&raddr,
                   &raddrlen);
    for (int i = 0; i < len; i++) {
      printf("%c", rdata[i]);
    }
  }

  return 0;
}
