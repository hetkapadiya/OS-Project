#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <tlhelp32.h>

#define MAX 10

/* ================= LOG ================= */
void log_msg(char msg[])
{
    printf("[LOG] %s\n", msg);
}

/* ================= FCFS ================= */
void fcfs()
{
    int n,i;
    int bt[20], wt[20], tat[20];

    printf("Processes: ");
    scanf("%d",&n);

    for(i=0;i<n;i++)
    {
        printf("BT P%d: ",i+1);
        scanf("%d",&bt[i]);
    }

    wt[0]=0;
    for(i=1;i<n;i++)
        wt[i]=wt[i-1]+bt[i-1];

    for(i=0;i<n;i++)
        tat[i]=wt[i]+bt[i];

    printf("\nP\tBT\tWT\tTAT\n");
    for(i=0;i<n;i++)
        printf("P%d\t%d\t%d\t%d\n",i+1,bt[i],wt[i],tat[i]);

    log_msg("FCFS executed");
}

/* ================= SJF ================= */
void sjf()
{
    int n,i,j,temp;
    int bt[20],wt[20],tat[20];

    printf("Processes: ");
    scanf("%d",&n);

    for(i=0;i<n;i++)
        scanf("%d",&bt[i]);

    for(i=0;i<n;i++)
        for(j=i+1;j<n;j++)
            if(bt[i]>bt[j])
            {
                temp=bt[i];
                bt[i]=bt[j];
                bt[j]=temp;
            }

    wt[0]=0;
    for(i=1;i<n;i++)
        wt[i]=wt[i-1]+bt[i-1];

    for(i=0;i<n;i++)
        tat[i]=wt[i]+bt[i];

    printf("\nP\tBT\tWT\tTAT\n");
    for(i=0;i<n;i++)
        printf("P%d\t%d\t%d\t%d\n",i+1,bt[i],wt[i],tat[i]);

    log_msg("SJF executed");
}

/* ================= ROUND ROBIN ================= */
void round_robin()
{
    int n,tq,i,time=0;
    int bt[20],rem[20],wt[20]={0},tat[20];

    printf("Processes: ");
    scanf("%d",&n);

    for(i=0;i<n;i++)
    {
        scanf("%d",&bt[i]);
        rem[i]=bt[i];
    }

    printf("Time Quantum: ");
    scanf("%d",&tq);

    while(1)
    {
        int done=1;
        for(i=0;i<n;i++)
        {
            if(rem[i]>0)
            {
                done=0;
                int exec=(rem[i]>tq)?tq:rem[i];

                printf("P%d running...\n",i+1);
                Sleep(300);

                time+=exec;
                rem[i]-=exec;

                if(rem[i]==0)
                {
                    tat[i]=time;
                    wt[i]=tat[i]-bt[i];
                }
            }
        }
        if(done) break;
    }

    printf("\nP\tWT\tTAT\n");
    for(i=0;i<n;i++)
        printf("P%d\t%d\t%d\n",i+1,wt[i],tat[i]);

    log_msg("Round Robin executed");
}

/* ================= REAL-TIME PROCESS ================= */
void process_manager()
{
    PROCESSENTRY32 pe;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);
    pe.dwSize = sizeof(pe);

    printf("\nPID\tProcess Name\n");

    if(Process32First(snap,&pe))
    {
        do{
            printf("%d\t%s\n",pe.th32ProcessID,pe.szExeFile);
        }while(Process32Next(snap,&pe));
    }

    CloseHandle(snap);
    log_msg("Process list displayed");
}

/* ================= REAL-TIME FCFS ================= */
void realtime_fcfs()
{
    PROCESSENTRY32 pe;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);
    pe.dwSize = sizeof(pe);

    int pid[MAX],bt[MAX],wt[MAX],tat[MAX];
    int count=0;

    if(Process32First(snap,&pe))
    {
        do{
            if(count<MAX)
            {
                pid[count]=pe.th32ProcessID;
                bt[count]=(pid[count]%10)+1;
                count++;
            }
        }while(Process32Next(snap,&pe));
    }

    wt[0]=0;
    for(int i=1;i<count;i++)
        wt[i]=wt[i-1]+bt[i-1];

    for(int i=0;i<count;i++)
        tat[i]=wt[i]+bt[i];

    printf("\nPID\tBT\tWT\tTAT\n");
    for(int i=0;i<count;i++)
        printf("%d\t%d\t%d\t%d\n",pid[i],bt[i],wt[i],tat[i]);

    CloseHandle(snap);
    log_msg("Real-time FCFS executed");
}

/* ================= MEMORY ================= */
void first_fit()
{
    int block[20],process[20],m,n,i,j;

    printf("Blocks: "); scanf("%d",&m);
    for(i=0;i<m;i++) scanf("%d",&block[i]);

    printf("Processes: "); scanf("%d",&n);
    for(i=0;i<n;i++) scanf("%d",&process[i]);

    for(i=0;i<n;i++)
    {
        for(j=0;j<m;j++)
        {
            if(block[j]>=process[i])
            {
                printf("P%d -> Block %d\n",i+1,j+1);
                block[j]-=process[i];
                break;
            }
        }
    }

    log_msg("Memory allocated using First Fit");
}

/* ================= IPC ================= */
void ipc()
{
    int buffer;

    printf("Producer producing...\n");
    buffer = 100;

    printf("Consumer consuming: %d\n",buffer);

    log_msg("IPC simulation done");
}

/* ================= FILE SYSTEM ================= */
void file_system()
{
    int ch;
    char name[50];

    printf("1.Create\n2.Delete\n");
    scanf("%d",&ch);

    if(ch==1)
    {
        scanf("%s",name);
        FILE *f=fopen(name,"w");
        fclose(f);
        printf("File created\n");
    }
    else if(ch==2)
    {
        scanf("%s",name);
        remove(name);
        printf("File deleted\n");
    }

    log_msg("File system operation performed");
}

/* ================= SHELL ================= */
void shell()
{
    char cmd[50];

    while(1)
    {
        printf("\nos> ");
        scanf("%s",cmd);

        if(strcmp(cmd,"fcfs")==0) fcfs();
        else if(strcmp(cmd,"sjf")==0) sjf();
        else if(strcmp(cmd,"rr")==0) round_robin();
        else if(strcmp(cmd,"ps")==0) process_manager();
        else if(strcmp(cmd,"exit")==0) break;
        else printf("Unknown command\n");
    }

    log_msg("Shell exited");
}

/* ================= MAIN ================= */
int main()
{
    int ch;

    while(1)
    {
        printf("\n===== OS LAB SIMULATOR =====\n");
        printf("1.Shell\n2.Process Manager\n3.Scheduling\n4.Memory\n5.IPC\n6.File System\n7.Real-Time FCFS\n8.Exit\n");

        scanf("%d",&ch);

        switch(ch)
        {
            case 1: shell(); break;
            case 2: process_manager(); break;
            case 3:
                printf("1.FCFS 2.SJF 3.RR\n");
                int c; scanf("%d",&c);
                if(c==1) fcfs();
                else if(c==2) sjf();
                else if(c==3) round_robin();
                break;
            case 4: first_fit(); break;
            case 5: ipc(); break;
            case 6: file_system(); break;
            case 7: realtime_fcfs(); break;
            case 8: exit(0);
            default: printf("Invalid\n");
        }
    }
}