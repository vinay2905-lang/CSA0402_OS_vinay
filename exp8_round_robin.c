#include <stdio.h>

struct Process {
    int id;
    int at;
    int bt;
    int rt; // Remaining Time
    int ct; // Completion Time
    int tat; // Turnaround Time
    int wt; // Waiting Time
};

struct GanttStep {
    int pid;
    int start_time;
    int end_time;
};

// Queue helper functions
int queue[100];
int front = -1, rear = -1;

void enqueue(int val) {
    if (rear == 99) return;
    if (front == -1) front = 0;
    rear++;
    queue[rear] = val;
}

int dequeue() {
    if (front == -1 || front > rear) return -1;
    int val = queue[front];
    front++;
    return val;
}

int is_queue_empty() {
    return (front == -1 || front > rear);
}

// Function to sort processes by arrival time
void sort_by_arrival(struct Process p[], int n) {
    int i, j;
    struct Process temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (p[j].at > p[j + 1].at || 
                (p[j].at == p[j + 1].at && p[j].id > p[j + 1].id)) {
                temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}

int main() {
    int n, i, tq;
    printf("--- Round Robin CPU Scheduling ---\n\n");
    printf("Enter the number of processes: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid input.\n");
        return 1;
    }

    struct Process p[n];
    int total_bt = 0;
    for (i = 0; i < n; i++) {
        p[i].id = i + 1;
        printf("Enter details for process P%d:\n", p[i].id);
        printf("  Arrival Time: ");
        if (scanf("%d", &p[i].at) != 1 || p[i].at < 0) {
            printf("Invalid input.\n");
            return 1;
        }
        printf("  Burst Time: ");
        if (scanf("%d", &p[i].bt) != 1 || p[i].bt <= 0) {
            printf("Invalid input.\n");
            return 1;
        }
        p[i].rt = p[i].bt;
        total_bt += p[i].bt;
    }

    printf("Enter Time Quantum: ");
    if (scanf("%d", &tq) != 1 || tq <= 0) {
        printf("Invalid Time Quantum.\n");
        return 1;
    }

    // Sort by arrival time initially
    sort_by_arrival(p, n);

    int current_time = 0;
    int completed_count = 0;
    int in_queue[100] = {0}; // Track which processes have been enqueued
    
    struct GanttStep gantt[total_bt * 2 + 100];
    int g_idx = 0;

    // Enqueue the first process that arrives
    enqueue(0);
    in_queue[0] = 1;
    current_time = p[0].at;

    printf("\nScheduling execution simulation...\n");

    while (completed_count < n) {
        if (is_queue_empty()) {
            // Find the next process that has arrived
            int next_idx = -1;
            for (i = 0; i < n; i++) {
                if (p[i].rt > 0) {
                    next_idx = i;
                    break;
                }
            }
            if (next_idx != -1) {
                // Record CPU Idle time
                gantt[g_idx].pid = 0; // IDLE
                gantt[g_idx].start_time = current_time;
                gantt[g_idx].end_time = p[next_idx].at;
                g_idx++;

                current_time = p[next_idx].at;
                enqueue(next_idx);
                in_queue[next_idx] = 1;
            }
        }

        int curr_idx = dequeue();
        if (curr_idx == -1) break;

        int run_time = (p[curr_idx].rt < tq) ? p[curr_idx].rt : tq;

        // Record Gantt chart entry
        gantt[g_idx].pid = p[curr_idx].id;
        gantt[g_idx].start_time = current_time;
        gantt[g_idx].end_time = current_time + run_time;
        g_idx++;

        current_time += run_time;
        p[curr_idx].rt -= run_time;

        // Check for any newly arrived processes during this time slice
        for (i = 0; i < n; i++) {
            if (p[i].at <= current_time && p[i].rt > 0 && in_queue[i] == 0) {
                enqueue(i);
                in_queue[i] = 1;
            }
        }

        // If current process is not completed, put it back in queue
        if (p[curr_idx].rt > 0) {
            enqueue(curr_idx);
        } else {
            // Process is completed
            p[curr_idx].ct = current_time;
            p[curr_idx].tat = p[curr_idx].ct - p[curr_idx].at;
            p[curr_idx].wt = p[curr_idx].tat - p[curr_idx].bt;
            completed_count++;
        }
    }

    // Display Results Table
    float total_wt = 0, total_tat = 0;
    printf("\n%-10s %-15s %-15s %-15s %-15s %-15s\n", 
           "Process", "Arrival Time", "Burst Time", "Completion", "Waiting Time", "Turnaround Time");
    for (i = 0; i < n; i++) {
        printf("P%-9d %-15d %-15d %-15d %-15d %-15d\n", 
               p[i].id, p[i].at, p[i].bt, p[i].ct, p[i].wt, p[i].tat);
        total_wt += p[i].wt;
        total_tat += p[i].tat;
    }

    printf("\nAverage Waiting Time: %.2f\n", total_wt / n);
    printf("Average Turnaround Time: %.2f\n", total_tat / n);

    // Print Gantt Chart
    printf("\nGantt Chart:\n");
    // Top border
    printf(" ");
    for (i = 0; i < g_idx; i++) {
        int duration = gantt[i].end_time - gantt[i].start_time;
        for (int j = 0; j < duration; j++) printf("--");
        printf(" ");
    }
    printf("\n");

    // Process Names
    printf("|");
    for (i = 0; i < g_idx; i++) {
        int duration = gantt[i].end_time - gantt[i].start_time;
        for (int j = 0; j < duration - 1; j++) printf(" ");
        if (gantt[i].pid == 0) {
            printf("IDLE");
        } else {
            printf("P%d", gantt[i].pid);
        }
        for (int j = 0; j < duration - 1; j++) printf(" ");
        printf("|");
    }
    printf("\n");

    // Bottom border
    printf(" ");
    for (i = 0; i < g_idx; i++) {
        int duration = gantt[i].end_time - gantt[i].start_time;
        for (int j = 0; j < duration; j++) printf("--");
        printf(" ");
    }
    printf("\n");

    // Timeline
    printf("0");
    for (i = 0; i < g_idx; i++) {
        int duration = gantt[i].end_time - gantt[i].start_time;
        for (int j = 0; j < duration; j++) printf("  ");
        printf("%d", gantt[i].end_time);
    }
    printf("\n\n");

    return 0;
}
