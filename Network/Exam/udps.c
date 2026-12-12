#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

void process(char *rdata, char *wdata) {
  char op[8];
  int m, n;
  if (sscanf(rdata, "%7s%d%d", op, &m, &n) == 3) {
    if (strcmp(op, "add") == 0)
      snprintf(wdata, 256, "%d\n", m + n);
  } else
    snprintf(wdata, 256, "%s\n", "invalid command");
}

int main() {
  int fd = socket(AF_INET, SOCK_DGRAM, 0);
  if (fd < 0) {
    perror("fd failed\n");
    return 1;
  }
  struct sockaddr_in addr = {
      .sin_family = AF_INET,
      .sin_addr.s_addr = INADDR_ANY,
      .sin_port = htons(9999),
  };

  int status, rdatalen;
  char rdata[256], wdata[256];
  struct sockaddr_in raddr;
  socklen_t raddrlen;

  status = bind(fd, (const struct sockaddr *)&addr, sizeof(addr));
  if (status < 0) {
    perror("bind failed\n");
    close(fd);
    return 1;
  }
  printf("udp server running on localhost:9999\n");

  for (;;) {
    raddrlen = sizeof(raddr);
    rdatalen = recvfrom(fd, rdata, sizeof(rdata) - 1, 0,
                        (struct sockaddr *)&raddr, &raddrlen);
    if (rdatalen < 0) {
      perror("recvfrom error\n");
      continue;
    }
    rdata[rdatalen] = '\0';
    printf("%s\n", rdata);
    process(rdata, wdata);
    sendto(fd, wdata, strlen(wdata), 0, (const struct sockaddr *)&raddr,
           raddrlen);
  }

  close(fd);
  return 0;
}
