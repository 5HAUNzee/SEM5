#include <iostream>
#include <iomanip>
#include <vector>
#include <climits>

using namespace std;

struct Process
{
    int pid;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int completion_time;
    int turnaround_time;
    int waiting_time;
};

int main()
{
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> p(n);
    for (int i = 0; i < n; i++)
    {
        p[i].pid = i + 1;
        cout << "Enter arrival time for process " << p[i].pid << ": ";
        cin >> p[i].arrival_time;
        cout << "Enter burst time for process " << p[i].pid << ": ";
        cin >> p[i].burst_time;
        p[i].remaining_time = p[i].burst_time;
    }

    int time = 0, completed = 0;
    double total_wt = 0, total_tat = 0;

    vector<int> gc_proc, gc_start, gc_end;
    int current = -1;

    while (completed < n)
    {
        int idx = -1, min_rt = INT_MAX;

        for (int i = 0; i < n; i++)
        {
            if (p[i].arrival_time <= time && p[i].remaining_time > 0)
            {
                if (p[i].remaining_time < min_rt)
                {
                    min_rt = p[i].remaining_time;
                    idx = i;
                }
            }
        }

        if (idx == -1)
        {
            time++;
            continue;
        }

        if (idx != current)
        {
            gc_proc.push_back(p[idx].pid);
            gc_start.push_back(time);
            if (!gc_end.empty())
                gc_end.back() = time;
            gc_end.push_back(0);
            current = idx;
        }

        p[idx].remaining_time--;
        time++;

        if (p[idx].remaining_time == 0)
        {
            p[idx].completion_time = time;
            p[idx].turnaround_time = time - p[idx].arrival_time;
            p[idx].waiting_time = p[idx].turnaround_time - p[idx].burst_time;
            total_wt += p[idx].waiting_time;
            total_tat += p[idx].turnaround_time;
            completed++;
        }
    }
    gc_end.back() = time;

    cout << "\nGantt Chart:\n";

    for (size_t i = 0; i < gc_proc.size(); i++)
    {
        for (int j = 0; j < (gc_end[i] - gc_start[i]) * 2; j++)
            cout << "-";
        cout << "-";
    }
    cout << "\n|";

    for (size_t i = 0; i < gc_proc.size(); i++)
    {
        int width = (gc_end[i] - gc_start[i]) * 2 - 1;
        int left = width / 2;
        for (int k = 0; k < left; k++)
            cout << " ";
        cout << "P" << gc_proc[i];
        for (int k = left + 1; k < width; k++)
            cout << " ";
        cout << "|";
    }
    cout << "\n";

    for (size_t i = 0; i < gc_proc.size(); i++)
    {
        for (int j = 0; j < (gc_end[i] - gc_start[i]) * 2; j++)
            cout << "-";
        cout << "-";
    }
    cout << "\n";

    cout << gc_start[0];
    for (size_t i = 0; i < gc_proc.size(); i++)
    {
        int spaces = (gc_end[i] - gc_start[i]) * 2;
        cout << setw(spaces + 1) << gc_end[i];
    }
    cout << "\n\n";

    cout << "PID\tAT\tBT\tWT\tTAT\tCT\n";
    for (int i = 0; i < n; i++)
    {
        cout << p[i].pid << '\t'
             << p[i].arrival_time << '\t'
             << p[i].burst_time << '\t'
             << p[i].waiting_time << '\t'
             << p[i].turnaround_time << '\t'
             << p[i].completion_time << '\n';
    }

    cout << fixed << setprecision(2);
    cout << "\nAverage Waiting Time: " << total_wt / n << '\n';
    cout << "Average Turnaround Time: " << total_tat / n << '\n';

    return 0;
}