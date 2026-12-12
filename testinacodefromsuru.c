#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {
  int path;
  int rc = fork();
  if (rc < 0) {
    printf("process failed");
    exit(1);
  } else if (rc == 0) {
    printf("child process is created\n");
    printf("Child PID : %d \n", getpid());
    printf("Enter a number:");
    scanf("%d", &path);
    exit(0);
  } else {
    int status = 0;
    waitpid(rc, &status, 0);
    printf("child process finished");
    printf("\nchild exited status :%d", WEXITSTATUS(status));
    printf("\nParent PID : %d", getpid());
  }
  return 0;
}
