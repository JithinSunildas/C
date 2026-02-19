#include <stdio.h>
#include <unistd.h>
#include <spawn.h>
#include <sys/wait.h>

int main(){

 int pid=0;
 char* new_argv[] = { "world", "myarg1", "hello.c","-l"};
 char* new_environ[] = {"Key=VAL"};

 int ret=posix_spawn(&pid, "./hello", NULL, NULL, new_argv, new_environ);

 printf("\n\nSpawn returned %d\n", ret);
 if(ret < 0){
   printf("ER: %d\n", ret);
   return 1;
 }

 printf("pid : %d\n", pid);

 int status = 0;
 ret = waitpid(pid, &status, 0);
 if(ret < 0){
   printf("ER: %d\n", ret);
   return 1;
 }

 printf("status of pid : %d is: %d\n", pid, status);

 return 0;

}

