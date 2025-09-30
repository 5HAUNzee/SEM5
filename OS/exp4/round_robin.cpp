#include <iostream>
#include <queue>
#include <vector>
#include <climits>
using namespace std;

struct Process {
    int id, arrival, burst, remaining, completion;
};

struct Gantt {
    int pid;     // process id, -1 means idle
    int start, end;
};

int main() {
    int n, tq;
    cout << "Enter number of processes: ";
    cin >> n;
    cout << "Enter time quantum: ";
    cin >> tq;

    vector<Process> proc(n);
    for (int i = 0; i < n; i++) {
        cout << "Arrival time of P" << i+1 << ": ";
        cin >> proc[i].arrival;
        proc[i].id = i+1;
    }
    for (int i = 0; i < n; i++) {
        cout << "Burst time of P" << i+1 << ": ";
        cin >> proc[i].burst;
        proc[i].remaining = proc[i].burst;
        proc[i].completion = 0;
    }

    queue<int> q;
    int timer = 0, completed = 0;
    vector<bool> inQueue(n, false);
    vector<Gantt> gantt;  // execution order

    // push processes arriving at time 0
    for (int i = 0; i < n; i++) {
        if (proc[i].arrival == 0) {
            q.push(i);
            inQueue[i] = true;
        }
    }

    while (completed < n) {
        if (q.empty()) {
            // CPU idle → jump to next process arrival
            int nextArrival = INT_MAX;
            for (int i = 0; i < n; i++) {
                if (!inQueue[i] && proc[i].remaining > 0) {
                    nextArrival = min(nextArrival, proc[i].arrival);
                }
            }
            if (nextArrival > timer) {
                gantt.push_back({-1, timer, nextArrival}); // idle block
                timer = nextArrival;
            }
            for (int i = 0; i < n; i++) {
                if (!inQueue[i] && proc[i].arrival <= timer && proc[i].remaining > 0) {
                    q.push(i);
                    inQueue[i] = true;
                }
            }
            continue;
        }

        int idx = q.front(); q.pop();
        int execTime = min(tq, proc[idx].remaining);

        // record gantt block
        gantt.push_back({proc[idx].id, timer, timer + execTime});

        proc[idx].remaining -= execTime;
        timer += execTime;

        // check arrivals during execution
        for (int i = 0; i < n; i++) {
            if (!inQueue[i] && proc[i].arrival <= timer && proc[i].remaining > 0) {
                q.push(i);
                inQueue[i] = true;
            }
        }

        if (proc[idx].remaining > 0) {
            q.push(idx); // back in queue
        } else {
            proc[idx].completion = timer;
            completed++;
        }
    }

    // Results table
    double avgWT = 0, avgTAT = 0;
    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\n";
    for (int i = 0; i < n; i++) {
        int tat = proc[i].completion - proc[i].arrival;
        int wt = tat - proc[i].burst;
        avgWT += wt;
        avgTAT += tat;
        cout << proc[i].id << "\t" << proc[i].arrival << "\t"
             << proc[i].burst << "\t" << proc[i].completion << "\t"
             << tat << "\t" << wt << "\n";
    }

    cout << "\nAverage Turnaround Time: " << avgTAT / n;
    cout << "\nAverage Waiting Time: " << avgWT / n << "\n";

    // Gantt Chart
    cout << "\nGantt Chart:\n";
    for (auto &g : gantt) {
        if (g.pid == -1)
            cout << "|  idle  ";
        else
            cout << "|  P" << g.pid << "  ";
    }
    cout << "|\n";

    cout << gantt[0].start;
    for (auto &g : gantt) {
        cout << "      " << g.end;
    }
    cout << "\n";

    return 0;
}