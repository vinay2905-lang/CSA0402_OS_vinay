#include <stdio.h>

struct Process {
    int id;
    int bt;
    int priority;
    int wt;
    int tat;
    int ct;
};

void sort_by_priority(struct Process p[], int n) {
    int i, j;
    struct Process temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            // Sort by priority (ascending order: lower integer -> higher priority)
            // If priorities are equal, maintain FCFS order by process ID
            if (p[j].priority > p[j + 1].priority || 
                (p[j].priority == p[j + 1].priority && p[j].id > p[j + 1].id)) {
                temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}

void print_gantt_chart(struct Process p[], int n) {
    int i, j;
    printf("\nGantt Chart:\n");
    
    // Top bar
    printf(" ");
    for (i = 0; i < n; i++) {
        for (j = 0; j < p[i].bt; j++) printf("--");
        printf(" ");
    }
    printf("\n");

    // Process IDs
    printf("|");
    for (i = 0; i < n; i++) {
        for (j = 0; j < p[i].bt - 1; j++) printf(" ");
        printf("P%d", p[i].id);
        for (j = 0; j < p[i].bt - 1; j++) printf(" ");
        printf("|");
    }
    printf("\n");

    // Bottom bar
    printf(" ");
    for (i = 0; i < n; i++) {
        for (j = 0; j < p[i].bt; j++) printf("--");
        printf(" ");
    }
    printf("\n");

    // Time timeline
    int current_time = 0;
    printf("0");
    for (i = 0; i < n; i++) {
        for (j = 0; j < p[i].bt; j++) printf("  ");
        current_time += p[i].bt;
        printf("%d", current_time);
    }
    printf("\n\n");
}

int main() {
    int n, i;
    printf("--- Priority CPU Scheduling (Arrival Time = 0) ---\n");
    printf("Note: Lower priority number represents higher priority.\n\n");
    printf("Enter the number of processes: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid input.\n");
        return 1;
    }

    struct Process p[n];
    float total_wt = 0, total_tat = 0;

    for (i = 0; i < n; i++) {
        p[i].id = i + 1;
        printf("Enter burst time for process P%d: ", p[i].id);
        if (scanf("%d", &p[i].bt) != 1 || p[i].bt <= 0) {
            printf("Invalid input.\n");
            return 1;
        }
        printf("Enter priority for process P%d: ", p[i].id);
        if (scanf("%d", &p[i].priority) != 1) {
            printf("Invalid input.\n");
            return 1;
        }
    }

    // Sort by priority (Priority criteria)
    sort_by_priority(p, n);

    // Calculate metrics
    p[0].ct = p[0].bt;
    p[0].tat = p[0].ct;
    p[0].wt = 0;

    for (i = 1; i < n; i++) {
        p[i].ct = p[i - 1].ct + p[i].bt;
        p[i].tat = p[i].ct; // AT = 0, so TAT = CT
        p[i].wt = p[i].tat - p[i].bt;
    }

    // Print table
    printf("\n%-10s %-15s %-15s %-10s %-15s %-15s\n", "Process", "Arrival Time", "Burst Time", "Priority", "Waiting Time", "Turnaround Time");
    for (i = 0; i < n; i++) {
        printf("P%-9d %-15d %-15d %-10d %-15d %-15d\n", p[i].id, 0, p[i].bt, p[i].priority, p[i].wt, p[i].tat);
        total_wt += p[i].wt;
        total_tat += p[i].tat;
    }

    printf("\nAverage Waiting Time: %.2f\n", total_wt / n);
    printf("Average Turnaround Time: %.2f\n", total_tat / n);

    print_gantt_chart(p, n);

    return 0;
}
