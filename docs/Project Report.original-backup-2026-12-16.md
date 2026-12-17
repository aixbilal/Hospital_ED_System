# Project Report
## Hospital Emergency Department Patient Flow System

**Course:** CSC211 — Data Structures and Algorithms
**Project:** Hospital Emergency Department Patient Flow System
**Language:** C++17
**Interface:** Console-based

---

## 1. Abstract

The Hospital Emergency Department Patient Flow System is a C++ console application that manages patient registration, waiting-patient prioritization, doctor availability, treatment-room availability, and treatment completion. Its main computational task is to select an appropriate waiting patient while balancing medical severity with waiting time and limited resources.

The implementation uses three custom data structures: a singly linked list, a binary max heap, and a linked queue. The application also supports dynamic changes such as a patient's condition deteriorating, a doctor becoming unavailable or available, and a treatment room becoming unavailable or available.

## 2. Problem Statement

Patients arriving at an emergency department cannot always be treated strictly in arrival order because a newly arriving critical patient may need earlier attention. However, repeatedly selecting only the most severe patients can leave less severe patients waiting for an excessive period. The department also has a limited number of doctors and treatment rooms.

The system must therefore:

- Store patient details and treatment status.
- Select the next patient using severity and waiting time.
- Respond when a patient's severity changes.
- Allocate a doctor and a treatment room together.
- Keep patients waiting when either type of resource is unavailable.
- Release resources when treatment is completed.
- Prevent a lower-severity patient from being indefinitely bypassed by new critical arrivals.

## 3. Project Objectives

1. Implement and use at least three meaningful data structures.
2. Implement the core linked list, heap, and queue operations directly.
3. Design a priority mechanism using severity and waiting time.
4. Manage doctor and treatment-room availability.
5. Test normal, boundary, large-input, and dynamic scenarios.
6. Explain the design and its time and space complexity.

## 4. Assignment Requirement Coverage

The implementation was checked against Project 4 and the general rules in the CSC211 course project brief.

| Assignment requirement | Implementation evidence |
|---|---|
| At least three meaningful data structures | `PatientList`, `MaxHeap`, and `DoctorQueue` each support a distinct part of the main workflow. |
| Student-implemented core structures | Singly linked list, binary max heap, and linked queue operations are implemented in the project source. |
| Patient information | The `Patient` model stores ID, arrival time, severity, treatment requirement, current priority, waiting time, and status. |
| Dynamic patient prioritization | Severity and waiting time contribute to the score; severity updates reorder the heap. |
| Limited doctor and room resources | The resource manager tracks and assigns both resource types. |
| Efficient next-patient selection | The max heap provides O(1) access to the current highest-priority patient. |
| Prevent excessive waiting | Patients waiting 60 simulated minutes enter the waiting-time override tier. |
| Dynamic scenarios | Tests cover a new critical arrival, severity deterioration, doctor availability, room unavailability, equal-priority tie-breaking, and excessive waiting. |
| Large and varied input | The structure test processes 5,000 generated patient records; integration tests cover changing resource and patient conditions. |
| Compulsory project report | This report documents the design, algorithms, complexity, testing, and limitations. |

The 5,000-record test directly exercises the list and heap, rather than registering and processing 5,000 patients through the full application. This boundary is stated explicitly in the testing and complexity sections.

## 5. Scope and Assumptions

This is an educational simulation focused on data structures and algorithms. It is not a real hospital information system and does not implement clinical decision support, patient records persistence, authentication, billing, or actual treatment durations. Patient arrival times and the current simulation time are entered as whole minutes. Severity is an integer from 1 to 5, with 5 representing the highest urgency.

The 60-minute waiting override described below is a project policy chosen to demonstrate starvation prevention. It is not a clinical triage guideline or a recommended medical waiting-time standard.

## 6. System Design

### 6.1 Main components

- `HospitalSystem`: coordinates registration, triage, resource assignment, patient status, and treatment completion.
- `PatientManager`: registers and searches patient records in the linked list.
- `TriageManager`: calculates priority, updates severity, refreshes waiting times, and processes the max heap.
- `ResourceManager`: registers doctors and rooms, changes availability, and releases resources.
- `PatientList`: stores all registered patient records.
- `MaxHeap`: stores only patients whose status is `Waiting`.
- `DoctorQueue`: stores currently available doctors in FIFO order.

### 6.2 Patient information

Each patient record stores:

- Patient ID
- Arrival time
- Severity level
- Treatment required
- Current priority
- Waiting time
- Status (`Waiting`, `In Treatment`, or `Completed`)

### 6.3 Resource information

Each doctor stores an ID, name, availability state, and whether the doctor is currently in treatment. Each treatment room stores an ID, availability state, and whether it is currently in treatment. Duplicate and non-positive resource IDs are rejected. A resource already assigned to treatment cannot be manually toggled.

