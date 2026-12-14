# Hospital Emergency Department Patient Flow System

## 1. Project Overview

This project is a C++ program that simulates patient flow in a hospital
emergency department. It manages arriving patients, decides who should
receive treatment next, and assigns available doctors and treatment
rooms.

The focus is on solving patient prioritization and resource allocation
using data structures and algorithms.

## 2. Problem

Patients have different levels of urgency. Treating everyone only in
arrival order may delay critical patients. However, always selecting
newly arrived critical patients may cause others to wait too long.

The hospital also has a limited number of doctors and treatment rooms.
The system must make sensible decisions when resources are limited or
become unavailable.

## 3. Main Functions

The program should: - Register patients and store their information. -
Maintain each patient's ID, arrival time, severity, treatment
requirement, priority, waiting time, and status. - Calculate and update
priority using severity and waiting time. - Select the next patient for
treatment. - Track doctor and treatment-room availability. - Assign an
available doctor and room to a patient. - Update patient and resource
status when treatment starts and finishes. - Respond to changes, such as
a patient's condition deteriorating or a doctor or room becoming
unavailable.

## 4. Main Patient Flow

1.  A patient arrives and is registered.
2.  The system stores the patient's details.
3.  The system calculates the patient's priority.
4.  When a doctor and room are available, the system selects the next
    patient.
5.  Treatment starts and the patient's status is updated.
6.  When treatment finishes, the doctor and room become available again.
7.  The system checks the waiting patients and continues.

## 5. Main Challenge

The central algorithmic task is to decide treatment order by
balancing: - **Severity:** more serious conditions need urgent
attention. - **Waiting time:** patients who have waited longer must not
be neglected.

The assignment does not provide a fixed priority formula. The group must
design, test, and explain its own approach.

## 6. Data Structures and Course Requirements

The group must meaningfully use at least three different data
structures. Core data structures and algorithms must be implemented by
the students, not replaced with ready-made implementations.

The selected structures must support the actual work of the system and
be justified in the final report. The exact choices will be made during
the design stage.

## 7. Testing and Final Goal

Test the program with normal cases, boundary cases, larger patient
datasets, and changing conditions, including: - A critical patient
arrives. - A waiting patient's condition deteriorates. - Several
patients have equal severity. - A patient has waited for an excessive
time. - A doctor becomes available or unavailable. - A treatment room
becomes unavailable.

The goal is a working C++ program whose decisions can be explained,
tested, and modified during the instructor's evaluation.

## 8. Project Scope

This is a data structures and algorithms project, not a large
hospital-management application. A simple console interface is
sufficient. The main focus is the priority algorithm, data structures,
resource allocation, correctness, and the group's understanding of the
implementation.
