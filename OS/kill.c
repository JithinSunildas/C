#include <signal.h>
#include <stdio.h>

int main(){
  int pid;
  int signum;
  int ret;
  printf("Enter process id to send the signal to: \n");
  scanf("%d", &pid);
  printf("Enter signalnum: \n");
  scanf("%d", &signum);

  ret = kill(pid, signum);

  printf("RET: %d\n", ret);


}