## 7. Data Structures and Justification

### 7.1 Singly Linked List — `PatientList`

The linked list stores every registered patient, including patients who are waiting, receiving treatment, or completed. It is useful because patient records remain available for display and status updates after a patient is removed from the waiting heap.

- Insert at tail: **O(1)** because a tail pointer is maintained.
- Search by patient ID: **O(n)**.
- Update by patient ID: **O(n)**.
- Display or collect all patients: **O(n)**.

### 7.2 Binary Max Heap — `MaxHeap`

The max heap stores waiting patients and keeps the patient with the highest calculated priority at the root. Heap insertion and extraction are implemented using custom heapify-up and heapify-down operations; the standard library vector is used only as the underlying storage array.

- Read highest-priority patient: **O(1)**.
- Insert: **O(log n)**, excluding the linear duplicate lookup performed by the triage wrapper.
- Extract highest-priority patient: **O(log n)**.
- Search or update by patient ID: **O(n)** to locate the patient, followed by **O(log n)** heap repair.

When calculated priorities are equal, the earlier arrival time wins. If arrival times are also equal, the smaller patient ID wins.

### 7.3 Linked Queue — `DoctorQueue`

The linked queue stores available doctors. Doctors are assigned in FIFO order, which gives a predictable order among available resources.

- Add doctor at rear: **O(1)**.
- Get or remove front doctor: **O(1)**.
- Remove a specific doctor by ID: **O(n)**.

These structures have separate and meaningful roles: the list keeps the complete patient register, the heap determines treatment order, and the queue manages available doctors.

## 8. Patient Prioritization Algorithm

### 8.1 Normal priority calculation

For a patient who has waited less than 60 simulated minutes:

```text
priority = severityLevel * 100 + waitingTime
```

Waiting time is refreshed when the system attempts to process a patient:

```text
waitingTime = max(0, currentTime - arrivalTime)
```

A higher severity level therefore has a higher base score. Waiting time adds to the score and helps distinguish patients within the same severity level. The value 100 separates the base scores of adjacent severity levels during the first 59 minutes of waiting.

### 8.2 Excessive-wait override

A simple additive waiting-time term cannot, by itself, guarantee that a less severe patient will overtake a more severe patient when both have the same arrival time: both waiting times increase at the same rate, so the score difference remains unchanged.

To address this, the implementation applies a waiting-time override at 60 simulated minutes:

```text
if waitingTime >= 60:
    priority = 1000 + waitingTime
else:
    priority = severityLevel * 100 + waitingTime
```

The override tier is higher than the maximum normal-tier score (severity 5 with 59 minutes of waiting has a score of 559). Within the override tier, the longest-waiting patient has the highest score. This means a patient who reaches the 60-minute threshold is not continually bypassed by newly arriving patients who have not reached that threshold. When two patients have equal scores, earlier arrival time and then smaller patient ID are used as tie-breakers.

The 60-minute threshold is configurable in `src/modules/TriageManager.cpp`. It is a simulation assumption selected for this project, not a real-world medical standard.

### 8.3 Assignment example

The assigned project statement gives the following example:

| Patient | Severity | Waiting time | Normal priority |
|---|---:|---:|---:|
| A | 3 | 45 min | 345 |
| B | 2 | 10 min | 210 |
| C | 1 | 0 min | 100 |

The system selects A, then B, then C, assuming no other patients or resource constraints affect the decision. A newly arriving severity-5 patient has a score of 500 and would be selected ahead of A while A has waited less than 60 minutes. Once A reaches the 60-minute threshold, A enters the waiting-time override tier.

## 9. Main Algorithms and Workflow

### 9.1 Patient registration

1. Validate that the patient ID is positive, arrival time is non-negative, severity is between 1 and 5, and treatment text is not empty.
2. Search the linked list to reject duplicate patient IDs.
3. Insert the patient in the linked list.
4. Calculate the initial priority and insert the patient into the max heap.
5. Synchronize the calculated priority into the linked-list record.

### 9.2 Processing the next patient

1. Reject a negative current time.
2. Confirm that there are waiting patients.
3. Refresh waiting times and priorities in the heap.
4. Synchronize updated waiting-patient records into the linked list.
5. Confirm that at least one doctor and one treatment room are available.
6. Extract the highest-priority patient from the heap.
7. Assign an available treatment room and doctor.
8. Mark the patient as `In Treatment` and save the active assignment.

If no doctor or no room is available, the patient remains in the waiting heap.

### 9.3 Completing treatment

1. Find the active treatment by patient ID.
2. Mark the patient as `Completed` in the linked list.
3. Release the assigned doctor and return the doctor to the queue.
4. Release the assigned treatment room.
5. Remove the active treatment record.

