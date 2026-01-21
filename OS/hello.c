
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>

extern char** environ;


void enthoorufunction(int sig){

 printf("signal handler called: %d\n",sig);

}
//  PATH=lm
//  as=xb
//  NULL

int main(int argc, char* argv[]){

 //RTFM
 signal(SIGINT, enthoorufunction);

 printf("Hello S4! Welcome to OS class\n");

 printf("Number of arguments: %d\n", argc);
 for(int i=0; i<argc; i++){
   printf("argv[%d] = %s\n", i, argv[i]);
 }

 for(int i=0; environ[i]!= NULL; i++){
  printf("environ[%d]=%s\n", i, environ[i]);
 }

 for(int i=0; i<100; i++){
   printf("My i=%d\n", i);
   sleep(1);
 }
 exit(64);
 //return 73;
}

