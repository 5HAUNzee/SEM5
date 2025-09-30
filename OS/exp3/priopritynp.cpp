#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <iomanip>
using namespace std;

struct Process
{
    int id, burst, arrival, priority, waiting, turnaround;
};

void displayGanttChart(const vector<int> &procID, const vector<int> &completion, int startTime)
{
    int n = procID.size();
    cout << "\nGantt Chart:\n";
    cout << " ";
    for (int i = 0; i < n; i++)
        cout << "-------";
    cout << "\n|";
    for (int i = 0; i < n; i++)
        cout << "  P" << procID[i] << "  |";
    cout << "\n ";
    for (int i = 0; i < n; i++)
        cout << "-------";
    cout << "\n";
    cout << setw(2) << startTime;
    for (int i = 0; i < n; i++)
        cout << setw(7) << completion[i];
    cout << "\n";
}
bool compare(Process a, Process b)
{
    if (a.arrival == b.arrival)
        return a.priority < b.priority; // Lesser number = higher priority
    return a.arrival < b.arrival;
}

int main()
{
    int n;
    cout << "Enter number of processes: ";
    cin >> n;
    vector<Process> p(n);

    for (int i = 0; i < n; i++)
    {
        cout << "Enter arrival time, burst time, and priority for process " << i + 1 << ": ";
        cin >> p[i].arrival >> p[i].burst >> p[i].priority;
        p[i].id = i + 1;
    }

    int time = 0, completed = 0;
    vector<bool> done(n, false);
    vector<int> order;
    vector<int> completion;

    while (completed < n)
    {
        int idx = -1, min_priority = INT_MAX;
        for (int i = 0; i < n; i++)
        {
            if (!done[i] && p[i].arrival <= time)
            {
                if (p[i].priority < min_priority)
                {
                    min_priority = p[i].priority;
                    idx = i;
                }
            }
        }
        if (idx == -1)
        {
            time++;
            continue;
        }
        p[idx].waiting = time - p[idx].arrival;
        time += p[idx].burst;
        p[idx].turnaround = time - p[idx].arrival;
        done[idx] = true;
        completed++;
        order.push_back(p[idx].id);
        completion.push_back(time);
    }

    cout << "\nProcess\tArrival\tBurst\tPriority\tWaiting\tTurnaround\n";
    for (auto &proc : p)
    {
        cout << proc.id << "\t" << proc.arrival << "\t" << proc.burst << "\t\t" << proc.priority << "\t" << proc.waiting << "\t" << proc.turnaround << endl;
    }

    cout << "\nExecution Order: ";
    for (int id : order)
        cout << "P" << id << " ";
    cout << endl;

    displayGanttChart(order, completion, p[0].arrival);
    return 0;
}
