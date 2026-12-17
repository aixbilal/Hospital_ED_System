# Hospital ED System Project Tree

```text
Hospital_ED_System/
├── .gitignore
├── data/                         (currently empty)
├── docs/
│   ├── diagrams/
│   │   ├── hospital-ed-system-architecture.html
│   │   ├── hospital-ed-system-architecture.json
│   │   ├── hospital-ed-system-architecture.svg
│   │   ├── hospital-ed-patient-processing-workflow-landscape.html
│   │   ├── hospital-ed-patient-processing-workflow-landscape.json
│   │   ├── hospital-ed-patient-processing-workflow-landscape-final.svg
│   │   ├── report-doctor-queue-illustration.svg
│   │   ├── report-max-heap-illustration.svg
│   │   └── report-patient-list-illustration.svg
│   ├── reports/
│   │   ├── Project Report.docx
│   │   ├── Project Report.md
│   │   └── Project Report.pdf
│   ├── Project Overview.md
│   └── Project Tree.md
├── include/
│   ├── models/
│   │   ├── Doctor.h
│   │   ├── Patient.h
│   │   └── TreatmentRoom.h
│   ├── modules/
│   │   ├── HospitalSystem.h
│   │   ├── PatientManager.h
│   │   ├── ResourceManager.h
│   │   └── TriageManager.h
│   └── structures/
│       ├── DoctorQueue.h
│       ├── MaxHeap.h
│       └── PatientList.h
├── src/
│   ├── modules/
│   │   ├── HospitalSystem.cpp
│   │   ├── PatientManager.cpp
│   │   ├── ResourceManager.cpp
│   │   └── TriageManager.cpp
│   └── structures/
│       ├── DoctorQueue.cpp
│       ├── MaxHeap.cpp
│       └── PatientList.cpp
├── tests/
│   ├── hospital_system_test.cpp
│   ├── large_input_test.cpp
│   ├── modules_header_test.cpp
│   ├── patient_manager_test.cpp
│   ├── resource_manager_test.cpp
│   ├── structures_test.cpp
│   └── triage_manager_test.cpp
├── main.cpp
└── README.md
```

Executable files created by the build commands are local build artifacts and are not included in this source tree. The `.git` folder is omitted from this source tree.

## Responsibilities

- `include/models/` defines the patient, doctor, and treatment-room records.
- `include/structures/` and `src/structures/` declare and implement the linked list, max heap, and linked queue.
- `include/modules/` and `src/modules/` coordinate patient registration, triage, resources, and treatment flow.
- `main.cpp` provides the console menu and input handling.
- `tests/` contains seven independent test programs.
- `docs/` contains the project overview, reports, final diagrams, and this file tree.
- `data/` exists but currently contains no files.
- `README.md` contains build, run, and test instructions.
- `.gitignore` excludes local build outputs from version control.
