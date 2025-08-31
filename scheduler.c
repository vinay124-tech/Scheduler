#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 10
#define TIME_SLICE 1   // For Round-Robin 

// ---------------------- Task Structure ----------------------
typedef struct {
    char name[10];
    int burst_time;    // The time needed for execution
    int remaining_time;
    int priority;
    int deadline;
} Task;

Task tasks[MAX_TASKS];
int task_count = 0;

// ---------------------- Utility ----------------------
void addTask(char *name, int burst_time, int priority, int deadline) {
    if (task_count >= MAX_TASKS) {
        printf("Task list full!\n");
        return;
    }
    strcpy(tasks[task_count].name, name);
    tasks[task_count].burst_time = burst_time;
    tasks[task_count].remaining_time = burst_time;
    tasks[task_count].priority = priority;
    tasks[task_count].deadline = deadline;
    task_count++;
}

// ---------------------- Round Robin ----------------------
void roundRobin() {
    printf("\n--- Round Robin Scheduling ---\n");
    int time = 0;
    int done;

    do {
        done = 1;
        for (int i = 0; i < task_count; i++) {
            if (tasks[i].remaining_time > 0) {
                done = 0;
                int exec_time = (tasks[i].remaining_time > TIME_SLICE) ? TIME_SLICE : tasks[i].remaining_time;
                printf("Time %d -> %d: %s running\n", time, time + exec_time, tasks[i].name);
                tasks[i].remaining_time -= exec_time;
                time += exec_time;
            }
        }
    } while (!done);
}

// ---------------------- Priority Scheduling ----------------------
void priorityScheduling() {
    printf("\n--- Priority Scheduling ---\n");
    int time = 0;

    // Simple selection sort by priority
    for (int i = 0; i < task_count - 1; i++) {
        for (int j = i + 1; j < task_count; j++) {
            if (tasks[i].priority > tasks[j].priority) {
                Task tmp = tasks[i];
                tasks[i] = tasks[j];
                tasks[j] = tmp;
            }
        }
    }

    for (int i = 0; i < task_count; i++) {
        printf("Time %d -> %d: %s running (Priority %d)\n", 
               time, time + tasks[i].burst_time, tasks[i].name, tasks[i].priority);
        time += tasks[i].burst_time;
    }
}

// ---------------------- Earliest Deadline First ----------------------
void earliestDeadlineFirst() {
    printf("\n--- Earliest Deadline First (EDF) Scheduling ---\n");
    int time = 0;

    // Sort by deadline
    for (int i = 0; i < task_count - 1; i++) {
        for (int j = i + 1; j < task_count; j++) {
            if (tasks[i].deadline > tasks[j].deadline) {
                Task tmp = tasks[i];
                tasks[i] = tasks[j];
                tasks[j] = tmp;
            }
        }
    }

    for (int i = 0; i < task_count; i++) {
        printf("Time %d -> %d: %s running (Deadline %d)\n",
               time, time + tasks[i].burst_time, tasks[i].name, tasks[i].deadline);
        time += tasks[i].burst_time;
    }
}

// ---------------------- Main ----------------------
int main() {
    // Example Tasks
    addTask("TaskA", 3, 2, 7);
    addTask("TaskB", 5, 1, 4);
    addTask("TaskC", 2, 3, 9);

    // Making copies of tasks for each algorithm (since remaining_time changes)
    Task backup[MAX_TASKS];
    memcpy(backup, tasks, sizeof(tasks));

    roundRobin();

    memcpy(tasks, backup, sizeof(tasks));
    priorityScheduling();

    memcpy(tasks, backup, sizeof(tasks));
    earliestDeadlineFirst();

    return 0;
}
