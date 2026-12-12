#include <stdio.h>

#define P 5 // Number of processes
#define R 3 // Number of resources

int main() {
  int alloc[P][R], max[P][R], avail[R], need[P][R];
  int finished[P] = {0}, safe_seq[P], count = 0;

  // Input Allocation Matrix
  printf("Enter Allocation Matrix:\n");
  for (int i = 0; i < P; i++)
    for (int j = 0; j < R; j++)
      scanf("%d", &alloc[i][j]);

  // Input Max Matrix
  printf("Enter Max Matrix:\n");
  for (int i = 0; i < P; i++)
    for (int j = 0; j < R; j++)
      scanf("%d", &max[i][j]);

  // Input Available Resources
  printf("Enter Available Resources: ");
  for (int i = 0; i < R; i++)
    scanf("%d", &avail[i]);

  // Calculate Need Matrix: Need = Max - Allocation
  for (int i = 0; i < P; i++)
    for (int j = 0; j < R; j++)
      need[i][j] = max[i][j] - alloc[i][j];

  // Banker's Algorithm Logic
  while (count < P) {
    int found = 0;
    for (int i = 0; i < P; i++) {
      if (finished[i] == 0) {
        int j;
        for (j = 0; j < R; j++) {
          if (need[i][j] > avail[j])
            break;
        }

        // If all needs of process i can be satisfied
        if (j == R) {
          for (int k = 0; k < R; k++)
            avail[k] += alloc[i][k];

          safe_seq[count++] = i;
          finished[i] = 1;
          found = 1;
        }
      }
    }

    if (found == 0) {
      printf("\nSystem is in UNSAFE State!\nProcesses in DeadLock: ");
      for (int i = 0; i < P; i++) {
        for (int j = 0; j <= count; j++) {
          if (i == safe_seq[j]) {
            found = 0;
            break;
          }
          found = 1;
        }
        if (found == 1)
          printf("P%d ", i);
      }
      printf("\n");
      return 0;
    }
  }

  // Output Safe Sequence
  printf("\nSystem is in SAFE State.\nSafe Sequence: ");
  for (int i = 0; i < P - 1; i++)
    printf("P%d -> ", safe_seq[i]);
  printf("P%d\n", safe_seq[P - 1]);

  return 0;
}
