#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <tlhelp32.h>

#define MAX 10

HANDLE hConsole;

/* ================= COLOR ================= */
void setColor(int color)
{
    SetConsoleTextAttribute(hConsole, color);
}

/* ================= GANTT STEP ================= */
void print_gantt_step(int order[], int time[], int n, int isPID)
{
    setColor(14);
    printf("\nGantt Chart (Step-by-Step):\n\n");

    printf(" ");
    for (int i = 0; i < n; i++)
        printf("--------");
    printf("-\n|");

    for (int i = 0; i < n; i++)
    {
        setColor(11);
        if (isPID)
            printf(" %d |", order[i]);
        else
            printf(" P%d |", order[i]);

        setColor(14);
        Sleep(300);
    }

    printf("\n ");
    for (int i = 0; i < n; i++)
        printf("--------");
    printf("-\n");

    printf("0");
    for (int i = 0; i < n; i++)
    {
        printf("    %d", time[i]);
        Sleep(200);
    }

    printf("\n");
    setColor(7);
}

/* ================= GLOBAL ================= */
float fcfs_avg = 0, sjf_avg = 0, rr_avg = 0;
float r_fcfs_avg = 0, r_sjf_avg = 0, r_rr_avg = 0;

/* ================= FETCH ================= */
int fetch_processes(int pid[], int bt[])
{
    PROCESSENTRY32 pe;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    pe.dwSize = sizeof(pe);

    int count = 0;

    if (Process32First(snap, &pe))
    {
        do
        {
            if (count < MAX)
            {
                pid[count] = pe.th32ProcessID;
                bt[count] = (pid[count] % 10) + 1;
                count++;
            }
        } while (Process32Next(snap, &pe));
    }

    CloseHandle(snap);
    return count;
}

/* ================= FCFS ================= */
void fcfs()
{
    int n, bt[20], wt[20], tat[20], order[20], time[20];
    float total = 0;

    printf("Processes: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        printf("BT P%d: ", i + 1);
        scanf("%d", &bt[i]);
        order[i] = i + 1;
    }

    wt[0] = 0;

    for (int i = 0; i < n; i++)
    {
        if (i > 0)
            wt[i] = wt[i - 1] + bt[i - 1];

        tat[i] = wt[i] + bt[i];
        time[i] = tat[i];

        setColor(10);
        printf("\nExecuting P%d...\n", order[i]);
        setColor(7);

        printf("WT=%d TAT=%d\n", wt[i], tat[i]);

        Sleep(600);
        total += wt[i];
    }

    fcfs_avg = total / n;

    print_gantt_step(order, time, n, 0);

    setColor(10);
    printf("Avg WT = %.2f\n", fcfs_avg);
    setColor(7);
}

/* ================= SJF ================= */
void sjf()
{
    int n, bt[20], wt[20], tat[20], order[20], time[20];
    float total = 0;

    printf("Processes: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        printf("BT P%d: ", i + 1);
        scanf("%d", &bt[i]);
        order[i] = i + 1;
    }

    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (bt[i] > bt[j])
            {
                int t = bt[i];
                bt[i] = bt[j];
                bt[j] = t;
                t = order[i];
                order[i] = order[j];
                order[j] = t;
            }

    wt[0] = 0;

    for (int i = 0; i < n; i++)
    {
        if (i > 0)
            wt[i] = wt[i - 1] + bt[i - 1];

        tat[i] = wt[i] + bt[i];
        time[i] = tat[i];

        setColor(10);
        printf("\nExecuting P%d (Shortest Job)...\n", order[i]);
        setColor(7);

        printf("WT=%d TAT=%d\n", wt[i], tat[i]);

        Sleep(600);
        total += wt[i];
    }

    sjf_avg = total / n;

    print_gantt_step(order, time, n, 0);

    setColor(10);
    printf("Avg WT = %.2f\n", sjf_avg);
    setColor(7);
}

