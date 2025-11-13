#include <iostream>
#include <string>
using namespace std;

int my_mutex = 1, full = 0, empty, in = 0, out = 0, counter = 0;
int buffer_size;
string buffer[100];

int signal(int S) {
    return ++S;
}

int wait(int S) {
    while (S <= 0) {
        cout << endl << "Operation cannot proceed (wait failed)\n";
        return S;
    }
    return --S;
}

void displayBuffer() {
    cout << "Buffer: [ ";
    int idx = out;
    for (int i = 0; i < counter; i++) {
        cout << buffer[idx] << " ";
        idx = (idx + 1) % buffer_size;
    }
    cout << "]" << endl;
}

void produce() {
    if (counter == buffer_size) {
        cout << "\tbuffer full" << endl;
    } else {
        string next_prod;
        cout << "Enter an item to produce: ";
        cin >> next_prod;

        empty = wait(empty);
        my_mutex = wait(my_mutex);

        buffer[in] = next_prod;
        in = (in + 1) % buffer_size;

        my_mutex = signal(my_mutex);
        full = signal(full);

        cout << "Item produced: " << next_prod << endl;
        counter++;
        displayBuffer();
    }
}

void consume() {
    if (counter == 0) {
        cout << "buffer empty" << endl;
    } else {
        full = wait(full);
        my_mutex = wait(my_mutex);

        string next_cons = buffer[out];
        out = (out + 1) % buffer_size;

        my_mutex = signal(my_mutex);
        empty = signal(empty);

        cout << "Item consumed: " << next_cons << endl;
        counter--;
        displayBuffer();
    }
}

int main() {
    int choice;
    cout << "Enter buffer size: ";
    cin >> buffer_size;
    empty = buffer_size;

    do {
        cout << endl << "Select the operation: \n1. Produce  \n2. Consume  \n3. Exit" << endl;
        cin >> choice;
        switch (choice) {
            case 1: produce(); break;
            case 2: consume(); break;
            case 3: break;
            default: cout << "Select a valid option" << endl;
        }
    } while (choice != 3);

    return 0;
}
