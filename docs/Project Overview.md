# Hospital Emergency Department Patient Flow System

## Project overview

This C++17 console program records emergency department patients, ranks waiting patients, and assigns an available doctor and treatment room together. Its main purpose is to demonstrate a singly linked list, a binary max heap, and a linked queue implemented in the project.

## Patient flow

1. `HospitalSystem` validates a patient and registers the record.
2. `PatientManager` stores the record in `PatientList`.
3. `TriageManager` calculates priority and inserts the patient into `MaxHeap`.
4. When treatment is requested, waiting times and priorities are refreshed.
5. If a doctor and room are both available, the highest-priority patient is assigned both resources and marked `In Treatment`.
6. Completion marks the patient `Completed` and releases the doctor and room.

## Data structures

### PatientList

A singly linked list stores the patient records for display and status updates. It supports insertion at the tail in O(1), and searching or updating by patient ID in O(n).

### MaxHeap

A binary max heap stores waiting patients. Reading the highest-priority patient is O(1); insertion and extraction are O(log n). Searching or updating one patient by ID is O(n), because the heap is stored in a vector without a separate ID index.

### DoctorQueue

A linked queue stores available doctors in registration or release order. Adding and removing the front doctor take O(1). Removing a particular doctor to mark them unavailable takes O(n).

## Priority and tie-breaking

For patients waiting less than 60 simulated minutes, priority is:

```text
severityLevel * 100.0 + waitingTime
```

Severity 5 is the most urgent. Waiting time is recalculated as `max(0, currentTime - arrivalTime)`. When two calculated priorities match, the heap selects the earlier arrival time, then the smaller patient ID.

To prevent indefinite waiting, a patient who has waited at least 60 simulated minutes enters the waiting-time priority tier:

```text
1000.0 + waitingTime
```

This tier outranks patients who have not yet reached the 60-minute limit. Within the tier, the patient with the longer waiting time is selected first; equal waiting times use the normal arrival-time and patient-ID tie-breakers. This is a project simulation policy, not a clinical triage guideline. The 60-minute threshold is a configurable design choice for demonstrating starvation prevention.

Refreshing all waiting priorities currently rebuilds the heap in O(n log n). Synchronizing the refreshed values into the linked list performs repeated ID searches and is O(n²) in the number of waiting patients. The 5,000-patient structure test passes, but that test does not measure full-system processing time.

## Resource availability

Doctors and rooms can be registered as available or unavailable. Menu choices 8 and 9 change their availability after registration. A resource in treatment cannot be toggled; treatment completion releases it. Duplicate and non-positive resource IDs are rejected. A patient stays in the waiting heap if either resource type has no available resource.

## Build and run

From the project directory:

```text
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude main.cpp src/modules/PatientManager.cpp src/modules/TriageManager.cpp src/modules/ResourceManager.cpp src/modules/HospitalSystem.cpp src/structures/DoctorQueue.cpp src/structures/MaxHeap.cpp src/structures/PatientList.cpp -o hospital_system
```

Each test is a separate program and must be compiled with the implementation files it uses. The integration test uses all module and structure implementation files.

## Verification

On 2026-12-16, the complete console application and all seven test programs compiled with `-std=c++17 -Wall -Wextra -Wpedantic` without compiler warnings. All seven test programs returned exit code 0. The integration test checks registration, duplicate rejection, severity updates, resource availability, waiting when a resource is unavailable, treatment completion, resource reuse, and the excessive-wait override. The triage test checks a newly arriving critical patient and the 60-minute waiting-time override. The structure test checks heap tie-break updates. The 5,000-patient test exercises `PatientList` and `MaxHeap` directly; it does not run 5,000 patients through the full hospital workflow.

The simple patient-manager, structure, and header tests primarily print results or check header compilation; they are not comprehensive assertion-based tests. The test programs do not cover all invalid-input paths or measure performance.

## Known limitations

- The 60-minute waiting-time override is a simplified simulation policy; it is not a real clinical triage rule.
- Full-system priority refresh and linked-list synchronization have the complexity described above.
- Console numeric fields are retried after non-numeric input; EOF exits the program.
