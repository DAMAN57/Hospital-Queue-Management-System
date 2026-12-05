/*
    HOSPITAL QUEUE MANAGEMENT SYSTEM
    ---------------------------------
    Course: Fundamentals of DSA
    DSA Concepts Used:
        1. Queue (FIFO)          -> handles regular (non-emergency) patients
        2. Priority Queue (Heap) -> handles emergency patients by severity
        3. Struct / Record       -> models a Patient
        4. std::vector           -> stores served-patient history & stats

    Core idea:
        - Every patient is added with a "severity" level.
        - Severity 1 = Critical / Emergency  -> goes into the priority queue
        - Severity 2 = Urgent                -> goes into the priority queue
        - Severity 3 = Normal / General       -> goes into the plain FIFO queue
        - When the front-desk calls "next patient", we ALWAYS check the
          priority queue first (lower severity number = higher urgency).
          Only if it's empty do we serve from the regular FIFO queue.
        - This mirrors real hospital triage: a heart-attack patient is seen
          before someone waiting for a routine check-up, even if they
          arrived later.
*/

#include <iostream>
#include <queue>
#include <vector>
#include <string>
#include <iomanip>
#include <ctime>

using namespace std;

// ---------- Patient record ----------
struct Patient {
    int id;
    string name;
    int age;
    int severity;       // 1 = Critical, 2 = Urgent, 3 = Normal
    time_t arrivalTime;
};

// ---------- Comparator for the priority_queue ----------
// std::priority_queue is a MAX-heap by default, so we invert the comparison
// to make it behave like a MIN-heap on severity (1 = most urgent = served first).
struct CompareSeverity {
    bool operator()(const Patient &a, const Patient &b) {
        if (a.severity != b.severity)
            return a.severity > b.severity;      // smaller severity number = higher priority
        return a.arrivalTime > b.arrivalTime;     // tie-break: first come, first served
    }
};

class HospitalQueueManager {
private:
    queue<Patient> normalQueue;                                             // FIFO queue
    priority_queue<Patient, vector<Patient>, CompareSeverity> emergencyPQ;   // Priority queue (heap)
    vector<Patient> servedHistory;                                          // stats / report
    int nextId = 1;
    double totalWaitSeconds = 0;

    string severityLabel(int s) {
        if (s == 1) return "CRITICAL";
        if (s == 2) return "URGENT";
        return "NORMAL";
    }

public:
    // O(1) amortized insert
    void addPatient(const string &name, int age, int severity) {
        Patient p{nextId++, name, age, severity, time(nullptr)};

        if (severity == 3)
            normalQueue.push(p);        // O(1) - enqueue
        else
            emergencyPQ.push(p);        // O(log n) - heap insert

        cout << "\n[ADDED] Patient #" << p.id << " (" << name << ") -> "
             << severityLabel(severity) << " queue.\n";
    }

    // Always serve emergency/urgent first; O(log n) or O(1)
    void serveNextPatient() {
        Patient p;
        bool found = false;

        if (!emergencyPQ.empty()) {
            p = emergencyPQ.top();
            emergencyPQ.pop();          // O(log n) - heap remove
            found = true;
        } else if (!normalQueue.empty()) {
            p = normalQueue.front();
            normalQueue.pop();          // O(1) - dequeue
            found = true;
        }

        if (!found) {
            cout << "\nNo patients waiting. Queue is empty.\n";
            return;
        }

        double waitSec = difftime(time(nullptr), p.arrivalTime);
        totalWaitSeconds += waitSec;
        servedHistory.push_back(p);

        cout << "\n>> NOW SERVING: Patient #" << p.id << " - " << p.name
             << " (Age " << p.age << ", " << severityLabel(p.severity) << ")\n";
    }

    void displayQueues() {
        cout << "\n----- CURRENT QUEUE STATUS -----\n";
        cout << "Emergency/Urgent queue size: " << emergencyPQ.size() << "\n";
        cout << "Normal queue size          : " << normalQueue.size() << "\n";

        // Peek without destroying the priority queue: copy it
        if (!emergencyPQ.empty()) {
            auto temp = emergencyPQ;
            cout << "\nEmergency/Urgent (in service order):\n";
            while (!temp.empty()) {
                Patient p = temp.top(); temp.pop();
                cout << "  #" << p.id << " " << p.name
                     << " [" << severityLabel(p.severity) << "]\n";
            }
        }
        if (!normalQueue.empty()) {
            auto temp = normalQueue;
            cout << "\nNormal (in service order):\n";
            while (!temp.empty()) {
                Patient p = temp.front(); temp.pop();
                cout << "  #" << p.id << " " << p.name << "\n";
            }
        }
        cout << "---------------------------------\n";
    }

    void showStatistics() {
        cout << "\n----- STATISTICS -----\n";
        cout << "Total patients served: " << servedHistory.size() << "\n";
        if (!servedHistory.empty()) {
            cout << fixed << setprecision(2);
            cout << "Average wait time (sec): "
                 << (totalWaitSeconds / servedHistory.size()) << "\n";
        }
        int critical = 0, urgent = 0, normal = 0;
        for (auto &p : servedHistory) {
            if (p.severity == 1) critical++;
            else if (p.severity == 2) urgent++;
            else normal++;
        }
        cout << "Critical served: " << critical
             << " | Urgent served: " << urgent
             << " | Normal served: " << normal << "\n";
        cout << "-----------------------\n";
    }

    bool isEmpty() {
        return emergencyPQ.empty() && normalQueue.empty();
    }
};

// ---------- Menu-driven demo ----------
void printMenu() {
    cout << "\n============ HOSPITAL QUEUE MANAGEMENT ============\n";
    cout << "1. Add new patient\n";
    cout << "2. Serve next patient\n";
    cout << "3. Display current queues\n";
    cout << "4. Show statistics\n";
    cout << "5. Exit\n";
    cout << "Enter choice: ";
}

int main() {
    HospitalQueueManager hospital;
    int choice;

    cout << "Welcome to the Hospital Queue Management System\n";
    cout << "(DSA Project: Queue + Priority Queue based Triage System)\n";

    do {
        printMenu();
        if (!(cin >> choice)) { break; }

        switch (choice) {
            case 1: {
                string name; int age, severity;
                cout << "Enter patient name: ";
                cin.ignore(); getline(cin, name);
                cout << "Enter age: ";
                cin >> age;
                cout << "Enter severity (1=Critical, 2=Urgent, 3=Normal): ";
                cin >> severity;
                if (severity < 1 || severity > 3) {
                    cout << "Invalid severity, defaulting to Normal.\n";
                    severity = 3;
                }
                hospital.addPatient(name, age, severity);
                break;
            }
            case 2:
                hospital.serveNextPatient();
                break;
            case 3:
                hospital.displayQueues();
                break;
            case 4:
                hospital.showStatistics();
                break;
            case 5:
                cout << "\nExiting system. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice, try again.\n";
        }
    } while (choice != 5);

    return 0;
}
