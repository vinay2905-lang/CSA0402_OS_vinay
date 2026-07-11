#include <stdio.h>

void print_gantt_chart(int n, int bt[]) {
    int i, j;
    printf("\nGantt Chart:\n");
    
    // Top bar
    printf(" ");
    for (i = 0; i < n; i++) {
        for (j = 0; j < bt[i]; j++) printf("--");
        printf(" ");
    }
    printf("\n");

    // Process IDs
    printf("|");
    for (i = 0; i < n; i++) {
        for (j = 0; j < bt[i] - 1; j++) printf(" ");
        printf("P%d", i + 1);
        for (j = 0; j < bt[i] - 1; j++) printf(" ");
        printf("|");
    }
    printf("\n");

    // Bottom bar
    printf(" ");
    for (i = 0; i < n; i++) {
        for (j = 0; j < bt[i]; j++) printf("--");
        printf(" ");
    }
    printf("\n");

    // Time timeline
    int current_time = 0;
    printf("0");
    for (i = 0; i < n; i++) {
        for (j = 0; j < bt[i]; j++) printf("  ");
        current_time += bt[i];
        printf("%d", current_time);
    }
    printf("\n\n");
}

int main() {
    int n, i;
    printf("--- FCFS CPU Scheduling (Arrival Time = 0) ---\n");
    printf("Enter the number of processes: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid input.\n");
        return 1;
    }

    int bt[n], wt[n], tat[n], ct[n];
    float total_wt = 0, total_tat = 0;

    for (i = 0; i < n; i++) {
        printf("Enter burst time for process P%d: ", i + 1);
        if (scanf("%d", &bt[i]) != 1 || bt[i] <= 0) {
            printf("Invalid input.\n");
            return 1;
        }
    }

    // Calculating metrics
    ct[0] = bt[0];
    tat[0] = ct[0];
    wt[0] = 0;

    for (i = 1; i < n; i++) {
        ct[i] = ct[i - 1] + bt[i];
        tat[i] = ct[i]; // AT = 0, so TAT = CT
        wt[i] = tat[i] - bt[i];
    }

    // Print table
    printf("\n%-10s %-15s %-15s %-15s %-15s\n", "Process", "Arrival Time", "Burst Time", "Waiting Time", "Turnaround Time");
    for (i = 0; i < n; i++) {
        printf("P%-9d %-15d %-15d %-15d %-15d\n", i + 1, 0, bt[i], wt[i], tat[i]);
        total_wt += wt[i];
        total_tat += tat[i];
    }

    printf("\nAverage Waiting Time: %.2f\n", total_wt / n);
    printf("Average Turnaround Time: %.2f\n", total_tat / n);

    print_gantt_chart(n, bt);

    return 0;
}
