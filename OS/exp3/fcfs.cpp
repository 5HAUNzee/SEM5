#include <iostream>
#include <iomanip>
using namespace std;
int n;

void displayGanttChart(int *procID, int *completion, int startTime)
{
    cout << "\nGantt Chart:\n";

    cout << " ";
    for (int i = 0; i < n; i++)
    {
        cout << "-------";
    }
    cout << "\n|";

    for (int i = 0; i < n; i++)
    {
        cout << "  P" << procID[i] << "  |";
    }
    cout << "\n ";

    for (int i = 0; i < n; i++)
    {
        cout << "-------";
    }
    cout << "\n";

    cout << setw(2) << startTime;
    for (int i = 0; i < n; i++)
    {
        cout << setw(7) << completion[i];
    }
    cout << "\n";
}

void cal(int *procID, int *arrTime, int *burstTime)
{
    int *p = new int[n];
    p[0] = arrTime[0] + burstTime[0];
    int startTime = arrTime[0];

    for (int i = 1; i < n; i++)
    {
        if (arrTime[i] > p[i - 1])
        {
            p[i] = arrTime[i] + burstTime[i];
        }
        else
        {
            p[i] = p[i - 1] + burstTime[i];
        }
    }

    displayGanttChart(procID, p, startTime);

    cout << "\nTAT\t\tWT" << endl;

    int *TAT = new int[n];
    int *WT = new int[n];
    int totalWT = 0, totalTAT = 0;
    for (int i = 0; i < n; i++)
    {
        totalTAT += (p[i] - arrTime[i]);
        totalWT += (p[i] - arrTime[i] - burstTime[i]);
        TAT[i] = p[i] - arrTime[i];
        WT[i] = TAT[i] - burstTime[i];
        cout << "P" << procID[i] << ": " << TAT[i] << "\t\t" << WT[i] << endl;
    }
    cout << fixed << setprecision(2);
    cout << "Average TAT: " << (float)totalTAT / n << endl;
    cout << "Average WT: " << (float)totalWT / n << endl;
    delete[] TAT;
    delete[] WT;
    delete[] p;
}

void sortProcessesFCFS(int *procID, int *arrTime, int *burstTime)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arrTime[j] > arrTime[j + 1])
            {
                swap(arrTime[j], arrTime[j + 1]);
                swap(burstTime[j], burstTime[j + 1]);
                swap(procID[j], procID[j + 1]);
            }
        }
    }
}

int main()
{
    cout << "Enter the number of processes: ";
    cin >> n;
    int *procID = new int[n];
    int *arrTime = new int[n];
    int *burstTime = new int[n];

    cout << "Enter the arrival time and burst time: " << endl;
    for (int i = 0; i < n; i++)
    {
        procID[i] = i + 1;
        cout << "Process " << procID[i] << ": ";
        cin >> arrTime[i] >> burstTime[i];
    }

    sortProcessesFCFS(procID, arrTime, burstTime);
    cal(procID, arrTime, burstTime);

    delete[] procID;
    delete[] arrTime;
    delete[] burstTime;
    return 0;
}
