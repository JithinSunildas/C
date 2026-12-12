#include <stdio.h>
#include <stdlib.h>

void fcfs(int n, int req[], int head) {
  int i, seek = 0, current_head = head;

  for (i = 0; i < n; i++) {
    seek += abs(current_head - req[i]);
    current_head = req[i];
  }
  printf("FCFS Total Seek Time = %d\n", seek);
}

void sstf(int n, int req[], int head) {
  int i, j, index = 0;
  int visited[100] = {0};
  int local_req[100];
  int seek = 0, min, diff, current_head = head;

  for (i = 0; i < n; i++)
    local_req[i] = req[i];

  for (i = 0; i < n; i++) {
    min = 10000;
    for (j = 0; j < n; j++) {
      if (visited[j] == 0) {
        diff = abs(current_head - local_req[j]);
        if (diff < min) {
          min = diff;
          index = j;
        }
      }
    }
    seek += min;
    current_head = local_req[index];
    visited[index] = 1;
  }
  printf("SSTF Total Seek Time = %d\n", seek);
}

void scan(int n, int req[], int head, int size) {
  int i, j, temp, seek = 0, current_head = head;
  int local_req[100];

  for (i = 0; i < n; i++)
    local_req[i] = req[i];

  for (i = 0; i < n - 1; i++) {
    for (j = i + 1; j < n; j++) {
      if (local_req[i] > local_req[j]) {
        temp = local_req[i];
        local_req[i] = local_req[j];
        local_req[j] = temp;
      }
    }
  }

  for (i = 0; i < n; i++) {
    if (current_head < local_req[i])
      break;
  }

  for (j = i; j < n; j++) {
    seek += abs(current_head - local_req[j]);
    current_head = local_req[j];
  }

  seek += abs(current_head - (size - 1));
  current_head = size - 1;

  for (j = i - 1; j >= 0; j--) {
    seek += abs(current_head - local_req[j]);
    current_head = local_req[j];
  }

  printf("SCAN Total Seek Time = %d\n", seek);
}

void cscan(int n, int req[], int head, int size) {
  int i, j, temp, seek = 0, current_head = head;
  int local_req[100];

  for (i = 0; i < n; i++)
    local_req[i] = req[i];

  for (i = 0; i < n - 1; i++) {
    for (j = i + 1; j < n; j++) {
      if (local_req[i] > local_req[j]) {
        temp = local_req[i];
        local_req[i] = local_req[j];
        local_req[j] = temp;
      }
    }
  }

  for (i = 0; i < n; i++) {
    if (current_head < local_req[i])
      break;
  }

  for (j = i; j < n; j++) {
    seek += abs(current_head - local_req[j]);
    current_head = local_req[j];
  }

  seek += abs(current_head - (size - 1));
  current_head = 0;
  seek += (size - 1);

  for (j = 0; j < i; j++) {
    seek += abs(current_head - local_req[j]);
    current_head = local_req[j];
  }

  printf("CSCAN Total Seek Time = %d\n", seek);
}

void look(int n, int req[], int head) {
  int i, j, temp, seek = 0, current_head = head;
  int local_req[100];

  for (i = 0; i < n; i++)
    local_req[i] = req[i];

  for (i = 0; i < n - 1; i++) {
    for (j = i + 1; j < n; j++) {
      if (local_req[i] > local_req[j]) {
        temp = local_req[i];
        local_req[i] = local_req[j];
        local_req[j] = temp;
      }
    }
  }

  for (i = 0; i < n; i++) {
    if (current_head < local_req[i])
      break;
  }

  for (j = i; j < n; j++) {
    seek += abs(current_head - local_req[j]);
    current_head = local_req[j];
  }

  for (j = i - 1; j >= 0; j--) {
    seek += abs(current_head - local_req[j]);
    current_head = local_req[j];
  }

  printf("LOOK Total Seek Time = %d\n", seek);
}

void clook(int n, int req[], int head) {
  int i, j, temp, seek = 0, current_head = head;
  int local_req[100];

  for (i = 0; i < n; i++)
    local_req[i] = req[i];

  for (i = 0; i < n - 1; i++) {
    for (j = i + 1; j < n; j++) {
      if (local_req[i] > local_req[j]) {
        temp = local_req[i];
        local_req[i] = local_req[j];
        local_req[j] = temp;
      }
    }
  }

  for (i = 0; i < n; i++) {
    if (current_head < local_req[i])
      break;
  }

  for (j = i; j < n; j++) {
    seek += abs(current_head - local_req[j]);
    current_head = local_req[j];
  }

  seek += abs(current_head - local_req[0]);
  current_head = local_req[0];

  for (j = 0; j < i; j++) {
    seek += abs(current_head - local_req[j]);
    current_head = local_req[j];
  }

  printf("CLOOK Total Seek Time = %d\n", seek);
}

int main() {
  int n, head, size, i;
  int req[100];

  printf("Enter number of requests: ");
  scanf("%d", &n);

  printf("Enter request sequence:\n");
  for (i = 0; i < n; i++)
    scanf("%d", &req[i]);

  printf("Enter initial head position: ");
  scanf("%d", &head);

  printf("Enter disk size: ");
  scanf("%d", &size);
  printf("\n");

  fcfs(n, req, head);
  sstf(n, req, head);
  scan(n, req, head, size);
  cscan(n, req, head, size);
  look(n, req, head);
  clook(n, req, head);

  return 0;
}
