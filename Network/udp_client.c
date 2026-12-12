#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>

int main() {
    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    char data[1000];
    struct sockaddr_in addr = {.sin_family = AF_INET,
                               .sin_port = htons(9999),
                               .sin_addr.s_addr = inet_addr("127.0.0.1")};

    for (;;) {
        scanf("%s", data);
        int status = sendto(fd, data, strlen(data), 0,
                            (const struct sockaddr *)&addr, sizeof(addr));
    }

    return 0;
}
