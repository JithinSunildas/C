// (C) Deepak Ravi

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "q.h"

// Remember the state transition diagram?
typedef enum state_t state_t;
enum state_t { NEW, READY, RUNNING, WAITING, EXITED };

// What should we track for each process?
typedef struct pcb_t pcb_t;
struct pcb_t {
  int pid;           // An ID
  int arrival_time;  // When did it first arrived?
  int burst_time;    // Total time to execute
  int prio;          // Priority - only used for priority scheduling

  state_t state;       // Which state am I in?
  int remaining_time;  // Remaining time needed

  // stats
  int firstrun_time;
  int completion_time;
};

// FIFO: Just select the first element from the ready queue
int schedule_fifo(q_t* ready) {
  if (q_empty(ready)) {
    return -1;
  }
  return q_deq(ready);
}

// Shortest time: Select the one with shortest remaining_time
int schedule_shortestremainingtime(q_t* ready, pcb_t pcb[], int n) {
  if (q_empty(ready)) {
    return -1;
  }
  int shortest = 0;
  for (int i = 1; i < ready->size; i++) {
    if (pcb[ready->data[i]].remaining_time <
        pcb[ready->data[shortest]].remaining_time) {
      shortest = i;
    }
  }
  return q_remove_index(ready, shortest);
}

// Priority: Select the one with highest prio
// Note: 0 = highest,        100: lowest
int schedule_highestprio(q_t* ready, pcb_t pcb[], int n) {
  if (q_empty(ready)) {
    return -1;
  }
  int highest = 0;
  printf("\t\t\tNew prio: %d : %d\n", ready->data[highest],
         pcb[ready->data[highest]].prio);
  for (int i = 1; i < ready->size; i++) {
    if (pcb[ready->data[i]].prio < pcb[ready->data[highest]].prio) {
      highest = i;
      printf("\t\t\tNew prio: %d : %d\n", ready->data[highest],
             pcb[ready->data[highest]].prio);
    }
  }
  return q_remove_index(ready, highest);
}

int read_int(const char* name) {
  int ret = 0;
  printf("%s?\n", name);
  scanf("%d", &ret);
  return ret;
}

void print_output(const pcb_t pcb[], int n);

// Which policy to run
typedef enum policy_t policy_t;
enum policy_t { FIFO, SHORTEST_TIME, PRIO, MAX_POLICY };

typedef struct trace_t trace_t;
struct trace_t {
  int time;
  int pid;
  state_t from;
  state_t to;
};
int traces_size = 0;
trace_t traces[1000];

void trace(int time, int pid, state_t from, state_t to) {
  traces[traces_size].time = time;
  traces[traces_size].pid = pid;
  traces[traces_size].from = from;
  traces[traces_size].to = to;
  traces_size++;
}
void trace_print();

