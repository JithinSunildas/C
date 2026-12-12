#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int xsocket(int protocol) {
    int fd = socket(AF_INET, protocol, 0);
    return fd;
}

void xbind(int fd, int port) {
    struct sockaddr_in addr = {.sin_family = AF_INET,
                               .sin_port = htons(port),
                               .sin_addr.s_addr = INADDR_ANY};
    int status = bind(fd, (const struct sockaddr *)&addr, sizeof(addr));
}

int xrecvfrom(int fd, char data[], int datamax, struct sockaddr_in *addr) {
    socklen_t addrlen = sizeof(struct sockaddr_in);
    int len = recvfrom(fd, data, datamax, 0, (struct sockaddr *)addr, &addrlen);
    return len;
}

int process(int len, char input[], char output[], int max) {
    printf("Input len: %d\n", len);

    for (int i = 0; i < len; i++) {
        printf("%c", input[i]);
    }
    printf("\n");
    output[0] = 'h';
    output[1] = 'i';
    output[2] = '\0';
    printf("%s", output);

    return strlen(output);
}

int xsendto(int fd, char data[], int datalen, struct sockaddr_in addr) {
    int len = sendto(fd, data, datalen, 0, (const struct sockaddr *)&addr,
                     sizeof(struct sockaddr_in));
    return len;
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
