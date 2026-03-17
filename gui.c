#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

HWND hInputN, hInputBT, hInputTQ, hOutput;

/* ================= OUTPUT ================= */
void setOutput(const char *text)
{
    SetWindowText(hOutput, text);
}

/* ================= FCFS ================= */
void fcfs_gui()
{
    char nStr[10], btStr[100], output[500] = "";
    GetWindowText(hInputN, nStr, 10);
    GetWindowText(hInputBT, btStr, 100);

    int n = atoi(nStr);
    int bt[20], wt[20], tat[20];

    sscanf(btStr, "%d %d %d %d %d", &bt[0], &bt[1], &bt[2], &bt[3], &bt[4]);

    wt[0] = 0;
    for(int i=1;i<n;i++)
        wt[i] = wt[i-1] + bt[i-1];

    for(int i=0;i<n;i++)
        tat[i] = wt[i] + bt[i];

    strcat(output, "P\tBT\tWT\tTAT\n");

    for(int i=0;i<n;i++)
    {
        char row[50];
        sprintf(row,"P%d\t%d\t%d\t%d\n",i+1,bt[i],wt[i],tat[i]);
        strcat(output,row);
    }

    setOutput(output);
}

/* ================= SJF ================= */
void sjf_gui()
{
    char btStr[100], output[500] = "";
    int bt[20], n = 5;

    GetWindowText(hInputBT, btStr, 100);
    sscanf(btStr,"%d %d %d %d %d",&bt[0],&bt[1],&bt[2],&bt[3],&bt[4]);

    for(int i=0;i<n;i++)
        for(int j=i+1;j<n;j++)
            if(bt[i]>bt[j])
            {
                int temp=bt[i];
                bt[i]=bt[j];
                bt[j]=temp;
            }

    strcat(output,"SJF Order:\n");
    for(int i=0;i<n;i++)
    {
        char row[20];
        sprintf(row,"%d ",bt[i]);
        strcat(output,row);
    }

    setOutput(output);
}

/* ================= ROUND ROBIN ================= */
void rr_gui()
{
    char btStr[100], tqStr[10], output[500] = "";
    int bt[20], rem[20], tat[20], wt[20]={0};
    int n=5, tq, time=0;

    GetWindowText(hInputBT, btStr, 100);
    GetWindowText(hInputTQ, tqStr, 10);

    tq = atoi(tqStr);

    sscanf(btStr,"%d %d %d %d %d",&bt[0],&bt[1],&bt[2],&bt[3],&bt[4]);

    for(int i=0;i<n;i++) rem[i]=bt[i];

    while(1)
    {
        int done=1;
        for(int i=0;i<n;i++)
        {
            if(rem[i]>0)
            {
                done=0;
                int exec=(rem[i]>tq)?tq:rem[i];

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

    strcat(output,"P\tWT\tTAT\n");
    for(int i=0;i<n;i++)
    {
        char row[50];
        sprintf(row,"P%d\t%d\t%d\n",i+1,wt[i],tat[i]);
        strcat(output,row);
    }

    setOutput(output);
}

/* ================= WINDOW ================= */

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch(msg)
    {
        case WM_CREATE:

            CreateWindow("STATIC","Processes:",
                WS_VISIBLE|WS_CHILD,20,20,80,20,hwnd,NULL,NULL,NULL);

            hInputN = CreateWindow("EDIT","5",
                WS_VISIBLE|WS_CHILD|WS_BORDER,100,20,50,20,hwnd,NULL,NULL,NULL);

            CreateWindow("STATIC","Burst Times:",
                WS_VISIBLE|WS_CHILD,20,50,100,20,hwnd,NULL,NULL,NULL);

            hInputBT = CreateWindow("EDIT","5 3 4 2 1",
                WS_VISIBLE|WS_CHILD|WS_BORDER,120,50,200,20,hwnd,NULL,NULL,NULL);

            CreateWindow("STATIC","TQ:",
                WS_VISIBLE|WS_CHILD,20,80,40,20,hwnd,NULL,NULL,NULL);

            hInputTQ = CreateWindow("EDIT","2",
                WS_VISIBLE|WS_CHILD|WS_BORDER,60,80,50,20,hwnd,NULL,NULL,NULL);

            CreateWindow("BUTTON","FCFS",WS_VISIBLE|WS_CHILD,
                20,120,80,30,hwnd,(HMENU)1,NULL,NULL);

            CreateWindow("BUTTON","SJF",WS_VISIBLE|WS_CHILD,
                110,120,80,30,hwnd,(HMENU)2,NULL,NULL);

            CreateWindow("BUTTON","RR",WS_VISIBLE|WS_CHILD,
                200,120,80,30,hwnd,(HMENU)3,NULL,NULL);

            CreateWindow("BUTTON","Shell",WS_VISIBLE|WS_CHILD,
                300,120,80,30,hwnd,(HMENU)4,NULL,NULL);

            CreateWindow("BUTTON","Processes",WS_VISIBLE|WS_CHILD,
                390,120,90,30,hwnd,(HMENU)5,NULL,NULL);

            hOutput = CreateWindow("EDIT","",
                WS_VISIBLE|WS_CHILD|WS_BORDER|ES_MULTILINE,
                20,170,460,180,hwnd,NULL,NULL,NULL);

            break;

        case WM_COMMAND:

            switch(LOWORD(wParam))
            {
                case 1: fcfs_gui(); break;
                case 2: sjf_gui(); break;
                case 3: rr_gui(); break;
                case 4: system("start cmd"); break;
                case 5: system("tasklist"); break;
            }
            break;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProc(hwnd,msg,wParam,lParam);
}

/* ================= MAIN ================= */

int WINAPI WinMain(HINSTANCE hInstance,HINSTANCE hPrevInstance,
                   LPSTR lpCmdLine,int nCmdShow)
{
    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "OS_GUI";

    RegisterClass(&wc);

    HWND hwnd = CreateWindow("OS_GUI","Advanced OS Simulator",
        WS_OVERLAPPEDWINDOW,
        100,100,520,420,
        NULL,NULL,hInstance,NULL);

    ShowWindow(hwnd,nCmdShow);

    MSG msg = {};
    while(GetMessage(&msg,NULL,0,0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}