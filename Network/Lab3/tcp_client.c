#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

int xsocket(int protocol) { return socket(AF_INET, protocol, 0); }

struct sockaddr_in createaddr(const char *ip, int port) {
  struct sockaddr_in ret = {.sin_family = AF_INET,
                            .sin_port = htons(port),
                            .sin_addr.s_addr = inet_addr(ip)};
  return ret;
}

int xrecv(int fd, char data[], int datamax) {
  return recv(fd, data, datamax, 0);
}

int xsend(int fd, char data[], int datalen) {
  return send(fd, data, datalen, 0);
}

void process(char input[], int len, char output[]) {
  input[len] = '\0';
  output[0] = '\0';
  char cmd[128] = "";

  if (sscanf(input, "%127s", cmd) != 1) {
    sprintf(output, "Error\n");
    return;
  }

  if (strcmp(cmd, "time") == 0) {
    time_t tm = time(0);
    char timestring[100];
    strftime(timestring, sizeof(timestring), "%H:%M", localtime(&tm));
    sprintf(output, "Time is %s\n", timestring);
  } else {
    sprintf(output, "Error\n");
  }
}

int main() {
  struct sockaddr_in raddr = createaddr("127.0.0.1", 9999);

  int fd = xsocket(SOCK_STREAM);
  int status = connect(fd, (struct sockaddr *)&raddr, sizeof(raddr));
  if (status < 0) {
    perror("Error");
    exit(1);
  }

  char rdata[128], wdata[128];

  while (1) {
    fgets(wdata, sizeof(rdata), stdin);
    xsend(fd, wdata, strlen(wdata));
    int rdatalen = xrecv(fd, rdata, sizeof(rdata));
    rdata[rdatalen] = '\0';
    printf("%s", rdata);
  }
  close(fd);
  return 0;
}
