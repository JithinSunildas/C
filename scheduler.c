#include <stdio.h>

#define SIZE 5

typedef struct {
  int id;
  int at, bt, st, ct, tt, wt, rt, prio, completed;
} Proc;

void swap(Proc *q, int i, int j) {
  Proc cp = q[i];
  q[i] = q[j];
  q[j] = cp;
}

void init(Proc *q) {
  for (int i = 0; i < SIZE; i++) {
    q[i].rt = q[i].bt;
    q[i].completed = 0;
    q[i].st = 0;
    q[i].ct = 0;
    q[i].tt = 0;
    q[i].wt = 0;
  }
}

void read(Proc *q) {
  for (int i = 0; i < SIZE; i++) {
    q[i].id = i + 1;
    printf("P%d - AT, BT, Prio: ", q[i].id);
    scanf("%d%d%d", &q[i].at, &q[i].bt, &q[i].prio);
  }
}

void show(Proc *q, char *name) {
  float avg_wt = 0, avg_tt = 0;
  printf("\n--- %s ---\nID\tAT\tBT\tCT\tTT\tWT\n", name);
  for (int i = 0; i < SIZE; i++) {
    printf("P%d\t%d\t%d\t%d\t%d\t%d\n", q[i].id, q[i].at, q[i].bt, q[i].ct,
           q[i].tt, q[i].wt);
    avg_wt += q[i].wt;
    avg_tt += q[i].tt;
  }
  printf("Avg WT: %.2f, Avg TT: %.2f\n", avg_wt / SIZE, avg_tt / SIZE);
}

void fcfs(Proc *q) {
  for (int i = 0; i < SIZE - 1; i++)
    for (int j = 0; j < SIZE - i - 1; j++)
      if (q[j].at > q[j + 1].at)
        swap(q, j, j + 1);

  int timer = 0;
  for (int i = 0; i < SIZE; i++) {
    if (timer < q[i].at)
      timer = q[i].at;
    q[i].ct = timer + q[i].bt;
    q[i].tt = q[i].ct - q[i].at;
    q[i].wt = q[i].tt - q[i].bt;
    timer = q[i].ct;
  }
}

void sjf(Proc *q) {
  for (int i = 0; i < SIZE - 1; i++)
    for (int j = 0; j < SIZE - i - 1; j++)
      if (q[j].at > q[j + 1].at)
        swap(q, j, j + 1);

  int timer = 0;
  for (int i = 0; i < SIZE; i++) {
    if (timer < q[i].at)
      timer = q[i].at;
    int min_idx = i;
    for (int j = i + 1; j < SIZE; j++)
      if (q[j].at <= timer && q[j].bt < q[min_idx].bt)
        min_idx = j;
    swap(q, i, min_idx);
    q[i].ct = timer + q[i].bt;
    q[i].tt = q[i].ct - q[i].at;
    q[i].wt = q[i].tt - q[i].bt;
    timer = q[i].ct;
  }
}

void prio(Proc *q) {
  for (int i = 0; i < SIZE - 1; i++) {
    for (int j = 0; j < SIZE - i - 1; j++) {
      if (q[j].at > q[j + 1].at)
        swap(q, j, j + 1);
    }
  }

  int timer = 0;
  for (int i = 0; i < SIZE; i++) {
    if (timer < q[i].at)
      timer = q[i].at;

    int best_prio_idx = i;
    for (int j = i + 1; j < SIZE; j++) {
      if (q[j].at <= timer) {
        if (q[j].prio < q[best_prio_idx].prio) {
          best_prio_idx = j;
        } else if (q[j].prio == q[best_prio_idx].prio &&
                   q[j].bt < q[best_prio_idx].bt) {
          best_prio_idx = j;
        }
      }
    }
    swap(q, i, best_prio_idx);

    q[i].st = timer;
    q[i].ct = q[i].st + q[i].bt;
    q[i].tt = q[i].ct - q[i].at;
    q[i].wt = q[i].tt - q[i].bt;
    timer = q[i].ct;
  }
}
void srtf(Proc *q) {
  int completed = 0, timer = 0;
  while (completed < SIZE) {
    int idx = -1, min_rt = 1e9;
    for (int i = 0; i < SIZE; i++)
      if (q[i].at <= timer && !q[i].completed && q[i].rt < min_rt) {
        min_rt = q[i].rt;
        idx = i;
      }
    if (idx != -1) {
      q[idx].rt--;
      timer++;
      if (q[idx].rt == 0) {
        q[idx].ct = timer;
        q[idx].tt = q[idx].ct - q[idx].at;
        q[idx].wt = q[idx].tt - q[idx].bt;
        q[idx].completed = 1;
        completed++;
      }
    } else
      timer++;
  }
}

void rr(Proc *q) {
  int tq = 2, timer = 0, completed = 0;
  while (completed < SIZE) {
    int done_something = 0;
    for (int i = 0; i < SIZE; i++) {
      if (q[i].at <= timer && !q[i].completed) {
        done_something = 1;
        int step = (q[i].rt > tq) ? tq : q[i].rt;
        q[i].rt -= step;
        timer += step;
        if (q[i].rt == 0) {
          q[i].ct = timer;
          q[i].tt = q[i].ct - q[i].at;
          q[i].wt = q[i].tt - q[i].bt;
          q[i].completed = 1;
          completed++;
        }
      }
    }
    if (!done_something)
      timer++;
  }
}

int main() {
  Proc q[SIZE];
  read(q);

  init(q);
  fcfs(q);
  show(q, "FCFS");
  init(q);
  sjf(q);
  show(q, "SJF");
  init(q);
  srtf(q);
  show(q, "SRTF");
  init(q);
  prio(q);
  show(q, "Priority");
  init(q);
  rr(q);
  show(q, "Round Robin");

  return 0;
}
