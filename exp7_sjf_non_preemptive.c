#include <stdio.h>
#include <limits.h>

struct Process {
    int id;
    int at;
    int bt;
    int ct;
    int tat;
    int wt;
    int completed;
};

struct GanttStep {
    int pid;
    int start_time;
    int end_time;
};

int main() {
    int n, i;
    printf("--- Non-preemptive Shortest Job First (SJF) Scheduling ---\n\n");
    printf("Enter the number of processes: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid input.\n");
        return 1;
    }

    struct Process p[n];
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
        p[i].completed = 0;
    }

    int current_time = 0;
    int completed_count = 0;
    
    struct GanttStep gantt[2 * n + 10]; // To allow idle intervals
    int g_idx = 0;

    printf("\nScheduling execution simulation...\n");

    while (completed_count < n) {
        int idx = -1;
        int min_bt = INT_MAX;

        // Find the process with shortest burst time among arrived and incomplete processes
        for (i = 0; i < n; i++) {
            if (p[i].at <= current_time && !p[i].completed) {
                if (p[i].bt < min_bt) {
                    min_bt = p[i].bt;
                    idx = i;
                } else if (p[i].bt == min_bt) {
                    // Tie-breaker 1: Earliest arrival time
                    if (p[i].at < p[idx].at) {
                        idx = i;
                    }
                    // Tie-breaker 2: Smaller ID
                    else if (p[i].at == p[idx].at && p[i].id < p[idx].id) {
                        idx = i;
                    }
                }
            }
        }

        if (idx == -1) {
            // CPU is idle. Let's record the idle step.
            if (g_idx > 0 && gantt[g_idx - 1].pid == 0) {
                gantt[g_idx - 1].end_time++;
            } else {
                gantt[g_idx].pid = 0; // IDLE
                gantt[g_idx].start_time = current_time;
                gantt[g_idx].end_time = current_time + 1;
                g_idx++;
            }
            current_time++;
        } else {
            // Run the selected process to completion (non-preemptive)
            gantt[g_idx].pid = p[idx].id;
            gantt[g_idx].start_time = current_time;
            gantt[g_idx].end_time = current_time + p[idx].bt;
            g_idx++;

            current_time += p[idx].bt;
            
            p[idx].ct = current_time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;
            p[idx].completed = 1;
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
