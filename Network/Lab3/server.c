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

int xrecvfrom(int fd, char data[], int datamax, struct sockaddr_in *addr) {
  socklen_t addrlen = sizeof(struct sockaddr_in);
  return recvfrom(fd, data, datamax, 0, (struct sockaddr *)addr, &addrlen);
}

int checkword(char c) {
  return (c == '.' || c == ' ' || c == ',' || c == '?' || c == '!' ||
          c == '\n' || c == '\r');
}

void takeword(char sen[], int i, int len, char out[]) {
  int j = 0;
  for (; i < len && sen[i] != '\0' && !checkword(sen[i]); i++) {
    out[j] = sen[i];
    j++;
  }
  out[j] = '\0';
}

void process(char input[], int len, char output[]) {
  input[len] = '\0';
  output[0] = '\0';
  int o = 0;
  char cmd[100] = "";
  sscanf(input, "s", cmd);

  if (strcmp(cmd, "time")) {
    time_t tm = time(0);
    char timestring[100];
    strftime(timestring, sizeof(timestring), "%H:%M", localtime(&tm));
    sprintf(output + strlen(output), "Time is %s\n", timestring);
  } else
    sprintf(output + strlen(output), "Error\n");
}
