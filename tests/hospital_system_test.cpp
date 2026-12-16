#include <iostream>
#include "../include/modules/HospitalSystem.h"

bool check(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        return false;
    }
    return true;
}

int main() {
    HospitalSystem hospital;
    Patient patient;

    if (!check(hospital.addDoctor(Doctor(201, "Ali Khan", false)), "register unavailable doctor") ||
        !check(!hospital.addDoctor(Doctor(201, "Duplicate", true)), "reject duplicate doctor") ||
        !check(!hospital.addDoctor(Doctor(0, "Invalid", true)), "reject invalid doctor") ||
        !check(hospital.addTreatmentRoom(TreatmentRoom(301, true)), "register room") ||
        !check(!hospital.addTreatmentRoom(TreatmentRoom(301, true)), "reject duplicate room") ||
        !check(!hospital.addTreatmentRoom(TreatmentRoom(0, true)), "reject invalid room") ||
        !check(hospital.registerPatient(Patient(101, 10, 3, "Emergency", 0.0, 0, "Waiting")), "register patient 101") ||
        !check(hospital.registerPatient(Patient(102, 10, 5, "Emergency", 0.0, 0, "Waiting")), "register patient 102") ||
        !check(!hospital.registerPatient(Patient(101, 13, 1, "Duplicate", 0.0, 0, "Waiting")), "reject duplicate patient") ||
        !check(hospital.updatePatientSeverity(101, 5), "update patient severity") ||
        !check(!hospital.updatePatientSeverity(101, 6), "reject invalid severity")) {
        return 1;
    }

    hospital.processNextPatient(20);
    if (!check(hospital.getPatient(101, patient) && patient.status == "Waiting", "wait when doctor unavailable") ||
        !check(hospital.setDoctorAvailability(999, true) == false, "reject unknown doctor ID") ||
        !check(hospital.setDoctorAvailability(201, true), "make doctor available")) {
        return 1;
    }

    hospital.processNextPatient(20);
    if (!check(hospital.getPatient(101, patient) && patient.status == "In Treatment", "select lower ID at equal priority") ||
        !check(hospital.getPatient(102, patient) && patient.status == "Waiting", "keep other patient waiting") ||
        !check(!hospital.setDoctorAvailability(201, true), "do not mark occupied doctor available") ||
        !check(!hospital.setTreatmentRoomAvailability(301, true), "do not mark occupied room available")) {
        return 1;
    }

    hospital.completeTreatment(999);
    if (!check(hospital.getPatient(101, patient) && patient.status == "In Treatment", "ignore nonexistent treatment completion")) {
        return 1;
    }

    hospital.completeTreatment(101);
    if (!check(hospital.getPatient(101, patient) && patient.status == "Completed", "complete first treatment") ||
        !check(hospital.setDoctorAvailability(201, false), "mark doctor unavailable") ||
        !check(hospital.setTreatmentRoomAvailability(301, false), "mark room unavailable")) {
        return 1;
    }

    if (!check(hospital.setDoctorAvailability(201, true), "make doctor available with room unavailable")) {
        return 1;
    }
    hospital.processNextPatient(25);
    if (!check(hospital.getPatient(102, patient) && patient.status == "Waiting", "wait when room unavailable") ||
        !check(hospital.setTreatmentRoomAvailability(301, true), "make room available again")) {
        return 1;
    }

    hospital.processNextPatient(25);
    if (!check(hospital.getPatient(102, patient) && patient.status == "In Treatment", "reuse resources") ||
        !check(!hospital.setDoctorAvailability(201, false), "do not disable occupied doctor")) {
        return 1;
    }

    hospital.completeTreatment(102);
    if (!check(hospital.getPatient(102, patient) && patient.status == "Completed", "complete second treatment")) {
        return 1;
    }

    HospitalSystem waitingHospital;
    if (!check(waitingHospital.addDoctor(Doctor(401, "Dr. Test", true)), "register starvation test doctor") ||
        !check(waitingHospital.addTreatmentRoom(TreatmentRoom(501, true)), "register starvation test room") ||
        !check(waitingHospital.registerPatient(Patient(601, 0, 1, "General Care", 0.0, 0, "Waiting")), "register long-waiting patient") ||
        !check(waitingHospital.registerPatient(Patient(602, 59, 5, "Emergency Care", 0.0, 0, "Waiting")), "register new critical patient")) {
        return 1;
    }

    waitingHospital.processNextPatient(60);
    if (!check(waitingHospital.getPatient(601, patient) && patient.status == "In Treatment", "apply maximum waiting-time priority") ||
        !check(waitingHospital.getPatient(602, patient) && patient.status == "Waiting", "keep newer critical patient waiting behind aged patient")) {
        return 1;
    }

    std::cout << "Hospital system integration tests passed.\n";
    return 0;
}