### 9.4 Dynamic changes

- Patient deterioration: update the severity of a waiting patient; the heap is repaired to reflect the new priority.
- Doctor availability: an unavailable doctor is removed from the queue; a newly available doctor is added to its rear.
- Room availability: the room's availability flag is changed.
- Occupied resources: a doctor or room in treatment cannot be toggled manually.
- Equal priority: earlier arrival time, then smaller ID, determines order.
- Excessive waiting: a patient waiting at least 60 simulated minutes enters the override priority tier.

## 10. Time and Space Complexity

Let:

- `N` = total registered patients;
- `W` = waiting patients;
- `D` = registered doctors;
- `R` = registered treatment rooms;
- `A` = active treatments.

| Operation | Time complexity | Reason |
|---|---:|---|
| Patient-list insertion | O(1) | Tail pointer is maintained. |
| Patient search/update | O(N) | Linked-list traversal. |
| Heap peek | O(1) | Root contains the maximum. |
| Heap insert/extract | O(log W) | Heap height is logarithmic. |
| Heap search/update by ID | O(W) | The vector is scanned to find the patient. |
| Doctor queue add/remove front | O(1) | Front and rear pointers are maintained. |
| Remove a doctor by ID | O(D) | Queue traversal. |
| Find/assign a room | O(R) | Room vector is scanned. |
| Refresh priorities | O(W log W) | Current implementation extracts and reinserts waiting patients. |
| Synchronize waiting records | O(N × W) worst case | Each waiting record is searched in the heap and linked list. |
| Register a patient | O(N) | Duplicate checks in the list and heap dominate insertion. |
| Process next patient | O(N × W + W log W + R) | Refresh, synchronization, and resource checks. |
| Complete treatment | O(A + N + D + R) | Find active record, update patient, and release resources. |

The main structures use **O(N + D + R + A)** storage. The waiting heap uses O(W), the patient list O(N), the doctor queue O(D) in available doctors, the resource records O(D + R), and active assignments O(A). Priority refresh temporarily stores O(W) patient records while rebuilding the heap.

The full-system synchronization is not optimized for very large patient volumes; it is quadratic in the worst case when most registered patients are waiting. The 5,000-patient test exercises the patient list and heap directly, not the complete hospital workflow.

## 11. Testing and Verification

The project contains seven separate test programs:

| Test file | Main coverage |
|---|---|
| `structures_test.cpp` | Linked-list operations, heap ordering, heap tie-break update, and queue operations. |
| `patient_manager_test.cpp` | Patient registration, duplicate rejection, search, and display output. |
| `modules_header_test.cpp` | Header inclusion and compilation. |
| `triage_manager_test.cpp` | Priority calculation, waiting-time refresh, severity changes, a newly arriving critical patient, extraction, and the 60-minute override. |
| `resource_manager_test.cpp` | Doctor and room registration, assignment, release, availability changes, and queue state. |
| `hospital_system_test.cpp` | Integrated registration, severity update, resource unavailability, treatment, resource reuse, and starvation override. |
| `large_input_test.cpp` | Direct `PatientList` and `MaxHeap` operations with 5,000 patient records. |

The complete application and each test were compiled with:

```text
g++ -std=c++17 -Wall -Wextra -Wpedantic
```

On 16 December 2026, all seven test programs passed in local verification. The application and test programs compiled without compiler warnings. The 5,000-patient test passed. The integration test also passed with AddressSanitizer and UndefinedBehaviorSanitizer enabled, including leak detection. The test suite includes output-based smoke tests as well as assertion/check-based tests; it does not prove the absence of every possible defect.

## 12. Limitations

- Patient and resource records are held in memory and are lost when the program exits.
- Treatment duration is not simulated; the operator manually completes a treatment.
- Time is supplied manually in whole simulated minutes.
- The 60-minute override is an educational fairness policy, not a clinical protocol.
- Full-system priority refresh and synchronization are not optimized for very large workloads.
- The program is a console simulation and is not suitable for use in a real hospital.

## 13. Conclusion

The project demonstrates a patient-flow solution using a custom singly linked list, custom binary max heap, and custom linked queue. It supports dynamic severity changes, doctor and room availability changes, treatment assignment, and resource release. The priority strategy gives urgent patients higher scores during the normal waiting period and applies an explicit waiting-time override to reduce starvation. The test suite verifies the main data structures and representative dynamic workflows, including a 5,000-record structure test.


## 14. Reference

COMSATS University Islamabad, Department of Computer Science. *CSC211 Course Projects.pdf*: General Instructions for All Projects and Project 4, Hospital Emergency Department Patient Flow System.
