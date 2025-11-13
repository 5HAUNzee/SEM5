#include <iostream>
#include <iomanip>
using namespace std;

int n, m;
int allocation[10][10], maxNeed[10][10], need[10][10];
int available[10];

void calculateNeed() {
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            need[i][j] = maxNeed[i][j] - allocation[i][j];
}

void display() {
    cout << "\n-------------------------------------------------------------\n";
    cout << "Process | Allocation\t| Max\t\t| Available\t| Need\n";
    cout << "-------------------------------------------------------------\n";
    for (int i = 0; i < n; ++i) {
        cout << left << setw(7) << ("P" + to_string(i)) << " | ";
        // Allocation
        for (int j = 0; j < m; ++j) {
            cout << allocation[i][j] << (j < m-1 ? " " : "");
        }
        cout << "\t| ";
        // Max
        for (int j = 0; j < m; ++j) {
            cout << maxNeed[i][j] << (j < m-1 ? " " : "");
        }
        cout << "\t| ";
        // Available (only print for first row to avoid repetition)
        if (i == 0) {
            for (int j = 0; j < m; ++j) {
                cout << available[j] << (j < m-1 ? " " : "");
            }
        } else {
            cout << setw(8) << " ";
        }
        cout << "\t| ";
        // Need
        for (int j = 0; j < m; ++j) {
            cout << need[i][j] << (j < m-1 ? " " : "");
        }
        cout << "\n";
    }
    cout << "-------------------------------------------------------------\n";
}

bool isSafe() {
    int work[10];
    bool finish[10] = { false };
    int safeSeq[10];
    int count = 0;

    for (int i = 0; i < m; ++i) work[i] = available[i];

    while (count < n) {
        bool found = false;
        for (int i = 0; i < n; ++i) {
            if (!finish[i]) {
                bool canAllocate = true;
                for (int j = 0; j < m; ++j) {
                    if (need[i][j] > work[j]) {
                        canAllocate = false;
                        break;
                    }
                }
                if (canAllocate) {
                    for (int j = 0; j < m; ++j) work[j] += allocation[i][j];
                    safeSeq[count++] = i;
                    finish[i] = true;
                    found = true;
                }
            }
        }
        if (!found) {
            cout << "\nNo Safe Sequence exists! System is in UNSAFE state.\n";
            return false;
        }
    }

    cout << "\nSystem is in SAFE state.\nSafe Sequence: ";
    for (int i = 0; i < n; ++i) {
        cout << "P" << safeSeq[i] << (i < n-1 ? " -> " : "");
    }
    cout << "\n";
    return true;
}

int main() {
    cout << "\n=== BANKER'S ALGORITHM ===\n";
    cout << "Enter number of Processes (max 10): ";
    cin >> n;
    if (n <= 0 || n > 10) {
        cout << "Invalid number of processes.\n";
        return 1;
    }

    cout << "Enter number of Resource Types (max 10): ";
    cin >> m;
    if (m <= 0 || m > 10) {
        cout << "Invalid number of resource types.\n";
        return 1;
    }

    cout << "\nEnter Allocation Matrix:\n";
    for (int i = 0; i < n; ++i) {
        cout << "P" << i << ": ";
        for (int j = 0; j < m; ++j) cin >> allocation[i][j];
    }

    cout << "\nEnter Max Matrix:\n";
    for (int i = 0; i < n; ++i) {
        cout << "P" << i << ": ";
        for (int j = 0; j < m; ++j) cin >> maxNeed[i][j];
    }

    cout << "\nEnter Available Resources (";
    for (int j = 0; j < m; ++j) {
        if (j) cout << ", ";
        cout << "R" << j;
    }
    cout << "): ";
    for (int i = 0; i < m; ++i) cin >> available[i];

    calculateNeed();
    display();
    isSafe();

    char ans;
    do {
        cout << "\n--- Resource Request ---\n";
        int p, request[10];
        cout << "Enter Process Number: ";
        cin >> p;
        if (p < 0 || p >= n) {
            cout << "Invalid process number.\n";
            continue;
        }

        cout << "Enter Request Vector: ";
        for (int i = 0; i < m; ++i) cin >> request[i];

        bool valid = true;
        // Check if request <= need
        for (int i = 0; i < m; ++i) {
            if (request[i] > need[p][i]) {
                cout << "\nError: Request exceeds process maximum need.\n";
                valid = false;
                break;
            }
        }
        // Check if request <= available
        if (valid) {
            for (int i = 0; i < m; ++i) {
                if (request[i] > available[i]) {
                    cout << "\nError: Not enough available resources. Process must wait.\n";
                    valid = false;
                    break;
                }
            }
        }

        // Optional rule from your original code: reject if granting would make ALL available resources zero
        if (valid) {
            bool becomesZero = true;
            for (int i = 0; i < m; ++i) {
                if (available[i] - request[i] != 0) {
                    becomesZero = false;
                    break;
                }
            }
            if (becomesZero) {
                cout << "\nCannot grant request because ALL available resources would become ZERO.\n";
                valid = false;
            }
        }

        if (valid) {
            // Save old state for rollback
            int oldAvailable[10], oldAllocationRow[10], oldNeedRow[10];
            for (int i = 0; i < m; ++i) oldAvailable[i] = available[i];
            for (int i = 0; i < m; ++i) {
                oldAllocationRow[i] = allocation[p][i];
                oldNeedRow[i] = need[p][i];
            }

            // Provisionally allocate
            for (int i = 0; i < m; ++i) {
                available[i] -= request[i];
                allocation[p][i] += request[i];
                need[p][i] -= request[i];
            }

            cout << "\n--- Running Resource Request Algorithm ---\n";
            display();

            if (isSafe()) {
                cout << "\nRequest can be granted immediately.\n";
            } else {
                // Rollback
                for (int i = 0; i < m; ++i) {
                    available[i] = oldAvailable[i];
                    allocation[p][i] = oldAllocationRow[i];
                    need[p][i] = oldNeedRow[i];
                }
                cout << "\nRequest leads to UNSAFE state. Rolling back.\n";
                cout << "\n--- State After Rollback ---\n";
                display();
            }
        }

        cout << "\nDo you want to try another request? (Y/N): ";
        cin >> ans;
    } while (ans == 'y' || ans == 'Y');

    cout << "\nProgram terminated.\n";
    return 0;
}
