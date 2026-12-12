#include <stdio.h>

void readM(int order, int Matrix[order][order]) {
  char buff[128];
  int total = order * order, count = 0;
  while (count < total) { // reads until every element is red.
    fgets(buff, sizeof(buff), stdin);
    char *ptr = buff;
    int val, bytes;

    while (count < total && sscanf(ptr, "%d%n", &val, &bytes) == 1) {
      Matrix[count / order][count % order] = val;
      ptr += bytes;
      count++;
    }
  }
}

int isUpper(int order, int Matrix[order][order]) {
  for (int j, i = 1; i < order; i++) {
    for (j = 0; j < i; j++) {
      if (Matrix[i][j] != 0)
        return 0;
    }
  }
  return 1;
}

int isLower(int order, int Matrix[order][order]) {
  for (int j, i = 1; i < order; i++) {
    for (j = 0; j < i; j++) {
      if (Matrix[j][i] != 0)
        return 0;
    }
  }
  return 1;
}

void process(int order, int Matrix[order][order]) {
  int upper = isUpper(order, Matrix);
  int lower = isLower(order, Matrix);

  if (upper && lower) {
    printf("Matrix is diagonal.\n");
  } else if (upper) {
    printf("Matrix is upper triangular.\n");
  } else if (lower) {
    printf("Matrix is lower triangular.\n");
  } else {
    printf("Normal matrix.\n");
  }
}

int main() {
  int n;
  char buff[128];
  printf("Input the order of the matrix: ");
  fgets(buff, sizeof(buff), stdin);
  sscanf(buff, "%d", &n);
  int M[n][n];

  printf("Input the matrix:\n");
  readM(n, M);

  process(n, M);

  return 0;
}
