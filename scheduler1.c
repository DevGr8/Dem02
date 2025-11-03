#include <stdio.h>
#include <stdlib.h>

// Defines the structure for a process
typedef struct {
    int id;
    int arrival_time;
    int burst_time;
    int completion_time;
    int waiting_time;
    int turnaround_time;
    int completed;
} Process;

// Function to read process details from the user
void read_processes(Process *processes, int n) {
    for (int i = 0; i < n; i++) {
        printf("Enter arrival time and burst time for process %d: ", i + 1);
        scanf("%d %d", &processes[i].arrival_time, &processes[i].burst_time);
        processes[i].id = i + 1;
        processes[i].completion_time = 0;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].completed = 0;
    }
}

// First-Come, First-Served (FCFS) scheduling algorithm
void fcfs(Process *processes, int n) {
    // Sort processes based on arrival time using a simple bubble sort
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (processes[j].arrival_time > processes[j + 1].arrival_time) {
                Process temp = processes[j];
                processes[j] = processes[j + 1];
                processes[j + 1] = temp;
            }
        }
    }

    int current_time = 0;
    printf("\nFCFS Gantt Chart:\n");
    printf("---------------------\n");

    for (int i = 0; i < n; i++) {
        Process *p = &processes[i];
        
        // Handle idle time if the current time is less than the process arrival time
        if (current_time < p->arrival_time) {
            printf("Idle from %d to %d\n", current_time, p->arrival_time);
            current_time = p->arrival_time;
        }
        
        int start = current_time;
        int end = start + p->burst_time;
        printf("P%d from %d to %d\n", p->id, start, end);
        
        // Calculate metrics for the completed process
        p->completion_time = end;
        p->turnaround_time = end - p->arrival_time;
        p->waiting_time = p->turnaround_time - p->burst_time;
        current_time = end;
    }

    // Print the results table for FCFS
    printf("\nFCFS Results:\n");
    printf("Process\tArrival\tBurst\tCompletion\tWaiting\tTurnaround\n");
    for (int i = 0; i < n; i++) {
        Process *p = &processes[i];
        printf("%d\t%d\t%d\t%d\t\t%d\t%d\n", p->id, p->arrival_time,
               p->burst_time, p->completion_time, p->waiting_time, p->turnaround_time);
    }
}

// Shortest Job First (SJF) Non-Preemptive scheduling algorithm
void sjf(Process *processes, int n) {
    int current_time = 0;
    int completed_count = 0;
    
    printf("\nSJF Gantt Chart:\n");
    printf("---------------------\n");

    // Reset completed flags for all processes before starting
    for (int i = 0; i < n; i++) {
        processes[i].completed = 0;
    }

    while (completed_count < n) {
        int selected_idx = -1;
        int shortest_burst = -1;

        // Find the process with the shortest burst time that has arrived and is not completed
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival_time <= current_time && !processes[i].completed) {
                if (shortest_burst == -1 || processes[i].burst_time < shortest_burst) {
                    shortest_burst = processes[i].burst_time;
                    selected_idx = i;
                }
            }
        }

        if (selected_idx == -1) {
            // If no process is available, CPU is idle, advance time
            current_time++;
        } else {
            Process *selected = &processes[selected_idx];
            int start = current_time;
            int end = start + selected->burst_time;
            printf("P%d from %d to %d\n", selected->id, start, end);

            // Calculate metrics for the completed process
            selected->completion_time = end;
            selected->turnaround_time = end - selected->arrival_time;
            selected->waiting_time = selected->turnaround_time - selected->burst_time;
            selected->completed = 1;
            current_time = end;
            completed_count++;
        }
    }

    // Print the results table for SJF
    printf("\nSJF Results:\n");
    printf("Process\tArrival\tBurst\tCompletion\tWaiting\tTurnaround\n");
    for (int i = 0; i < n; i++) {
        Process *p = &processes[i];
        printf("%d\t%d\t%d\t%d\t\t%d\t%d\n", p->id, p->arrival_time,
               p->burst_time, p->completion_time, p->waiting_time, p->turnaround_time);
    }
}

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);
    
    if (n <= 0) {
        printf("Number of processes must be positive.\n");
        return 1;
    }

    // Allocate memory dynamically for the process arrays
    Process *processes = (Process *)malloc(n * sizeof(Process));
    Process *fcfs_processes = (Process *)malloc(n * sizeof(Process));
    Process *sjf_processes = (Process *)malloc(n * sizeof(Process));

    if (!processes || !fcfs_processes || !sjf_processes) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    read_processes(processes, n);

    // Copy the original processes for each algorithm to use,
    // as the algorithms modify the data.
    for (int i = 0; i < n; i++) {
        fcfs_processes[i] = processes[i];
        sjf_processes[i] = processes[i];
    }

    fcfs(fcfs_processes, n);
    sjf(sjf_processes, n);

    // Free the dynamically allocated memory
    free(processes);
    free(fcfs_processes);
    free(sjf_processes);

    return 0;
}

