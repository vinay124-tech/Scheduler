# CPU Scheduling Algorithms in C

## 📌 Overview
This project implements a simple **CPU Task Scheduler** in **C**, demonstrating three commonly used scheduling algorithms used in operating systems and real-time systems:

1. Round Robin (RR)  
2. Priority Scheduling  
3. Earliest Deadline First (EDF)

The program simulates how a CPU schedules multiple tasks and prints the execution timeline for each scheduling policy.

---

## ⚙️ Features
- Supports up to **10 tasks**
- Each task contains:
  - Task name
  - Burst time
  - Remaining execution time
  - Priority
  - Deadline
- Implements three scheduling algorithms
- Displays clear time-based execution output
- Simple, readable, and beginner-friendly code

---

## 🧠 Scheduling Algorithms

### 1️⃣ Round Robin Scheduling
- Uses **time slicing** (time quantum = 1 unit)
- Each task gets equal CPU time in cyclic order
- Prevents starvation and ensures fairness
- Suitable for time-sharing systems

### 2️⃣ Priority Scheduling
- Tasks are scheduled based on priority
- **Lower priority number = higher priority**
- Non-preemptive implementation
- Commonly used in batch systems

### 3️⃣ Earliest Deadline First (EDF)
- Real-time scheduling algorithm
- Task with the **earliest deadline** executes first
- Widely used in real-time and embedded systems

---

## 🗂️ Task Structure
Each task is represented using the following structure:

```c
typedef struct {
    char name[10];
    int burst_time;
    int remaining_time;
    int priority;
    int deadline;
} Task;
