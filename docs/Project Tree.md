# Hospital ED System --- Project Tree

This document shows the planned folder and file arrangement for the C++
project.

``` text
Hospital_ED_System/
│
├── docs/
│   ├── PROJECT_OVERVIEW.md
│   └── PROJECT_TREE.md
│
├── include/
│   ├── models/
│   │   ├── Patient.h
│   │   ├── Doctor.h
│   │   └── TreatmentRoom.h
│   │
│   ├── structures/
│   │   ├── PatientList.h
│   │   ├── MaxHeap.h
│   │   └── DoctorQueue.h
│   │
│   └── modules/
│       ├── PatientManager.h
│       ├── TriageManager.h
│       ├── ResourceManager.h
│       └── HospitalSystem.h
│
├── src/
│   ├── structures/
│   │   ├── PatientList.cpp
│   │   ├── MaxHeap.cpp
│   │   └── DoctorQueue.cpp
│   │
│   ├── modules/
│   │   ├── PatientManager.cpp
│   │   ├── TriageManager.cpp
│   │   └── ResourceManager.cpp
│   │
│   ├── HospitalSystem.cpp
│   └── main.cpp
│
├── tests/
│   └── test_cases.cpp
│
├── data/
│   └── sample_patients.csv
│
├── README.md
└── .gitignore
```

## Folder purposes

  -----------------------------------------------------------------------
  Folder                              What belongs here
  ----------------------------------- -----------------------------------
  `docs/`                             Project overview and project
                                      structure documentation

  `include/models/`                   Shared data definitions for
                                      patients, doctors, and rooms

  `include/structures/`               Declarations of the custom data
                                      structures

  `include/modules/`                  Declarations of the system modules

  `src/structures/`                   Implementations of the custom data
                                      structures

  `src/modules/`                      Implementations of patient, triage,
                                      and resource management

  `tests/`                            Test code for checking the data
                                      structures and system behavior

  `data/`                             Sample input data used by the
                                      program
  -----------------------------------------------------------------------

## File responsibilities

-   `Patient.h`, `Doctor.h`, `TreatmentRoom.h`: Define the information
    stored for each type of object.
-   `PatientList`: Stores and manages patient records using a linked
    list.
-   `MaxHeap`: Organizes waiting patients by calculated priority.
-   `DoctorQueue`: Manages available doctors using a queue.
-   `PatientManager`: Handles patient registration, searching, and
    updates.
-   `TriageManager`: Calculates patient priority and selects the next
    patient.
-   `ResourceManager`: Tracks doctors and rooms and handles their
    allocation and release.
-   `HospitalSystem`: Coordinates the modules and the overall
    patient-treatment workflow.
-   `main.cpp`: Starts the console program and handles the main menu.
-   `test_cases.cpp`: Contains tests for important operations and
    scenarios.

## Important notes

1.  This is the planned structure. Create files when we reach their
    implementation stage; they do not all need to be created
    immediately.
2.  The three proposed core data structures are a linked list, a max
    heap, and a queue. Their final use must be meaningful and justified.
3.  The priority formula will be designed and tested by the group; the
    assignment does not prescribe one.
4.  If implementation reveals that a file is unnecessary or a
    responsibility should be combined, update this tree rather than
    keeping empty or unused files.
