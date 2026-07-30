#include <iostream>
#include <vector>
#include <queue>
#include <stack>
using namespace std;

struct Patient {
    int id;
    string name;
    int time;
};

vector<Patient> patients;
queue<Patient> patientQueue;
stack<string> operations;

// Add Patient
void addPatient() {
    Patient p;
    cout << "Enter ID: ";
    cin >> p.id;
    cout << "Enter Name: ";
    cin >> p.name;
    cout << "Enter Appointment Time: ";
    cin >> p.time;

    patients.push_back(p);
    patientQueue.push(p);
    operations.push("Added Patient " + p.name);

    cout << "Patient added successfully!\n";
}

// Serve Patient (Queue)
void servePatient() {
    if (patientQueue.empty()) {
        cout << "No patients in queue\n";
        return;
    }

    Patient p = patientQueue.front();
    patientQueue.pop();

    operations.push("Served Patient " + p.name);

    cout << "Serving: " << p.name << endl;
}

// Display Patients
void displayPatients() {
    for (auto p : patients) {
        cout << p.id << " | " << p.name << " | " << p.time << endl;
    }
}

// Quick Sort
int partition(int low, int high) {
    int pivot = patients[high].time;
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (patients[j].time < pivot) {
            i++;
            swap(patients[i], patients[j]);
        }
    }
    swap(patients[i + 1], patients[high]);
    return i + 1;
}

void quickSort(int low, int high) {
    if (low < high) {
        int pi = partition(low, high);
        quickSort(low, pi - 1);
        quickSort(pi + 1, high);
    }
}

// Binary Search
int binarySearch(int id) {
    int left = 0, right = patients.size() - 1;

    while (left <= right) {
        int mid = (left + right) / 2;

        if (patients[mid].id == id)
            return mid;
        else if (patients[mid].id < id)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1;
}

// Show Last Operations
void showOperations() {
    stack<string> temp = operations;

    while (!temp.empty()) {
        cout << temp.top() << endl;
        temp.pop();
    }
}

int main() {
    int choice;

    do {
        cout << "\n1. Add Patient\n2. Serve Patient\n3. Display Patients\n4. Sort by Time\n5. Search by ID\n6. Show Operations\n0. Exit\n";
        cin >> choice;

        switch (choice) {
            case 1:
                addPatient();
                break;
            case 2:
                servePatient();
                break;
            case 3:
                displayPatients();
                break;
            case 4:
                quickSort(0, patients.size() - 1);
                cout << "Sorted!\n";
                break;
            case 5: {
                int id;
                cout << "Enter ID: ";
                cin >> id;

                int index = binarySearch(id);
                if (index != -1)
                    cout << "Found: " << patients[index].name << endl;
                else
                    cout << "Not found\n";
                break;
            }
            case 6:
                showOperations();
                break;
        }
    } while (choice != 0);

    return 0;
}