#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/udp.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>

#define SIZE 512

int main() {
  struct sockaddr_in addr = {.sin_family = AF_INET,
                             .sin_port = htons(9999),
                             .sin_addr.s_addr = inet_addr("127.0.0.1")};
  int fd = socket(AF_INET, SOCK_DGRAM, 0);
  socklen_t addrlen;

  for (;;) {
    addrlen = sizeof(addr);
    char rdata[SIZE], wdata[SIZE];
    fgets(rdata, SIZE, stdin);
    sendto(fd, rdata, strlen(rdata), 0, (const struct sockaddr *)&addr,
           addrlen);
    int wdatalen = recvfrom(fd, wdata, sizeof(wdata) - 1, 0, NULL, NULL);
    wdata[wdatalen] = '\0';
    printf("%s", wdata);
  }

  return 0;
}
