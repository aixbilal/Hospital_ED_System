# Hospital Emergency Department Patient Flow Management System

- **COMSATS University Islamabad**
- **BS Artificial Intelligence**
- **Data Structures and Algorithms, CSC211**
- **C++17 console application**

## Table of Contents
1. [Introduction](#1-introduction)
2. [Problem Statement](#2-problem-statement)
3. [Project Objectives](#3-project-objectives)
4. [Problem Analysis and Decomposition](#4-problem-analysis-and-decomposition)
5. [System Architecture](#5-system-architecture)
6. [Data Structures Used](#6-data-structures-used)
7. [Selection and Justification](#7-data-structure-selection-and-justification)
8. [Algorithms and Priority Calculation](#8-algorithms-and-priority-calculation)
9. [Patient Processing Workflow](#9-patient-processing-workflow)
10. [Implementation Details](#10-implementation-details)
11. [Dynamic Scenarios](#11-dynamic-scenarios)
12. [Complexity Analysis](#12-complexity-analysis)
13. [Testing and Results](#13-testing-and-results)
14. [Limitations](#14-limitations)
15. [Conclusion](#15-conclusion)

## 1. Introduction
Hospital Emergency Department Patient Flow Management System is a C++17 console simulation developed for the CSC211 Data Structures and Algorithms project. It records patients, prioritizes waiting cases, coordinates doctor and room availability, and records treatment completion. The central DSA problem is selecting the next waiting patient while accounting for severity, elapsed simulated waiting time, and limited resources.

The implementation uses a custom singly linked list (`PatientList`), a custom binary max heap (`MaxHeap`), and a custom linked FIFO queue (`DoctorQueue`). It also models patients, doctors, and treatment rooms and separates patient, triage, and resource management responsibilities.

## 2. Problem Statement
Strict arrival order does not account for severity, while repeated preference for the most severe cases can allow other patients to wait too long. Treatment also requires both a doctor and a room. The program therefore stores patient status, chooses a waiting patient by calculated priority, supports severity and resource availability changes, keeps a patient waiting when resources are unavailable, and releases both assigned resources at completion.

This is a teaching simulation. It does not make clinical decisions or represent a deployable hospital system.

## 3. Project Objectives
- Implement meaningful list, heap, and queue structures directly.
- Store and update patient records and treatment state.
- Calculate priority using severity and waiting time, including an educational threshold override.
- Allocate a doctor and treatment room together and return them after treatment.
- Exercise normal, boundary, dynamic, integration, and large-input cases.
- Explain design choices and implementation-based complexity.

## 4. Problem Analysis and Decomposition
The workflow divides into four concerns: patient record management, priority calculation and waiting order, resource availability, and coordination of assignment and completion. `HospitalSystem` orchestrates these concerns. The list is the durable in-memory register for all patient statuses; the heap contains only waiting patients; the queue contains currently available doctors. Treatment rooms are held in a vector and searched for availability. Active assignments are kept in a vector by `HospitalSystem`.

The models are lightweight in-memory records. `Patient` carries ID, arrival time, severity, treatment text, current priority, waiting time, and status. `Doctor` carries doctor identity, name, availability, and treatment state. `TreatmentRoom` carries room identity, availability, and treatment state.

## 5. System Architecture
The console entry point in `main.cpp` creates and drives `HospitalSystem`. It coordinates `PatientManager`, `TriageManager`, and `ResourceManager`, which use `PatientList`, `MaxHeap`, and `DoctorQueue` respectively. Patient records are managed in the list and waiting heap; resource models are managed through the doctor queue and room collection. The application has no database, network API, frontend, or cloud component.

![System architecture diagram](../diagrams/hospital-ed-system-architecture.svg)

**Figure 1.** System architecture and source-level relationships.

## 6. Data Structures Used
### 6.1 PatientList — singly linked list
`PatientList` stores every registered patient, including waiting, in-treatment, and completed records. A head and tail pointer support tail insertion; lookup and update traverse nodes by patient ID.

![PatientList illustration](../diagrams/report-patient-list-illustration.svg)

**Figure 2.** Singly linked patient nodes connected through `next` pointers.

### 6.2 MaxHeap — binary max heap
`MaxHeap` contains only waiting patients in a vector-backed binary heap. Its comparison uses `currentPriority`; equal values prefer earlier arrival time, then smaller patient ID. Insert and extraction restore heap order.

![MaxHeap illustration](../diagrams/report-max-heap-illustration.svg)

**Figure 3.** Binary max heap with the current maximum at its root; heap nodes are stored in a vector.

### 6.3 DoctorQueue — linked FIFO queue
`DoctorQueue` represents currently available doctors. Assignment removes from the front; a released or newly available doctor is added at the rear. Making a doctor unavailable removes that doctor by ID.

![DoctorQueue illustration](../diagrams/report-doctor-queue-illustration.svg)

**Figure 4.** Available doctors are assigned from the FIFO front and re-enter at the rear when released.

## 7. Data Structure Selection and Justification
| Structure | Managed information | Reason for use | Key costs |
|---|---|---|---|
| `PatientList` | All patient records and statuses | Retains records after removal from the waiting heap | Tail insert O(1); search/update O(N) |
| `MaxHeap` | Waiting patients | Exposes the highest current priority at the root | Peek O(1); insert/extract O(log W) |
| `DoctorQueue` | Available doctors | Preserves FIFO order among available doctors | Add/remove front O(1); remove ID O(D) |
| Room vector | Registered rooms and availability | Supports scanning for an available room | Find/assign O(R) |

The structures serve different access patterns. The list provides a persistent register, the heap orders waiting work, and the queue provides predictable doctor assignment order.

## 8. Algorithms and Priority Calculation
At registration, `HospitalSystem` checks positive patient ID, nonnegative arrival time, severity 1–5, nonempty treatment text, and duplicate ID. It initializes wait time and status, registers the record, adds it to triage, and synchronizes the calculated priority into the list.

Waiting time is refreshed when processing is requested:

```text
waitingTime = max(0, currentTime - arrivalTime)
```

For waits below 60 minutes, the project uses:

```text
priority = severityLevel * 100 + waitingTime
```

At 60 minutes or more, it uses:

```text
priority = 1000 + waitingTime
```

The threshold tier exceeds normal scores for severity levels 1–5 and waits below 60 minutes. Equal priorities use earlier arrival time and then the smaller patient ID.

> **Educational policy:** The 60-minute override is a project mechanism for demonstrating starvation prevention. It is not a real clinical triage standard or medical recommendation.

Example: severity 3 with 45 minutes waiting scores 345 in the normal tier. Severity 2 with 10 minutes scores 210. A severity-5 patient at zero minutes scores 500. Once a patient reaches 60 minutes, the override formula applies.

## 9. Patient Processing Workflow
When `processNextPatient(currentTime)` runs, the system rejects negative time and empty waiting lists, refreshes waiting-time scores, and synchronizes waiting records. It checks for both an available doctor and room before extracting the heap maximum. If either resource is missing, it returns with the patient still waiting. Otherwise, it extracts the highest-priority patient, assigns a room and doctor, marks the record `In Treatment`, and saves the active assignment. On completion, it marks the patient `Completed`, releases the doctor and room, and removes the active assignment.

![Patient processing workflow](../diagrams/hospital-ed-patient-processing-workflow-landscape-final.svg)

**Figure 5.** Landscape workflow for registration, triage, resource allocation, treatment, and release.

## 10. Implementation Details
| Component | Responsibility |
|---|---|
| `main.cpp` | Console menu and input handling; invokes the system operations. |
| `HospitalSystem` | Coordinates registration, refresh, availability check, assignment, patient status, and completion. |
| `PatientManager` | Registers and searches patient records through `PatientList`. |
| `TriageManager` | Calculates scores, updates severity, refreshes waiting time, and extracts from `MaxHeap`. |
| `ResourceManager` | Registers resources, changes availability, checks combined availability, and assigns/releases doctors and rooms. |
| `Patient`, `Doctor`, `TreatmentRoom` | In-memory data models for patients and treatment resources. |

Doctors are supplied to the system via `DoctorQueue`; treatment rooms are scanned in their registered collection. Both resource types must be available for an assignment. Completion returns the assigned doctor to the available-doctor queue and marks the room available.

## 11. Dynamic Scenarios
- **Severity update:** A waiting patient’s severity and score are recalculated, and the heap is repaired.
- **Doctor unavailable/available:** The doctor is removed from the available queue or appended at its rear when available again.
- **Room unavailable/available:** The room’s availability state is updated; occupied resources cannot be manually toggled.
- **Resource shortage:** If no doctor-room combination is available, processing returns before extracting the next patient.
- **Treatment completion:** The patient status changes to `Completed`; the doctor and room are released.
- **Equal scores:** Earlier arrival and then smaller patient ID wins.
- **Long wait:** At 60 simulated minutes, the educational override formula is applied on priority refresh.

## 12. Complexity Analysis
Let N be registered patients, W waiting patients, D registered doctors, R rooms, and A active treatments. Costs below describe the implementation, not measured timings.

| Operation | Time | Basis |
|---|---:|---|
| Patient-list insertion | O(1) | Maintained tail pointer |
| Patient search or update | O(N) | Linked traversal |
| Heap peek | O(1) | Maximum is at root |
| Heap insert or extract | O(log W) | Heap repair along tree height |
| Heap search or update by ID | O(W) plus O(log W) repair | Linear vector search then repair |
| Doctor queue add/remove front | O(1) | Front/rear pointers |
| Remove doctor by ID | O(D) | Linked traversal |
| Find or assign room | O(R) | Scan room records |
| Refresh all waiting priorities | O(W log W) | Extract and reinsert waiting patients |
| Synchronize waiting records | O(N × W) worst case | Repeated list iteration and heap ID lookup |
| Register patient | O(N) | Duplicate search in list and heap wrapper |
| Process next patient | O(N × W + W log W + R) | Refresh, synchronization, resource scan |
| Complete treatment | O(A + N + D + R) | Find active record; update and release resources |

Storage is O(N + D + R + A), with O(W) additional heap and refresh storage. The synchronization path is not optimized for large full-system workloads. The 5,000-record test exercises the list and heap directly; it is not a full-workflow performance benchmark.

## 13. Testing and Results
The project documentation records that the application and seven independent tests were compiled under C++17 with `-Wall -Wextra -Wpedantic` without compiler warnings and that all seven returned exit code 0 on 16 December 2026. The large-input test covers 5,000 generated records in `PatientList` and `MaxHeap`, not 5,000 end-to-end patient treatments. The test suite also includes output-oriented smoke and header-compilation checks; passing tests do not establish absence of every defect.

| Test program | Coverage | Recorded result |
|---|---|---|
| `hospital_system_test` | Integrated registration, severity, resource unavailability, treatment, reuse, and wait override | PASS |
| `large_input_test` | Direct list and heap handling of 5,000 patient records | PASS |
| `modules_header_test` | Module header inclusion and compilation | PASS |
| `patient_manager_test` | Registration, duplicate rejection, search, display | PASS |
| `resource_manager_test` | Doctor/room registration, availability, assignment, release | PASS |
| `structures_test` | List, heap ordering/tie updates, queue operations | PASS |
| `triage_manager_test` | Priority calculation, refresh, severity update, extraction, threshold | PASS |

The recorded integration build also passed with AddressSanitizer and UndefinedBehaviorSanitizer, including leak detection. Tests do not cover every invalid input path and do not measure runtime performance.

## 14. Limitations
| Limitation | Effect |
|---|---|
| In-memory records only | Data is lost when the process exits. |
| Manual simulated time | Current time is supplied as whole minutes. |
| No duration model | Treatment ends through an explicit operator action. |
| Educational priority policy | Scores and 60-minute threshold are not clinical guidance. |
| Console interface | No graphical or network interface is implemented. |
| Synchronization cost | Repeated list/heap searches can be quadratic in waiting and registered patients. |
| Test scope | Tests cover selected operations, not all defects or full-scale performance. |

The program should not be used to make real patient-care decisions.

## 15. Conclusion
The project demonstrates how complementary custom data structures can support patient registration, priority-based waiting order, and FIFO allocation of available doctors. `HospitalSystem` coordinates patient state and paired resource assignment, while treatment completion releases resources for later use. The test record covers seven independent programs, including dynamic integration cases and a 5,000-record structure test. The system remains an educational console simulation with explicit limits on clinical meaning, persistence, and large-workload synchronization.

### References
- Project implementation: `main.cpp`, `include/`, `src/`, and `tests/` in this repository.
- COMSATS University Islamabad, Department of Computer Science, *CSC211 Course Projects*, Project 4 and general instructions, as cited in the existing project documentation.
- Project-local documentation: `README.md`, `docs/Project Overview.md`, and `docs/Project Tree.md`.
