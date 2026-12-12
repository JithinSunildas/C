#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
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

int process(int len, char input[], char output[], int max) {
  printf("Input len: %d\n", len);
  output[0] = '\0';
  char word[50];

  for (int i = 0; i < len; i++) {
    if (checkword(input[i])) {
      snprintf(output + strlen(output), max - strlen(output), "%c", input[i]);
    } else {
      takeword(input, i, len, word);
      int wlen = strlen(word);

      if (strcmp(word, "irl") == 0)
        strcat(output, "in real life");
      else if (strcmp(word, "idc") == 0)
        strcat(output, "i don't care");
      else if (strcmp(word, "tbh") == 0)
        strcat(output, "to be honest");
      else if (strcmp(word, "ll") == 0)
        strcat(output, "will");
      else if (strcmp(word, "idk") == 0)
        strcat(output, "i don't know");
      else if (strcmp(word, "dis") == 0)
        strcat(output, "this");
      else if (strcmp(word, "u") == 0)
        strcat(output, "you");
      else if (strcmp(word, "atm") == 0)
        strcat(output, "at the moment");
      else if (strcmp(word, "dat") == 0)
        strcat(output, "that");
      else if (strcmp(word, "tf") == 0)
        strcat(output, "what the fuck");
      else if (strcmp(word, "ttyl") == 0)
        strcat(output, "talk to you later");
      else
        strcat(output, word);

      if (wlen > 0)
        i += wlen - 1;
    }
  }
  printf("Output len: %lu\n", strlen(output));

  return strlen(output);
}

int xsendto(int fd, char data[], int datalen, struct sockaddr_in addr) {
  return sendto(fd, data, datalen, 0, (const struct sockaddr *)&addr,
                sizeof(struct sockaddr_in));
}

int main() {
  int fd = xsocket(SOCK_DGRAM);
  xbind(fd, 9999);

  char rdata[1000], wdata[1000];
  struct sockaddr_in raddr;

  for (;;) {
    int rdatalen = xrecvfrom(fd, rdata, sizeof(rdata), &raddr);
    if (rdatalen <= 0)
      break;
    int wdatalen = process(rdatalen, rdata, wdata, sizeof(wdata));
    xsendto(fd, wdata, wdatalen, raddr);
  }

  close(fd);
  return 0;
}
