# 🏥 Hospital Queue Management System

A console-based C++ project (with an optional browser GUI) that simulates hospital patient triage using **Queue** and **Priority Queue (Heap)** data structures.

Built as a mini-project for the course **Fundamentals of Data Structures and Algorithms (DSA)**.

---

## The Problem

A hospital can't serve patients strictly first-come-first-served. A critical patient arriving later must be seen before someone waiting for a routine check-up. This project models that behaviour efficiently.

## How It Works

Each patient is registered with a **severity level**:

| Severity | Label    | Stored in                         |
|----------|----------|-----------------------------------|
| 1        | Critical | Priority Queue (min-heap)         |
| 2        | Urgent   | Priority Queue (min-heap)         |
| 3        | Normal   | FIFO Queue                        |

When the next patient is called, the system **always checks the priority queue first**. Only when it is empty does it serve the front of the normal queue. Patients with equal severity are served by arrival time (tie-break).

## DSA Concepts Used

- **Queue (FIFO)** – `std::queue<Patient>` for normal patients
- **Priority Queue (Min-Heap)** – `std::priority_queue` with a custom comparator (`CompareSeverity`) for critical/urgent patients
- **Struct** – `Patient` record (id, name, age, severity, arrival time)
- **Vector** – `std::vector<Patient>` stores served-patient history for statistics

## Time Complexity

| Operation                              | Time        |
|----------------------------------------|-------------|
| Add normal patient (enqueue)           | O(1)        |
| Add critical/urgent patient (heap push)| O(log n)    |
| Serve normal patient (dequeue)         | O(1)        |
| Serve critical/urgent patient (heap pop)| O(log n)   |
| Display all waiting patients           | O(n log n)  |
| Space                                  | O(n)        |

## Features

- Add patients with name, age and severity
- Serve the next patient automatically by priority
- View current queues in service order
- Statistics: total served, average wait time, count per severity
- Menu-driven console interface

## Run the Console Version

Requires a C++17 compiler (e.g. `g++`).

```bash
g++ -std=c++17 -O2 -o hospital_queue hospital_queue.cpp
./hospital_queue
```

On Windows (MinGW): `hospital_queue.exe`

### Menu

```
1. Add new patient
2. Serve next patient
3. Display current queues
4. Show statistics
5. Exit
```

### Sample Output

![Sample output](docs/sample_output.png)

Note that Mary (Critical, added second) is served **before** John (Normal, added first), confirming that the priority queue overrides arrival order.

## Browser GUI (Bonus)

Open `gui/index.html` in any browser. It re-implements the same heap + FIFO logic in JavaScript and visualizes the array-backed heap and the normal queue live. No installation needed.

## Project Structure

```
hospital-queue-management/
├── hospital_queue.cpp     # Main C++ program
├── gui/
│   └── index.html         # Browser-based visualization
├── docs/
│   └── sample_output.png  # Sample console run
├── README.md
└── .gitignore
```

## Limitations

- Data is stored in memory only (no database/file persistence)
- Single-user, single-terminal
- A patient's severity cannot be changed once added, and a waiting patient cannot be removed from the middle of a queue
- Possible starvation of normal patients if critical patients arrive continuously (no priority aging)

## Future Enhancements

- Multiple department queues
- Dynamic doctor assignment
- Persistent storage (file I/O or database)
- Priority aging to prevent starvation

## Author

**Your Name** – Registration No. ____________
School of Computer Science and Engineering
