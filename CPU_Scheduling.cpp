#include <stdio.h>
#include <stdlib.h>

// Structure to represent a process
struct Process {
    int id;
    int arrival_time;
    int burst_time;
    int priority;
    int waiting_time;
    int completion_time;
};

// Global variables
struct Process *processes = NULL;
int n = 0;

//  GANTT CHART FUNCTION
void displayGanttChart() {
    printf("\nGantt Chart:\n|");
    for (int i = 0; i < n; i++) {
        printf(" P%d |", processes[i].id);
    }
    printf("\n0");
    for (int i = 0; i < n; i++) {
        printf("   %d", processes[i].completion_time);
    }
    printf("\n");
}

// Function to input processes
void enterProcesses() {
    if (processes != NULL) free(processes);

    printf("\nEnter number of processes: ");
    scanf("%d", &n);

    processes = (struct Process*)malloc(n * sizeof(struct Process));
    for (int i = 0; i < n; i++) {
        processes[i].id = i + 1;
        printf("Process %d Arrival Time: ", i+1);
        scanf("%d", &processes[i].arrival_time);
        printf("Process %d Burst Time: ", i+1);
        scanf("%d", &processes[i].burst_time);
        processes[i].priority = -1; // default
    }
}

// FCFS Scheduling
void fcfs() {
    for (int i = 0; i < n-1; i++)
        for (int j = 0; j < n-i-1; j++)
            if (processes[j].arrival_time > processes[j+1].arrival_time) {
                struct Process temp = processes[j];
                processes[j] = processes[j+1];
                processes[j+1] = temp;
            }

    int currentTime = 0;
    for (int i = 0; i < n; i++) {
        if (currentTime < processes[i].arrival_time)
            currentTime = processes[i].arrival_time;
        processes[i].waiting_time = currentTime - processes[i].arrival_time;
        currentTime += processes[i].burst_time;
        processes[i].completion_time = currentTime;
    }
}

// SJF Scheduling (Non-preemptive)
void sjf() {
    int completed = 0, currentTime = 0;
    int done[100] = {0};
    while (completed < n) {
        int idx = -1, minBurst = 100000;
        for (int i = 0; i < n; i++) {
        if (!done[i] && processes[i].arrival_time <= currentTime && processes[i].burst_time < minBurst) {
        minBurst = processes[i].burst_time;
        idx = i;
            }
        }
        if (idx == -1) { currentTime++; continue; }
        processes[idx].waiting_time = currentTime - processes[idx].arrival_time;
        currentTime += processes[idx].burst_time;
        processes[idx].completion_time = currentTime;
        done[idx] = 1;
        completed++;
    }
}

// Priority Scheduling (Non-preemptive)
void priorityScheduling() {
    for (int i = 0; i < n; i++) {
        if (processes[i].priority == -1) {
            printf("Enter priority for Process %d: ", processes[i].id);
            scanf("%d", &processes[i].priority);
        }
    }

    int completed = 0, currentTime = 0;
    int done[100] = {0};
    while (completed < n) {
        int idx = -1, bestPr = 100000;
        for (int i = 0; i < n; i++) {
            if (!done[i] && processes[i].arrival_time <= currentTime && processes[i].priority < bestPr) {
                bestPr = processes[i].priority;
                idx = i;
            }
        }
        if (idx == -1) { currentTime++; continue; }
        processes[idx].waiting_time = currentTime - processes[idx].arrival_time;
        currentTime += processes[idx].burst_time;
        processes[idx].completion_time = currentTime;
        done[idx] = 1;
        completed++;
    }
}

// Round Robin Scheduling
void roundRobin() {
    int time_quantum;
    printf("Enter Time Quantum: ");
    scanf("%d", &time_quantum);

    int remaining[100];
    for (int i = 0; i < n; i++) {
        remaining[i] = processes[i].burst_time;
        processes[i].completion_time = 0;
        processes[i].waiting_time = 0;
    }

    int completed = 0, currentTime = 0;
    while (completed < n) {
        int doneFlag = 1;
        for (int i = 0; i < n; i++) {
        if (remaining[i] > 0 && processes[i].arrival_time <= currentTime) {
        doneFlag = 0;
        if (remaining[i] > time_quantum) {
        currentTime += time_quantum;
        remaining[i] -= time_quantum;
   } else {
    currentTime += remaining[i];
    processes[i].completion_time = currentTime;
    processes[i].waiting_time = currentTime - processes[i].arrival_time - processes[i].burst_time;
    remaining[i] = 0;
                    completed++;
                }
            }
        }
        if (doneFlag) currentTime++;
    }
}

// Display only Average Waiting Time
void displayAvgWaitingTime() {
    float total = 0;
    for (int i = 0; i < n; i++) total += processes[i].waiting_time;
    printf("Average Waiting Time: %.2f\n", total/n);
}

//  MAIN
int main() {
    int choice;
    enterProcesses();

    while (1) {
        printf("\nSelect Algorithm:\n");
        printf("1. FCFS\n2. SJF\n3. Round Robin\n4. Priority Scheduling\n5. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: fcfs(); break;
            case 2: sjf(); break;
            case 3: roundRobin(); break;
            case 4: priorityScheduling(); break;
            case 5: exit(0);
            default: printf("Invalid Choice!\n"); continue;
        }

        displayGanttChart();
        displayAvgWaitingTime();
    }

    return 0;
}