int main(int argc, char* argv[]) {

  if(argc != 4){
    fprintf(stderr, "Usage: %s <policy:0=FIFO/1=shortest/2=prio> <preempt:0=off/1=on> <quanta>\n", argv[0]);
    return 1;
  }
  const policy_t policy = atoi(argv[1]);
  const bool preempt = atoi(argv[2]);
  const int QUANTA = atoi(argv[3]);  // Quanta for priority scheduling

  const bool PREEMPT_QUANTA = policy == FIFO && preempt;
  const bool PREEMPT_ARRIVED = policy != FIFO && preempt;

  // Read each input
  int n = read_int("N");  // Number of process
  pcb_t pcb[MAX_ITEMS];   // processes
  for (int i = 0; i < n; i++) {
    pcb[i].pid = i;
    pcb[i].arrival_time = read_int("arrival time");
    pcb[i].burst_time = read_int("time needed to execute");
    pcb[i].prio = read_int("prio(used only for prio)");
    pcb[i].state = NEW;
    pcb[i].remaining_time = pcb[i].burst_time;
    pcb[i].firstrun_time = -1;
    pcb[i].completion_time = -1;
  }
  int remaining_quanta = 0;  // Remaining quanta for prio scheduling
  int current = -1;
  q_t ready;  // A ready queue
  q_init(&ready, n);

  printf("policy: %d, preempt: %d, QUANTA: %d, pq: %d, pa: %d\n", policy, preempt, QUANTA, PREEMPT_QUANTA, PREEMPT_ARRIVED);
  printf("N:%d\n", n);
  for (int i = 0; i < n; i++) {
    printf("pid:%d,at:%d,bt:%d,p:%d,s:%d,t:%d,ft:%d,ct:%d\n",pcb[i].pid,pcb[i].arrival_time,pcb[i].burst_time, pcb[i].prio,pcb[i].state
           ,pcb[i].remaining_time, pcb[i].firstrun_time, pcb[i].completion_time);

  }
  printf("rq:%d,c:%d\n",remaining_quanta, current);



  for (int time = 0;; time++) {
    //                                             nonrunning?
    //                                        ------------------------\
    //                                       /  1. schedule            \
    //                                      /   2. reset quanta        \
    //                                      /   3. context switch       \
    //                                      /                           v
    //   NEW --arrived?---------------> READY RUNNING--done?-----> EXITED
    //         1. enq                       ^                            /
    //         2. genevent hadarrived        \                          /
    //                                        -------------------------/
    //                                           quantaexpired?/preempt
    //                                           anotherarrived?/preempt
    //
    //
    //
    //    NEW--arrived/push_back->READY
    //
    //    RUNNING--exited?-->EXITED
    //           --quantaxexpired?/preempt&push_back--->READY
    //           --anotherarrived?/preempt&push_front-->READY
    //
    //    READY--nonerunning?/schedule,resetquanta,contextswitch-->RUNNING
    //
    //

    // Step 1:  NEW: If event: any new arrived, add it to ready queue
    //
    //   NEW --arrived?---------------> READY
    //         1. push_back
    //         2. genevent hadarrived

    bool event_another_arrived = false;
    for (int i = 0; i < n; i++) {
      if (pcb[i].arrival_time == time) {
        printf("%d:\t\t\t %d to READY\n", time, pcb[i].pid);
        trace(time, pcb[i].pid, NEW, READY);
        pcb[i].state = READY;
        q_enq(&ready, pcb[i].pid);
        if (PREEMPT_ARRIVED) {
          event_another_arrived = true;
        }
      }
    }

    // Step 2: RUNNING: Check if the current is done
    //
    //    RUNNING--exited?-->EXITED
    //           --quantaxexpired?/preempt&push_back--->READY
    //           --anotherarrived?/preempt&push_front-->READY

    if (current != -1) {
      printf("%d:\t\t\t %d is RUNNING \n", time, current);
      pcb[current].remaining_time--;
      remaining_quanta--;

      if (pcb[current].remaining_time == 0) {
        //    RUNNING--exited?-->EXITED
        printf("%d:\t\t\t %d to EXITED\n", time, current);
        trace(time, current, RUNNING, EXITED);
        pcb[current].state = EXITED;
        pcb[current].completion_time = time;
        current = -1;
      } else if (PREEMPT_QUANTA && remaining_quanta == 0) {
        //    RUNNING--quantaxexpired?/preempt&push_back--->READY
        printf("%d:\t\t\t %d to READY as QUANTA_EXPIRED. Re-ENQ\n", time,
               current);
        trace(time, current, RUNNING, READY);
        pcb[current].state = READY;
        q_enq(&ready, current);
        current = -1;
      } else if (PREEMPT_ARRIVED && event_another_arrived) {
        //    RUNNING--anotherarrived?/preempt&push_front-->READY
        // q_print("\t\t\t qqq:", &ready);
        printf("%d:\t\t\t %d to READY as ANOTHER_ARRIVED\n", time, current);
        trace(time, current, RUNNING, READY);
        pcb[current].state = READY;
        q_push_front(&ready, current);  // add to front
        current = -1;
      }
    }

    // Step 3: break the loop if no more to execute
    {
      bool allexited = true;
      for (int i = 0; i < n; i++) {
        if (pcb[i].state != EXITED) {
          allexited = false;
        }
      }
      if (allexited == true) {
        break;
      }
    }

    // Step 4: Ask sched to pick one
    //
    //    READY--nonerunning?/schedule,resetquanta,contextswitch-->RUNNING
    //
    if (current == -1) {
      q_print("\t\t\treadyqueue:", &ready);
      switch (policy) {
        case SHORTEST_TIME:
          current = schedule_shortestremainingtime(&ready, pcb, n);
          break;
        case PRIO:
          current = schedule_highestprio(&ready, pcb, n);
          break;
        default:
          current = schedule_fifo(&ready);
          break;
      }

      if (current == -1) {
        continue;
      }

      printf("%d:---\t\t\t %d to RUNNING\n", time, current);
      trace(time, current, READY, RUNNING);
      remaining_quanta = QUANTA;
      pcb[current].state = RUNNING;
      if (pcb[current].firstrun_time == -1) {
        pcb[current].firstrun_time = time;
      }
    }
  }

  print_output(pcb, n);
  trace_print();

  return 0;
}

