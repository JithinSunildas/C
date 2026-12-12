#include <netinet/in.h>
#include <netinet/udp.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#define SIZE 512

int isdelim(char c) {
  return (c == ' ' || c == ',' || c == '.' || c == '\n' || c == '\0');
}

int getword(char data[], char word[], int i) {
  for (int j = 0; j < 64; j++) {
    if (isdelim(data[i + j])) {
      word[j] = '\0';
      return i + j;
    } else
      word[j] = data[i + j];
  }
  return 0;
}

void process(char rdata[], char wdata[]) {
  char word[64];
  wdata[0] = '\0';
  for (int i = 0; rdata[i] != '\0' && i < SIZE;) {
    i = getword(rdata, word, i);
    if (!strcmp(word, "time")) {
      time_t now = time(NULL);
      strftime(wdata, SIZE, "%Y-%m-%d %H:%M:%S", localtime(&now));
    } else if (!strcmp(word, "idc"))
      strcat(wdata, "I don't care");
    else if (!strcmp(word, "idk"))
      strcat(wdata, "I don't know");
    else
      strcat(wdata, word);
    if (rdata[i] != '\0') {
      int len = strlen(wdata);
      wdata[len] = rdata[i];
      wdata[len + 1] = '\0';
      i++;
    }
  }
}

int main() {
  struct sockaddr_in addr = {.sin_family = AF_INET,
                             .sin_addr.s_addr = INADDR_ANY,
                             .sin_port = htons(9999)};
  int fd = socket(AF_INET, SOCK_DGRAM, 0);
  int rdatalen, status = bind(fd, (const struct sockaddr *)&addr, sizeof(addr));
  struct sockaddr_in raddr;
  socklen_t raddrlen;

  for (;;) {
    char rdata[SIZE], wdata[SIZE];
    raddrlen = sizeof(raddr);
    rdatalen = recvfrom(fd, rdata, sizeof(rdata) - 1, 0,
                        (struct sockaddr *)&raddr, &raddrlen);
    if (rdatalen < 0) {
      perror("Error: recvfrom failed.\n");
      continue;
    }
    rdata[rdatalen] = '\0';
    process(rdata, wdata);
    sendto(fd, wdata, strlen(wdata), 0, (struct sockaddr *)&raddr, raddrlen);
  }

  close(fd);
  return 0;
}