/* ================= ROUND ROBIN ================= */
void round_robin()
{
    int n, tq, bt[20], rem[20], wt[20] = {0}, tat[20];
    int order[100], time[100], idx = 0, time_now = 0;
    float total = 0;

    printf("Processes: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        printf("BT P%d: ", i + 1);
        scanf("%d", &bt[i]);
        rem[i] = bt[i];
    }

    printf("Time Quantum: ");
    scanf("%d", &tq);

    while (1)
    {
        int done = 1;

        for (int i = 0; i < n; i++)
        {
            if (rem[i] > 0)
            {
                done = 0;

                int exec = (rem[i] > tq) ? tq : rem[i];

                setColor(10);
                printf("\nRunning P%d for %d units\n", i + 1, exec);
                setColor(7);

                Sleep(500);

                time_now += exec;
                rem[i] -= exec;

                order[idx] = i + 1;
                time[idx] = time_now;
                idx++;

                if (rem[i] == 0)
                {
                    tat[i] = time_now;
                    wt[i] = tat[i] - bt[i];

                    printf("P%d finished | WT=%d TAT=%d\n", i + 1, wt[i], tat[i]);

                    total += wt[i];
                }
            }
        }

        if (done)
            break;
    }

    rr_avg = total / n;

    print_gantt_step(order, time, idx, 0);

    setColor(10);
    printf("Avg WT = %.2f\n", rr_avg);
    setColor(7);
}

/* ================= REAL FCFS ================= */
void realtime_fcfs()
{
    int pid[MAX], bt[MAX], wt[MAX], tat[MAX];
    int order[50], time[50];
    int n = fetch_processes(pid, bt);
    float total = 0;

    wt[0] = 0;

    for (int i = 0; i < n; i++)
    {
        if (i > 0)
            wt[i] = wt[i - 1] + bt[i - 1];

        tat[i] = wt[i] + bt[i];
        time[i] = tat[i];
        order[i] = pid[i];

        setColor(10);
        printf("\nExecuting PID %d...\n", pid[i]);
        setColor(7);

        printf("BT=%d WT=%d TAT=%d\n", bt[i], wt[i], tat[i]);

        Sleep(600);
        total += wt[i];
    }

    r_fcfs_avg = total / n;

    print_gantt_step(order, time, n, 1);

    setColor(13);
    printf("Real FCFS Avg WT = %.2f\n", r_fcfs_avg);
    setColor(7);
}

/* ================= REAL SJF ================= */
void realtime_sjf()
{
    int pid[MAX], bt[MAX], wt[MAX], tat[MAX];
    int order[50], time[50];
    int n = fetch_processes(pid, bt);
    float total = 0;

    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (bt[i] > bt[j])
            {
                int t = bt[i];
                bt[i] = bt[j];
                bt[j] = t;
                t = pid[i];
                pid[i] = pid[j];
                pid[j] = t;
            }

    wt[0] = 0;

    for (int i = 0; i < n; i++)
    {
        if (i > 0)
            wt[i] = wt[i - 1] + bt[i - 1];

        tat[i] = wt[i] + bt[i];
        time[i] = tat[i];
        order[i] = pid[i];

        setColor(10);
        printf("\nExecuting PID %d (Shortest Job)...\n", pid[i]);
        setColor(7);

        printf("BT=%d WT=%d TAT=%d\n", bt[i], wt[i], tat[i]);

        Sleep(600);
        total += wt[i];
    }

    r_sjf_avg = total / n;

    print_gantt_step(order, time, n, 1);

    setColor(13);
    printf("Real SJF Avg WT = %.2f\n", r_sjf_avg);
    setColor(7);
}

/* ================= REAL RR ================= */
void realtime_rr()
{
    int pid[MAX], bt[MAX], rem[MAX], wt[MAX] = {0}, tat[MAX];
    int order[200], time_arr[200];
    int n = fetch_processes(pid, bt);

    int tq = 2, time = 0, idx = 0;
    float total = 0;

    for (int i = 0; i < n; i++)
        rem[i] = bt[i];

    while (1)
    {
        int done = 1;

        for (int i = 0; i < n; i++)
        {
            if (rem[i] > 0)
            {
                done = 0;

                int exec = (rem[i] > tq) ? tq : rem[i];

                setColor(10);
                printf("\nRunning PID %d for %d units\n", pid[i], exec);
                setColor(7);

                Sleep(500);

                time += exec;
                rem[i] -= exec;

                order[idx] = pid[i];
                time_arr[idx] = time;
                idx++;

                if (rem[i] == 0)
                {
                    tat[i] = time;
                    wt[i] = tat[i] - bt[i];

                    printf("PID %d finished | WT=%d TAT=%d\n", pid[i], wt[i], tat[i]);

                    total += wt[i];
                }
            }
        }

        if (done)
            break;
    }

    r_rr_avg = total / n;

    print_gantt_step(order, time_arr, idx, 1);

    setColor(13);
    printf("Real RR Avg WT = %.2f\n", r_rr_avg);
    setColor(7);
}

