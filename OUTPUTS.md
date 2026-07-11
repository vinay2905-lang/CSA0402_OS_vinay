# Experiment Outputs

This document showcases sample inputs and the corresponding outputs for each of the 8 Operating Systems lab experiments.

---

## 1. Process Creation and ID Check (`exp1_process.c`)

### Description
Creates a child process using `fork()`. The child prints its own PID and its parent's PID. The parent prints its own PID and its child's PID.

### Sample Output
```
Before fork: My PID is 12345

--- CHILD PROCESS ---
I am the child process.
My PID (getpid()): 12346
My Parent's PID (getppid()): 12345
---------------------

--- PARENT PROCESS ---
I am the parent process.
My PID (getpid()): 12345
My Child's PID (returned by fork()): 12346
----------------------
```

---

## 2. File Copy Using System Calls (`exp2_file_copy.c`)

### Description
Copies content from a source file to a destination file using low-level UNIX system calls (`open`, `read`, `write`, and `close`).

### Sample Output
```
Enter the source file path: input.txt
Enter the destination file path: output.txt
Copying content...
File copy completed successfully!
```

---

## 3. First Come First Served Scheduling (`exp3_fcfs.c`)

### Description
Simulates FCFS CPU scheduling assuming all processes arrive at $t = 0$.

### Sample Input & Output
```
--- FCFS CPU Scheduling (Arrival Time = 0) ---
Enter the number of processes: 3
Enter burst time for process P1: 5
Enter burst time for process P2: 8
Enter burst time for process P3: 2

Process    Arrival Time    Burst Time      Waiting Time    Turnaround Time
P1         0               5               0               5              
P2         0               8               5               13             
P3         0               2               13              15             

Average Waiting Time: 6.00
Average Turnaround Time: 11.00

Gantt Chart:
 ---------- ---------------- ---- 
|    P1    |       P2       | P3 |
 ---------- ---------------- ---- 
0          5                13   15
```

---

## 4. Simple Shortest Job First Scheduling (`exp4_sjf_simple.c`)

### Description
Simulates non-preemptive SJF scheduling assuming all processes arrive at $t = 0$.

### Sample Input & Output
```
--- SJF CPU Scheduling (Arrival Time = 0) ---
Enter the number of processes: 4
Enter burst time for process P1: 6
Enter burst time for process P2: 8
Enter burst time for process P3: 7
Enter burst time for process P4: 3

Process    Arrival Time    Burst Time      Waiting Time    Turnaround Time
P4         0               3               0               3              
P1         0               6               3               9              
P3         0               7               9               16             
P2         0               8               16              24             

Average Waiting Time: 7.00
Average Turnaround Time: 13.00

Gantt Chart:
 ------ ------------ -------------- ---------------- 
|  P4  |     P1     |      P3      |       P2       |
 ------ ------------ -------------- ---------------- 
0      3            9              16               24
```

---

## 5. Simple Priority Scheduling (`exp5_priority_simple.c`)

### Description
Simulates non-preemptive Priority CPU scheduling where all processes arrive at $t = 0$. A lower priority number represents higher priority.

### Sample Input & Output
```
--- Priority CPU Scheduling (Arrival Time = 0) ---
Note: Lower priority number represents higher priority.

Enter the number of processes: 3
Enter burst time for process P1: 10
Enter priority for process P1: 2
Enter burst time for process P2: 5
Enter priority for process P2: 0
Enter burst time for process P3: 8
Enter priority for process P3: 1

Process    Arrival Time    Burst Time      Priority   Waiting Time    Turnaround Time
P2         0               5               0          0               5              
P3         0               8               1          5               13             
P1         0               10              2          13              23             

Average Waiting Time: 6.00
Average Turnaround Time: 13.67

Gantt Chart:
 ---------- ---------------- -------------------- 
|    P2    |       P3       |         P1         |
 ---------- ---------------- -------------------- 
0          5                13                   23
```

---

## 6. Preemptive Priority Scheduling (`exp6_preemptive_priority.c`)

### Description
Simulates Preemptive Priority CPU scheduling with arbitrary arrival times. Lower priority numbers represent higher priority.

### Sample Input & Output
```
--- Preemptive Priority CPU Scheduling ---
Note: Lower priority number represents higher priority.

Enter the number of processes: 3
Enter details for process P1:
  Arrival Time: 0
  Burst Time: 8
  Priority: 3
Enter details for process P2:
  Arrival Time: 1
  Burst Time: 4
  Priority: 1
Enter details for process P3:
  Arrival Time: 2
  Burst Time: 9
  Priority: 2

Scheduling execution simulation...

Process    Arrival Time    Burst Time      Priority   Completion      Waiting Time    Turnaround Time
P1         0               8               3          21              13              21             
P2         1               4               1          5               0               4              
P3         2               9               2          14              3               12             

Average Waiting Time: 5.33
Average Turnaround Time: 12.33

Gantt Chart:
 -- -------- ------------------ ----------------
|P1|   P2   |        P3        |       P1       |
 -- -------- ------------------ ----------------
0  1        5                  14               21
```

---

## 7. Non-preemptive Shortest Job First Scheduling (`exp7_sjf_non_preemptive.c`)

### Description
Simulates Non-preemptive Shortest Job First CPU scheduling with arbitrary arrival times.

### Sample Input & Output
```
--- Non-preemptive Shortest Job First (SJF) Scheduling ---

Enter the number of processes: 4
Enter details for process P1:
  Arrival Time: 0
  Burst Time: 7
Enter details for process P2:
  Arrival Time: 2
  Burst Time: 4
Enter details for process P3:
  Arrival Time: 4
  Burst Time: 1
Enter details for process P4:
  Arrival Time: 5
  Burst Time: 4

Scheduling execution simulation...

Process    Arrival Time    Burst Time      Completion      Waiting Time    Turnaround Time
P1         0               7               7               0               7              
P2         2               4               12              6               10             
P3         4               1               8               3               4              
P4         5               4               16              7               11             

Average Waiting Time: 4.00
Average Turnaround Time: 8.00

Gantt Chart:
 -------------- -- -------- -------- 
|      P1      |P3|   P2   |   P4   |
 -------------- -- -------- -------- 
0              7  8        12       16
```

---

## 8. Round Robin Scheduling (`exp8_round_robin.c`)

### Description
Simulates Round Robin CPU scheduling with arbitrary arrival times, a Time Quantum, and a ready queue.

### Sample Input & Output
```
--- Round Robin CPU Scheduling ---

Enter the number of processes: 3
Enter details for process P1:
  Arrival Time: 0
  Burst Time: 5
Enter details for process P2:
  Arrival Time: 1
  Burst Time: 3
Enter details for process P3:
  Arrival Time: 2
  Burst Time: 4
Enter Time Quantum: 2

Scheduling execution simulation...

Process    Arrival Time    Burst Time      Completion      Waiting Time    Turnaround Time
P1         0               5               12              7               12             
P2         1               3               9               5               8              
P3         2               4               11              5               9              

Average Waiting Time: 5.67
Average Turnaround Time: 9.67

Gantt Chart:
 ---- ---- ---- ---- -- ---- -- 
| P1 | P2 | P3 | P1 |P2| P3 |P1|
 ---- ---- ---- ---- -- ---- -- 
0    2    4    6    8  9    11 12
```
