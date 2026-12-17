# Hospital Emergency Department Patient Flow System

A C++17 console application for the CSC211 Data Structures course project. It registers patients, prioritizes the waiting list, and assigns an available doctor and treatment room.

## Requirements

- A C++17 compiler such as `g++`.
- Windows PowerShell, Linux, or macOS terminal.

## Build

Run from the project root:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude main.cpp src/modules/PatientManager.cpp src/modules/TriageManager.cpp src/modules/ResourceManager.cpp src/modules/HospitalSystem.cpp src/structures/DoctorQueue.cpp src/structures/MaxHeap.cpp src/structures/PatientList.cpp -o hospital_system
```

## Run

On Linux/macOS:

```bash
./hospital_system
```

On Windows PowerShell (with MinGW g++):

```powershell
 g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude main.cpp src/modules/PatientManager.cpp src/modules/TriageManager.cpp src/modules/ResourceManager.cpp src/modules/HospitalSystem.cpp src/structures/DoctorQueue.cpp src/structures/MaxHeap.cpp src/structures/PatientList.cpp -o hospital_system.exe
 .\hospital_system.exe
```

## Tests

Each file in `tests/` is a separate program. Compile a test with the implementation source files it uses, then run the generated executable. The project report describes the coverage and limitations of each test.

See [`Project Overview.md`](docs/Project%20Overview.md) and [`Project Report.md`](docs/reports/Project%20Report.md) for design, algorithms, complexity, test results, and known limitations.
