#include <stdio.h>

int f() {
  printf("f");
  return 0;
}

int g() {
  printf("g");
  return 1;
}

int main() {
  printf("%d %d\n", f(), g());
  return 0;
}