/* ================= COMPARE ================= */
void compare()
{
    setColor(14);
    printf("\n--- Manual ---\nFCFS=%.2f SJF=%.2f RR=%.2f\n",
           fcfs_avg, sjf_avg, rr_avg);

    printf("\n--- Real-Time ---\nFCFS=%.2f SJF=%.2f RR=%.2f\n",
           r_fcfs_avg, r_sjf_avg, r_rr_avg);
    setColor(7);
}

/* ================= OTHER ================= */
void shell()
{
    char cmd[100];
    while (1)
    {
        printf("os> ");
        scanf("%s", cmd);
        if (strcmp(cmd, "exit") == 0)
            break;
        system(cmd);
    }
}

void process_manager() { system("tasklist"); }
void first_fit()
{
    int mem[5] = {100, 500, 200, 300, 600};
    int process[5], n;

    setColor(14);
    printf("\n===== MEMORY MANAGEMENT (FIRST FIT) =====\n");
    setColor(7);

    printf("\n===== BLOCKS =====\n");
    for(int i = 0 ; i < 5 ; i++){
        printf("[%d]", mem[i]);
    }

    printf("\nEnter number of processes: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        printf("Memory required for P%d: ", i + 1);
        scanf("%d", &process[i]);
    }

    for (int i = 0; i < n; i++)
    {
        int allocated = 0;

        for (int j = 0; j < 5; j++)
        {
            if (mem[j] >= process[i])
            {
                setColor(10);
                printf("P%d allocated to block %d\n", i + 1, j + 1);
                setColor(7);

                mem[j] -= process[i];
                allocated = 1;
                Sleep(400);
                break;
            }
        }

        if (!allocated)
        {
            setColor(12);
            printf("P%d NOT allocated\n", i + 1);
            setColor(7);
        }
    }

    printf("\nRemaining Memory:\n");
    for (int i = 0; i < 5; i++)
        printf("Block %d: %d\n", i + 1, mem[i]);
}
void disk_fcfs()
{
    int n, req[20], head, total = 0;

    setColor(14);
    printf("\n===== DISK SCHEDULING (FCFS) =====\n");
    setColor(7);

    printf("Enter number of requests: ");
    scanf("%d", &n);

    printf("Enter requests:\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &req[i]);

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("\nSeek Sequence:\n");

    for (int i = 0; i < n; i++)
    {
        printf("%d -> ", head);

        int seek = abs(req[i] - head);
        total += seek;

        setColor(10);
        printf("%d (Seek=%d)\n", req[i], seek);
        setColor(7);

        head = req[i];
        Sleep(400);
    }

    printf("\nTotal Seek Time = %d\n", total);
}
void ipc()
{
    char msg[100];

    setColor(14);
    printf("\n===== IPC (MESSAGE PASSING) =====\n");
    setColor(7);

    printf("Enter message from Process 1: ");
    scanf(" %[^\n]", msg);

    setColor(11);
    printf("\nSending message...\n");
    Sleep(500);

    setColor(10);
    printf("Process 2 received: %s\n", msg);
    setColor(7);
}
void file_system() { system("dir"); }

/* ================= MAIN ================= */
int main()
{
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    int ch;

    while (1)
    {
        setColor(11);
        printf("\n===== OS SIMULATOR =====\n");
        setColor(7);

        printf("\n1. Shell");
        printf("\n2. Process");
        printf("\n3. Scheduling");
        printf("\n4. Memory");
        printf("\n5. Disk");
        printf("\n6. IPC");
        printf("\n7. File");
        printf("\n8. Compare");
        printf("\n9. Exit\n\n");

        scanf("%d", &ch);

        switch (ch)
        {
        case 1:
            shell();
            break;
        case 2:
            process_manager();
            break;

        case 3:
        {
            int c;
            printf("1.FCFS 2.SJF 3.RR 4.R-FCFS 5.R-SJF 6.R-RR\n");
            scanf("%d", &c);

            if (c == 1)
                fcfs();
            else if (c == 2)
                sjf();
            else if (c == 3)
                round_robin();
            else if (c == 4)
                realtime_fcfs();
            else if (c == 5)
                realtime_sjf();
            else if (c == 6)
                realtime_rr();
            break;
        }

        case 4:
            first_fit();
            break;
        case 5:
            disk_fcfs();
            break;
        case 6:
            ipc();
            break;
        case 7:
            file_system();
            break;
        case 8:
            compare();
            break;
        case 9:
            exit(0);
        }
    }
}