#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <tlhelp32.h>

#define MAX 10;

/* ================= LOG ================= */
void log_msg(char msg[])
{
    printf("[LOG] %s\n", msg);
}

/* ================= FCFS ================= */
void fcfs()
{
    int n,i,bt[20],wt[20],tat[20];
    float total_w=0,total_t=0;

    printf("Enter number of processes: ");
    scanf("%d",&n);

    for(i=0;i<n;i++)
    {
        printf("Burst time P%d: ",i+1);
        scanf("%d",&bt[i]);
    }

    wt[0]=0;
    for(i=1;i<n;i++)
        wt[i]=wt[i-1]+bt[i-1];

    for(i=0;i<n;i++)
        tat[i]=wt[i]+bt[i];

    printf("\nP\tBT\tWT\tTAT\n");
    for(i=0;i<n;i++)
    {
        printf("P%d\t%d\t%d\t%d\n",i+1,bt[i],wt[i],tat[i]);
        total_w+=wt[i];
        total_t+=tat[i];
    }

    printf("Avg WT = %.2f\nAvg TAT = %.2f\n",total_w/n,total_t/n);
    log_msg("FCFS executed");
}

/* ================= SJF ================= */
void sjf()
{
    int n,i,j,temp,bt[20],wt[20],tat[20];

    printf("Enter number of processes: ");
    scanf("%d",&n);

    for(i=0;i<n;i++)
    {
        printf("Burst time P%d: ",i+1);
        scanf("%d",&bt[i]);
    }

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

    printf("Enter number of processes: ");
    scanf("%d",&n);

    for(i=0;i<n;i++)
    {
        printf("Burst time P%d: ",i+1);
        scanf("%d",&bt[i]);
        rem[i]=bt[i];
    }

    printf("Enter Time Quantum: ");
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

/* ================= MEMORY (FIRST FIT) ================= */
void first_fit()
{
    int block[20],process[20],m,n,i,j;

    printf("Enter number of memory blocks: ");
    scanf("%d",&m);

    for(i=0;i<m;i++)
    {
        printf("Block %d size: ",i+1);
        scanf("%d",&block[i]);
    }

    printf("Enter number of processes: ");
    scanf("%d",&n);

    for(i=0;i<n;i++)
    {
        printf("Process %d size: ",i+1);
        scanf("%d",&process[i]);
    }

    for(i=0;i<n;i++)
    {
        int allocated=0;

        for(j=0;j<m;j++)
        {
            if(block[j]>=process[i])
            {
                printf("P%d -> Block %d\n",i+1,j+1);
                block[j]-=process[i];
                allocated=1;
                break;
            }
        }

        if(!allocated)
            printf("P%d cannot be allocated\n",i+1);
    }

    log_msg("Memory allocated using First Fit");
}

/* ================= IPC ================= */
void ipc()
{
    int buffer;

    printf("Producer producing...\n");
    buffer=100;

    printf("Consumer consuming: %d\n",buffer);

    log_msg("IPC simulation executed");
}

/* ================= FILE SYSTEM ================= */
void file_system()
{
    int ch;
    char name[50];

    printf("\n1.Create File\n2.Delete File\n3.List Files\n");
    scanf("%d",&ch);

    if(ch==1)
    {
        printf("Enter file name: ");
        scanf("%s",name);
        FILE *f=fopen(name,"w");
        fclose(f);
        printf("File created\n");
    }
    else if(ch==2)
    {
        printf("Enter file name: ");
        scanf("%s",name);
        remove(name);
        printf("File deleted\n");
    }
    else if(ch==3)
    {
        system("dir");
    }

    log_msg("File system operation completed");
}

/* ================= PROCESS MANAGER ================= */
void process_manager()
{
    system("tasklist");
    log_msg("Displayed running processes");
}

/* ================= SHELL ================= */
void shell()
{
    char cmd[100];

    while(1)
    {
        printf("os> ");
        scanf("%s",cmd);

        if(strcmp(cmd,"exit")==0)
            break;

        system(cmd);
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
        printf("1. Shell\n");
        printf("2. Process Manager\n");
        printf("3. Scheduling\n");
        printf("4. Memory Management\n");
        printf("5. IPC Module\n");
        printf("6. File System\n");
        printf("7. Exit\n");

        printf("Enter choice: ");
        scanf("%d",&ch);

        switch(ch)
        {
            case 1: shell(); break;
            case 2: process_manager(); break;

            case 3:
                printf("\n1.FCFS\n2.SJF\n3.Round Robin\n");
                int c; scanf("%d",&c);
                if(c==1) fcfs();
                else if(c==2) sjf();
                else if(c==3) round_robin();
                break;

            case 4: first_fit(); break;
            case 5: ipc(); break;
            case 6: file_system(); break;
            case 7: exit(0);

            default: printf("Invalid choice\n");
        }
    }
}