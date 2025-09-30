#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <iomanip>
using namespace std;

struct Process
{
    int id, burst, arrival, waiting, turnaround;
};

bool compare(Process a, Process b)
{
    if (a.arrival == b.arrival)
        return a.burst < b.burst;
    return a.arrival < b.arrival;
}

void displayGanttChart(vector<int> procID, vector<int> completion, int startTime)
{
    int n = procID.size();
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

int main()
{
    int n;
    cout << "Enter number of processes: ";
    cin >> n;
    vector<Process> p(n);

    for (int i = 0; i < n; i++)
    {
        cout << "Enter arrival time and burst time for process " << i + 1 << ": ";
        cin >> p[i].arrival >> p[i].burst;
        p[i].id = i + 1;
    }

    sort(p.begin(), p.end(), compare);

    // After scheduling, create an array of executed process IDs and their completion times
    vector<int> procID;     // Stores process IDs in execution order
    vector<int> completion; // Stores completion times
    int time = 0;
    vector<bool> done(n, false);
    int completed = 0;

    while (completed < n)
    {
        int idx = -1, min_burst = INT_MAX;
        for (int i = 0; i < n; i++)
        {
            if (!done[i] && p[i].arrival <= time && p[i].burst < min_burst)
            {
                min_burst = p[i].burst;
                idx = i;
            }
        }
        if (idx == -1)
        {
            time++;
            continue;
        }
        procID.push_back(p[idx].id); // Add process ID to array
        time += p[idx].burst;
        completion.push_back(time); // Add completion time
        p[idx].waiting = time - p[idx].arrival - p[idx].burst;
        p[idx].turnaround = time - p[idx].arrival;
        done[idx] = true;
        completed++;
    }

    // Pass arrays to the function
    displayGanttChart(procID, completion, 0);
    cout << "\nProcess\tArrival\tBurst\tWaiting\tTurnaround\n";
    int sum_wt = 0, sum_tat = 0;

    for (auto &proc : p)

    {
        sum_wt += proc.waiting;
        sum_tat += proc.turnaround;
        cout << proc.id << "\t" << proc.arrival << "\t" << proc.burst << "\t" << proc.waiting << "\t" << proc.turnaround << endl;
    }
    cout << fixed << setprecision(2);
    cout << "Average Waiting Time: " << (float)sum_wt / n << endl;
    cout << "Average Turnaround Time: " << (float)sum_tat / n << endl;
    return 0;
}
