#include "extension.h"
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define RMAX 512
#define WMAX 512
#define MAXCON 512
#define PORT 9999

typedef struct Connection {
  int value;
  int fd;
  struct sockaddr_in addr;
  char rdata[RMAX + 1];
  int rlen;
  char wdata[WMAX];
  int wlen;

  int matn;
  int mat[100][100];
} Connection;

Connection conn[MAXCON];

int xgets(char *data, int size, int cid) {
  return recv(conn[cid].fd, data, size, 0);
}

int xputs(const char *data, int cid) {
  return send(conn[cid].fd, data, strlen(data), 0);
}

int readM(int cid) {
  xputs("Enter order of Matrix: ", cid);
  xgets(conn[cid].rdata, conn[cid].rlen, cid);
  conn[cid].rdata[conn[cid].rlen] = '\0';
  sscanf(conn[cid].rdata, "%d%n", &conn[cid].matn, &conn[cid].rlen);

  int total = conn[cid].matn * conn[cid].matn, count = 0;

  while (count < total) {
    printf("%d", conn[cid].matn);
    xgets(conn[cid].rdata, conn[cid].rlen, cid);
    if (conn[cid].rlen <= 0) {
      return -1; // Client disconnected or error occurred
    }
    conn[cid].rdata[conn[cid].rlen] = '\0';

    char *ptr = conn[cid].rdata;
    int val, bytes;

    while (count < total && sscanf(ptr, "%d%n", &val, &bytes) == 1) {
      conn[cid].mat[count / conn[cid].matn][count % conn[cid].matn] = val;
      ptr += bytes;
      count++;
    }
  }
  return 0; // Successfully populated all elements
}

int isUpper(int order, int Matrix[order][order]) {
  for (int i = 1; i < order; i++) {
    for (int j = 0; j < i; j++) {
      if (Matrix[i][j] != 0)
        return 0;
    }
  }
  return 1;
}

int isLower(int order, int Matrix[order][order]) {
  for (int i = 1; i < order; i++) {
    for (int j = 0; j < i; j++) {
      if (Matrix[j][i] != 0)
        return 0;
    }
  }
  return 1;
}

void process(int cid) {
  readM(cid);
  int upper = isUpper(conn[cid].matn, conn[cid].mat);
  int lower = isLower(conn[cid].matn, conn[cid].mat);

  if (upper && lower) {
    sprintf(conn[cid].wdata, "Matrix is diagonal.\n");
  } else if (upper) {
    sprintf(conn[cid].wdata, "Matrix is upper triangular.\n");
  } else if (lower) {
    sprintf(conn[cid].wdata, "Matrix is lower triangular.\n");
  } else {
    sprintf(conn[cid].wdata, "Normal matrix.\n");
  }
  xputs(conn[cid].wdata, cid);
}

int main() {
  int fd = xsocket(SOCK_STREAM);
  xbind(fd, PORT);
  listen(fd, 10);
  printf("Server started at port: %d\n", PORT);
  for (;;) {
    int cid = 0;
    conn[cid].fd = xaccept(fd, &conn[cid].addr);
    if (conn[cid].fd < 0) {
      perror("Error\n");
      return 1;
    }
    printf("Connected\n");
    process(cid);
    close(conn[cid].fd);
    printf("Disconnected\n");
  }

  return 0;
}
