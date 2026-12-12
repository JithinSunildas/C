#include <stdio.h>
#define MAX 10

int main() {
  int n, m;
  printf("Enter the no.of process: ");
  scanf("%d", &n);

  printf("Enter the number of resources: ");
  scanf("%d", &m);

  int allocation[n][m], max[n][m], need[n][m];
  int available[m];
  int finish[n], safeseq[n], work[m];

  printf("Enter the allocation matrix:\n");
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      scanf("%d", &allocation[i][j]);
    }
  }

  printf("Enter the max matrix:\n");
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      scanf("%d", &max[i][j]);
    }
  }

  printf("Enter the available resources:\n");
  for (int i = 0; i < m; i++) {
    scanf("%d", &available[i]);
  }

  // Calculate need matrix
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      need[i][j] = max[i][j] - allocation[i][j];
    }
  }

  // Initialize finish and work
  for (int i = 0; i < n; i++) {
    finish[i] = 0;
  }

  for (int i = 0; i < m; i++) {
    work[i] = available[i];
  }

  int count = 0;

  while (count < n) {
    int found = 0;

    for (int i = 0; i < n; i++) {
      if (finish[i] == 0) {
        int j;
        for (j = 0; j < m; j++) {
          if (need[i][j] > work[j]) {
            break;
          }
        }

        if (j == m) {
          for (int k = 0; k < m; k++) {
            work[k] += allocation[i][k];
          }

          safeseq[count++] = i;
          finish[i] = 1;
          found = 1;
        }
      }
    }

    if (found == 0) {
      break; // No process can proceed
    }
  }

  // Deadlock Detection Part
  if (count == n) {
    printf("\nSystem is in SAFE state.\nSafe sequence: ");
    for (int i = 0; i < n; i++) {
      printf("P%d ", safeseq[i]);
    }
  } else {
    printf("\nSystem is NOT in safe state.\n");
    printf("Deadlocked processes: ");
    for (int i = 0; i < n; i++) {
      if (finish[i] == 0) {
        printf("P%d ", i);
      }
    }
  }

  return 0;
}