void print_output(const pcb_t pcb[], int n) {
  float sum_wait_time = 0;
  float sum_response_time = 0;
  float sum_turnaround_time = 0;

  assert(n > 0);
  for (int i = 0; i < n; i++) {
    printf("%d: AT:%d  BT:%d CT:%d FRT:%d TAT:%d WT:%d RT:%d\n", i,
           pcb[i].arrival_time, pcb[i].burst_time, pcb[i].completion_time,
           pcb[i].firstrun_time, pcb[i].completion_time - pcb[i].arrival_time,
           pcb[i].completion_time - pcb[i].arrival_time - pcb[i].burst_time,
           pcb[i].firstrun_time - pcb[i].arrival_time);

    sum_turnaround_time += pcb[i].completion_time - pcb[i].arrival_time;
    sum_response_time += pcb[i].firstrun_time - pcb[i].arrival_time;
    sum_wait_time +=
        pcb[i].completion_time - pcb[i].arrival_time - pcb[i].burst_time;
  }

  printf("Avg TAT: %f  Avg RT: %f   Avg WT: %f\n", sum_wait_time / n,
         sum_response_time / n, sum_turnaround_time / n);
}

char statechar(int last_state) {
  switch (last_state) {
    default:
      return '?';
    case NEW:
      return ' ';
    case READY:
      return '.';
    case RUNNING:
      return 'o';
    case EXITED:
      return ' ';
  }
}

void trace_print() {
  int max_time = 0;
  int max_pid = 0;
  for (int i = 0; i < traces_size; i++) {
    if (traces[i].time > max_time) {
      max_time = traces[i].time;
    }
    if (traces[i].pid > max_pid) {
      max_pid = traces[i].pid;
    }
  }
  int n = max_pid + 1;

  printf("\n\n");
  for (int pid = 0; pid < n; pid++) {
    state_t last_state = NEW;
    printf("\n      |   ");
    printf("\n P%02d  |   ", pid);
    for (int time = 0; time < max_time; time++) {
      int eventcount = 0;
      state_t next_state = last_state;
      for (int i = 0; i < traces_size; i++) {
        if (traces[i].pid == pid && traces[i].time == time) {
          assert(next_state == traces[i].from);
          eventcount++;
          next_state = traces[i].to;
        }
      }

      printf("%c%c%c", statechar(last_state),
             eventcount == 0 ? statechar(last_state) : '|',
             statechar(next_state));
      last_state = next_state;
    }
  }
  printf("\n      |   ");
  printf("\n      |   ");
  printf("\n      +---");
  for (int time = 0; time < max_time; time++) {
    printf("%c%c%c", '-', '-', '-');
  }
  printf("\n          ");
  printf("\n          ");
  for (int time = 0; time <= max_time; time++) {
    printf("%02d ", time);
  }
  printf("\n\n");
}
