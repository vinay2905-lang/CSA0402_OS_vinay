#include <stdio.h>
#include <limits.h>

struct Process {
    int id;
    int at;
    int bt;
    int priority;
    int rt; // Remaining Time
    int ct; // Completion Time
    int tat; // Turnaround Time
    int wt; // Waiting Time
    int completed;
};

// For Gantt chart representation
struct GanttStep {
    int pid;
    int time;
};

int main() {
    int n, i;
    printf("--- Preemptive Priority CPU Scheduling ---\n");
    printf("Note: Lower priority number represents higher priority.\n\n");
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
        printf("  Priority: ");
        if (scanf("%d", &p[i].priority) != 1) {
            printf("Invalid input.\n");
            return 1;
        }
        p[i].rt = p[i].bt;
        p[i].completed = 0;
    }

    int current_time = 0;
    int completed_count = 0;
    
    // We will record the Gantt Chart entries
    // Since max execution time is the sum of burst times, let's estimate size of Gantt steps
    int total_bt = 0;
    for (i = 0; i < n; i++) total_bt += p[i].bt;
    
    struct GanttStep gantt[total_bt + 100];
    int g_idx = 0;

    printf("\nScheduling execution simulation...\n");

    while (completed_count < n) {
        int idx = -1;
        int highest_priority = INT_MAX;

        // Find the process with highest priority among arrived and incomplete processes
        for (i = 0; i < n; i++) {
            if (p[i].at <= current_time && !p[i].completed) {
                if (p[i].priority < highest_priority) {
                    highest_priority = p[i].priority;
                    idx = i;
                } else if (p[i].priority == highest_priority) {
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
            // CPU is idle
            if (g_idx == 0 || gantt[g_idx - 1].pid != 0) {
                gantt[g_idx].pid = 0; // 0 represents IDLE
                gantt[g_idx].time = current_time;
                g_idx++;
            }
            current_time++;
        } else {
            // Record Gantt chart change
            if (g_idx == 0 || gantt[g_idx - 1].pid != p[idx].id) {
                gantt[g_idx].pid = p[idx].id;
                gantt[g_idx].time = current_time;
                g_idx++;
            }

            p[idx].rt--;
            current_time++;

            if (p[idx].rt == 0) {
                p[idx].ct = current_time;
                p[idx].tat = p[idx].ct - p[idx].at;
                p[idx].wt = p[idx].tat - p[idx].bt;
                p[idx].completed = 1;
                completed_count++;
            }
        }
    }
    // Set the final time for the Gantt chart
    gantt[g_idx].time = current_time;

    // Display Results Table
    float total_wt = 0, total_tat = 0;
    printf("\n%-10s %-15s %-15s %-10s %-15s %-15s %-15s\n", 
           "Process", "Arrival Time", "Burst Time", "Priority", "Completion", "Waiting Time", "Turnaround Time");
    for (i = 0; i < n; i++) {
        printf("P%-9d %-15d %-15d %-10d %-15d %-15d %-15d\n", 
               p[i].id, p[i].at, p[i].bt, p[i].priority, p[i].ct, p[i].wt, p[i].tat);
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
        int duration = gantt[i+1].time - gantt[i].time;
        for (int j = 0; j < duration; j++) printf("--");
        printf(" ");
    }
    printf("\n");

    // Process Names
    printf("|");
    for (i = 0; i < g_idx; i++) {
        int duration = gantt[i+1].time - gantt[i].time;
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
        int duration = gantt[i+1].time - gantt[i].time;
        for (int j = 0; j < duration; j++) printf("--");
        printf(" ");
    }
    printf("\n");

    // Timeline
    for (i = 0; i <= g_idx; i++) {
        printf("%d", gantt[i].time);
        if (i < g_idx) {
            int duration = gantt[i+1].time - gantt[i].time;
            for (int j = 0; j < duration; j++) printf("  ");
        }
    }
    printf("\n\n");

    return 0;
}
