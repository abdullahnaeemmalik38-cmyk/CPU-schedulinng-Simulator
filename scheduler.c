/* CPU Scheduling Simulator: FCFS, SJF, SRTF, Priority, Round Robin */
#include <stdio.h>
#include <stdlib.h>

#define MAX_P 20
#define MAX_V 1000
#define MAX_T 41000   /* larger than the longest possible schedule */
#define IDLE (-1)

typedef struct { int arrival, burst, priority; } Process;
typedef enum { FCFS, SJF, SRTF, PRIORITY, RR, ALGOS } Algo;
static const char *NAMES[ALGOS] = {"FCFS", "SJF (non-preemptive)", "SRTF (preemptive SJF)",
                                   "Priority (non-preemptive)", "Round Robin"};
static int timeline[MAX_T];

static int read_int(const char *prompt, int min, int max) {
    int v, c, ok;
    for (;;) {
        printf("%s", prompt);
        ok = scanf("%d", &v);
        if (ok == EOF) exit(1);
        while ((c = getchar()) != '\n' && c != EOF) { }
        if (ok == 1 && v >= min && v <= max) return v;
        printf("  Enter a number from %d to %d.\n", min, max);
    }
}

/* Lower key wins; ties go to earlier arrival, then lower index. */
static int pick(const Process p[], const int left[], int n, int now, Algo a) {
    int best = IDLE, bk = 0;
    for (int i = 0; i < n; i++) {
        if (p[i].arrival > now || left[i] == 0) continue;
        int k = a == FCFS ? p[i].arrival : a == SJF ? p[i].burst
              : a == SRTF ? left[i] : p[i].priority;
        if (best == IDLE || k < bk || (k == bk && p[i].arrival < p[best].arrival)) {
            best = i; bk = k;
        }
    }
    return best;
}

static void print_gantt(int end) {
    int start = 0;
    printf("Gantt chart:\n");
    for (int t = 1; t <= end; t++) {
        if (t < end && timeline[t] == timeline[start]) continue;
        if (timeline[start] == IDLE) printf("  [%d - %d] idle\n", start, t);
        else printf("  [%d - %d] P%d\n", start, t, timeline[start] + 1);
        start = t;
    }
}

static void simulate(const Process p[], int n, Algo a, int quantum,
                     double *avg_wt, double *avg_tat, double *avg_rt) {
    int left[MAX_P], first[MAX_P], finish[MAX_P], queued[MAX_P] = {0};
    int queue[MAX_P], head = 0, count = 0;
    int t = 0, done = 0, cur = IDLE, slice = 0;
    for (int i = 0; i < n; i++) { left[i] = p[i].burst; first[i] = -1; }

    while (done < n) {
        if (a == RR) {
            /* new arrivals join before the preempted process */
            for (;;) {
                int next = IDLE;
                for (int i = 0; i < n; i++)
                    if (!queued[i] && p[i].arrival <= t &&
                        (next == IDLE || p[i].arrival < p[next].arrival)) next = i;
                if (next == IDLE) break;
                queue[(head + count++) % MAX_P] = next;
                queued[next] = 1;
            }
            if (cur != IDLE && slice == quantum) {
                queue[(head + count++) % MAX_P] = cur;
                cur = IDLE;
            }
            if (cur == IDLE && count > 0) {
                cur = queue[head];
                head = (head + 1) % MAX_P;
                count--;
                slice = 0;
            }
        } else if (a == SRTF || cur == IDLE) {
            cur = pick(p, left, n, t, a);
        }

        timeline[t] = cur;
        if (cur != IDLE) {
            if (first[cur] < 0) first[cur] = t;
            left[cur]--;
            slice++;
            if (left[cur] == 0) { finish[cur] = t + 1; done++; cur = IDLE; }
        }
        t++;
    }

    printf("\n=== %s ===\n", NAMES[a]);
    print_gantt(t);
    printf("PID  Arrival  Burst  Priority  Finish  Turnaround  Waiting  Response\n");
    *avg_wt = *avg_tat = *avg_rt = 0;
    for (int i = 0; i < n; i++) {
        int tat = finish[i] - p[i].arrival, wt = tat - p[i].burst, rt = first[i] - p[i].arrival;
        printf("P%-3d %7d %6d %9d %7d %11d %8d %9d\n",
               i + 1, p[i].arrival, p[i].burst, p[i].priority, finish[i], tat, wt, rt);
        *avg_wt += (double)wt / n;
        *avg_tat += (double)tat / n;
        *avg_rt += (double)rt / n;
    }
    printf("Average waiting: %.2f | turnaround: %.2f | response: %.2f\n",
           *avg_wt, *avg_tat, *avg_rt);
}

int main(void) {
    Process p[MAX_P];
    double wt[ALGOS], tat[ALGOS], rt[ALGOS];
    printf("CPU Scheduling Simulator\n");
    int n = read_int("Number of processes (1-20): ", 1, MAX_P);
    for (int i = 0; i < n; i++) {
        printf("Process P%d\n", i + 1);
        p[i].arrival  = read_int("  Arrival time: ", 0, MAX_V);
        p[i].burst    = read_int("  Burst time: ", 1, MAX_V);
        p[i].priority = read_int("  Priority (lower = higher): ", 0, MAX_V);
    }
    int q = read_int("Time quantum for Round Robin: ", 1, MAX_V);

    for (int a = 0; a < ALGOS; a++)
        simulate(p, n, (Algo)a, q, &wt[a], &tat[a], &rt[a]);

    printf("\n=== Comparison ===\n%-28s %8s %11s %9s\n", "Algorithm", "Waiting", "Turnaround", "Response");
    int best = 0;
    for (int a = 0; a < ALGOS; a++) {
        printf("%-28s %8.2f %11.2f %9.2f\n", NAMES[a], wt[a], tat[a], rt[a]);
        if (wt[a] < wt[best]) best = a;
    }
    printf("Lowest average waiting time: %s\n", NAMES[best]);
    return 0;
}