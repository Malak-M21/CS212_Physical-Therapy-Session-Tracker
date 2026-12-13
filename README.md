[README.md](https://github.com/user-attachments/files/36127234/README.md)
# Physical Therapy Session Tracker (Project 114)

**Course:** CS212 - Data Structures, Fall 2026-2027
**University:** Misr University for Science & Technology (MUST), College of Information Technology
**Registered Practical Section:** [crn: 7166 / 7167]
**Language:** C++ (console, menu-driven)

## Team Members

| Name | University ID |
|------|---------------|
| [Malak Mahmoud Ahmed] | [200087662] |
| [Ranad Ahmed Nagah] | [200079038] |
| [Youssef Sobhy Abdallah] | [200067318] |
| [Mohamed Rabie Mahmoud] | [200087670] |
| [Abdelrahman Mahmoud Amin] | [200067178] |

## Project Description

A console application that helps a physical therapy clinic manage patients, therapy plans, session adjustments, and a waiting list. All data structures are implemented manually (no STL containers such as `std::stack`, `std::queue`, `std::list`, or `std::map`).

## Data Structures and Their Roles

| Structure | Implementation | Role in the system |
|-----------|----------------|--------------------|
| Stack | Fixed-size array (`Stack.h`, `Stack.cpp`) | Recent session adjustments (LIFO), used for undo |
| Queue | Linked nodes (`Queue.h`, `Queue.cpp`) | Patients awaiting sessions (FIFO) |
| Linked List | Singly linked list (`LinkedList.h`, `LinkedList.cpp`) | Therapy plan records |
| BST | Binary search tree (`BST.h`, `BST.cpp`) | Patient lookup by unique ID |
| Bubble Sort / Linear Search | `Operation.h`, `Operation.cpp` | Sort patients by ID, search patients by ID |

## Repository Structure

```
README.md
Source_Code/    (.cpp and .h files)
Report/         (project report, PDF or DOCX)
Screenshots of test cases /    (labeled screenshots)
Tests cases / (labeled tests)

```

## How to Compile and Run

Requirements: a C++ compiler (g++ or clang++).

1. Open a terminal inside the `Source_Code` folder.
2. Compile all source files together:

```
g++ Main.cpp BST.cpp LinkedList.cpp Stack.cpp Queue.cpp Operation.cpp -o Main
```

3. Run the program:

```
./Main
```

On Windows (MinGW), run it with `Main.exe` instead of `./Main`.

## Main Menu

1. Patients: add, search, delete, display (inorder / preorder), count
2. Therapy plans: add, search, edit, delete, display, count
3. Sessions and adjustments: record a session, undo last adjustment, show last adjustment, show all adjustments
4. Waiting queue: add patient, call next patient, show first patient, display queue, remove patient, queue size
5. Search and sort: linear search by ID, bubble sort by ID
0. Exit

## Example Workflow

1. Add a patient (stored in the BST).
2. Add a therapy plan for that patient (stored in the linked list).
3. Add the patient to the waiting queue.
4. Call the next patient (dequeue).
5. Record a session: the remaining sessions decrease and the change is pushed onto the stack.
6. Undo the last adjustment: the stack is popped and the old remaining sessions are restored.

## Input Validation

- Non-numeric input is rejected and the user is asked again.
- Duplicate patient IDs and duplicate plan IDs are rejected.
- A therapy plan can only be added for an existing patient.
- A session cannot be recorded when the plan has no remaining sessions or the adjustment stack is full.
- Operations on empty structures show a safe message.

## Acknowledgment

[This project was implemented by the team members. An AI assistant (Claude, by Anthropic) was used as a learning aid: it explained how to write the code, reviewed the files for consistency, helped fix compilation errors, and provided draft code and corrections that the team members re-typed, tested, and adapted. The team understands all submitted code.]
