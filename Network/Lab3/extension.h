#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

int xsocket(int protocol) { return socket(AF_INET, protocol, 0); }

void xbind(int fd, int port) {
  struct sockaddr_in addr = {.sin_family = AF_INET,
                             .sin_port = htons(port),
                             .sin_addr.s_addr = INADDR_ANY};
  int status = bind(fd, (const struct sockaddr *)&addr, sizeof(addr));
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
