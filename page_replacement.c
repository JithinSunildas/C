#include <stdio.h>

void fifo(int n, int page[], int f) {
  int frame[100];
  int found;
  int next = 0;
  int fault = 0;

  printf("\n--- FIFO ---\n");
  for (int i = 0; i < f; i++) {
    frame[i] = -1;
  }

  for (int i = 0; i < n; i++) {
    found = 0;
    for (int j = 0; j < f; j++) {
      if (frame[j] == page[i]) {
        found = 1;
        break;
      }
    }
    if (!found) {
      frame[next] = page[i];
      next = (next + 1) % f;
      fault++;
    }
    printf("%d\t", page[i]);
    for (int j = 0; j < f; j++) {
      if (frame[j] == -1) {
        printf("-\t");
      } else {
        printf("%d\t", frame[j]);
      }
    }

    if (found) {
      printf("Hit\n");
    } else {
      printf("fault\n");
    }
  }
  printf("Total page faults= %d\n", fault);
}

void lru(int n, int page[], int f) {
  int frame[100], time[100];
  int found;
  int fault = 0, counter = 0;

  printf("\n--- LRU ---\n");
  for (int i = 0; i < f; i++) {
    frame[i] = -1;
    time[i] = 0;
  }

  for (int i = 0; i < n; i++) {
    found = 0;
    for (int j = 0; j < f; j++) {
      if (frame[j] == page[i]) {
        counter++;
        time[j] = counter;
        found = 1;
        break;
      }
    }
    if (!found) {
      int pos = 0;
      for (int j = 0; j < f; j++) {
        if (time[j] < time[pos]) {
          pos = j;
        }
      }
      frame[pos] = page[i];
      counter++;
      time[pos] = counter;
      fault++;
    }
    printf("%d\t", page[i]);
    for (int j = 0; j < f; j++) {
      if (frame[j] == -1) {
        printf("-\t");
      } else {
        printf("%d\t", frame[j]);
      }
    }

    if (found) {
      printf("Hit\n");
    } else {
      printf("fault\n");
    }
  }
  printf("Total page faults= %d\n", fault);
}

void optimal(int n, int page[], int f) {
  int frame[100];
  int found;
  int fault = 0;

  printf("\n--- Optimal ---\n");
  for (int i = 0; i < f; i++) {
    frame[i] = -1;
  }

  for (int i = 0; i < n; i++) {
    found = 0;
    for (int j = 0; j < f; j++) {
      if (frame[j] == page[i]) {
        found = 1;
        break;
      }
    }
    if (!found) {
      int pos = -1;

      for (int j = 0; j < f; j++) {
        if (frame[j] == -1) {
          pos = j;
          break;
        }
      }
      if (pos == -1) {
        int farthest = i + 1;
        pos = 0;
        for (int j = 0; j < f; j++) {
          int k;
          for (k = i + 1; k < n; k++) {
            if (frame[j] == page[k]) {
              break;
            }
          }
          if (k == n) {
            pos = j;
            break;
          }
          if (k > farthest) {
            farthest = k;
            pos = j;
          }
        }
      }
      frame[pos] = page[i];
      fault++;
    }
    printf("%d\t", page[i]);
    for (int j = 0; j < f; j++) {
      if (frame[j] == -1) {
        printf("-\t");
      } else {
        printf("%d\t", frame[j]);
      }
    }
    if (found) {
      printf("Hit\n");
    } else {
      printf("fault\n");
    }
  }
  printf("Total page faults= %d\n", fault);
}

int main() {
  int page[100];
  int n, f;

  printf("Enter no of pages: ");
  scanf("%d", &n);

  printf("Enter page references: ");
  for (int i = 0; i < n; i++) {
    scanf("%d", &page[i]);
  }

  printf("Enter no of frames: ");
  scanf("%d", &f);

  fifo(n, page, f);
  lru(n, page, f);
  optimal(n, page, f);

  return 0;
}
