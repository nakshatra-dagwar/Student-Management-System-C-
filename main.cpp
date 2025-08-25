#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

// ===============================
// Class Definitions
// ===============================

// Class to store and display student details
class Student {
public:
    int rollNumber;
    string fullName;
    string gender;
    string fatherName;
    string phoneNumber;
    string homeAddress;

    Student(int rollNumber, string fullName, string gender, string fatherName, string phoneNumber, string homeAddress)
        : rollNumber(rollNumber), fullName(fullName), gender(gender), fatherName(fatherName), phoneNumber(phoneNumber), homeAddress(homeAddress) {}

    void display() {
        cout << "Roll Number: " << rollNumber << endl;
        cout << "Full Name: " << fullName << endl;
        cout << "Gender: " << gender << endl;
        cout << "Father's Name: " << fatherName << endl;
        cout << "Phone Number: " << phoneNumber << endl;
        cout << "Home Address: " << homeAddress << endl;
    }
};

// Class to track student fees
class FeeTracker {
public:
    int rollNumber;
    float totalFee;
    float paidFee;

    FeeTracker(int rollNumber, float totalFee, float paidFee)
        : rollNumber(rollNumber), totalFee(totalFee), paidFee(paidFee) {}

    void display() {
        cout << "Total Fee: " << totalFee << endl;
        cout << "Paid Fee: " << paidFee << endl;
        cout << ((paidFee < totalFee) ? "FEE is DUE!!!" : "FEE is PAID") << endl;
    }
};

// Class to store academic records
class Academics {
public:
    int rollNumber;
    int academicYear;
    int semester;
    int marks;
    string course;
    string branch;
    string grade;

    Academics(int rollNumber, string course, string branch, int academicYear, int semester, int marks, string grade)
        : rollNumber(rollNumber), course(course), branch(branch), academicYear(academicYear), semester(semester), marks(marks), grade(grade) {}

    void display() {
        cout << "Course: " << course << endl;
        cout << "Branch: " << branch << endl;
        cout << "Academic Year: " << academicYear << endl;
        cout << "Semester: " << semester << endl;
        cout << "Marks: " << marks << endl;
        cout << "Grade: " << grade << endl;
    }
};

// Class to store admission details
class Admission {
public:
    int rollNumber;
    long int jeeRollNumber;
    string category;
    int admissionYear;

    Admission(int rollNumber, long int jeeRollNumber, string category, int admissionYear)
        : rollNumber(rollNumber), jeeRollNumber(jeeRollNumber), category(category), admissionYear(admissionYear) {}

    void display() {
        cout << "JEE Roll Number: " << jeeRollNumber << endl;
        cout << "Admission Category: " << category << endl;
        cout << "Admission Year: " << admissionYear << endl;
    }
};

// Class to store hostel and mess details
class HostelAndMess {
public:
    int rollNumber;
    int roomNumber;
    string floorNumber;
    string diet;

    HostelAndMess(int rollNumber, int roomNumber, string floorNumber, string diet)
        : rollNumber(rollNumber), roomNumber(roomNumber), floorNumber(floorNumber), diet(diet) {}

    void display() {
        cout << "Room Number: " << roomNumber << endl;
        cout << "Hostel Floor : " << floorNumber << " Floor" << endl;
        cout << "Diet: " << diet << endl;
    }
};

// ===============================
// Student Management System
// ===============================

class StudentManagementSystem {
private:
    vector<Student> students;
    vector<FeeTracker> feeRecords;
    vector<Academics> academicRecords;
    vector<Admission> admissionRecords;
    vector<HostelAndMess> hostelAndMessRecords;

public:
    // Function to calculate grade based on marks
    string calculateGrade(int marks) {
        if (marks == 100) return "S";
        if (marks >= 90) return "A";
        if (marks >= 80) return "B";
        if (marks >= 65) return "C";
        if (marks >= 50) return "D";
        if (marks >= 33) return "E";
        return "F";
    }

    // Generic CSV Reading Function Template
    template <typename T, typename Func>
    void readCSV(const string& filename, vector<T>& records, Func parseLine) {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "Error opening file: " << filename << endl;
            return;
        }
        records.clear();
        string line;
        while (getline(file, line)) {
            if (!line.empty()) records.push_back(parseLine(line));
        }
        file.close();
    }

    // Reading functions
    void readStudents() {
        readCSV("students.csv", students, [](string line) {
            stringstream ss(line);
            string roll, name, gender, father, phone, address;
            getline(ss, roll, ','); getline(ss, name, ','); getline(ss, gender, ',');
            getline(ss, father, ','); getline(ss, phone, ','); getline(ss, address, ',');
            return Student(stoi(roll), name, gender, father, phone, address);
        });
    }

    void readFees() {
        readCSV("fees.csv", feeRecords, [](string line) {
            stringstream ss(line);
            string roll, total, paid;
            getline(ss, roll, ','); getline(ss, total, ','); getline(ss, paid, ',');
            return FeeTracker(stoi(roll), stof(total), stof(paid));
        });
    }

    void readAcademics() {
        readCSV("academics.csv", academicRecords, [](string line) {
            stringstream ss(line);
            string roll, course, branch, year, sem, marks, grade;
            getline(ss, roll, ','); getline(ss, course, ','); getline(ss, branch, ',');
            getline(ss, year, ','); getline(ss, sem, ','); getline(ss, marks, ','); getline(ss, grade, ',');
            return Academics(stoi(roll), course, branch, stoi(year), stoi(sem), stoi(marks), grade);
        });
    }

    void readAdmissions() {
        readCSV("admissions.csv", admissionRecords, [](string line) {
            stringstream ss(line);
            string roll, jee, category, year;
            getline(ss, roll, ','); getline(ss, jee, ','); getline(ss, category, ','); getline(ss, year, ',');
            return Admission(stoi(roll), stol(jee), category, stoi(year));
        });
    }

    void readHostelAndMess() {
        readCSV("hostel_and_mess.csv", hostelAndMessRecords, [](string line) {
            stringstream ss(line);
            string roll, room, floor, diet;
            getline(ss, roll, ','); getline(ss, room, ','); getline(ss, floor, ','); getline(ss, diet, ',');
            return HostelAndMess(stoi(roll), stoi(room), floor, diet);
        });
    }

    // Helper search functions
    template <typename T>
    bool recordExists(const vector<T>& records, int rollNumber) {
        for (const auto& record : records) {
            if (record.rollNumber == rollNumber) return true;
        }
        return false;
    }

    Student searchStudent(int rollNumber) {
        for (auto it = students.rbegin(); it != students.rend(); ++it) {
            if (it->rollNumber == rollNumber) return *it;
        }
        return Student(0, "", "", "", "", "");
    }

    Admission searchAdmissionRecord(int rollNumber) {
        for (auto it = admissionRecords.rbegin(); it != admissionRecords.rend(); ++it) {
            if (it->rollNumber == rollNumber) return *it;
        }
        return Admission(0, 0, "", 0);
    }

    Academics searchAcademicRecord(int rollNumber) {
        for (auto it = academicRecords.rbegin(); it != academicRecords.rend(); ++it) {
            if (it->rollNumber == rollNumber) return *it;
        }
        return Academics(0, "", "", 0, 0, 0, "");
    }

    FeeTracker searchFeeRecord(int rollNumber) {
        for (auto it = feeRecords.rbegin(); it != feeRecords.rend(); ++it) {
            if (it->rollNumber == rollNumber) return *it;
        }
        return FeeTracker(0, 0, 0);
    }

    HostelAndMess searchHostelAndMessRecord(int rollNumber) {
        for (auto it = hostelAndMessRecords.rbegin(); it != hostelAndMessRecords.rend(); ++it) {
            if (it->rollNumber == rollNumber) return *it;
        }
        return HostelAndMess(0, 0, "", "");
    }

    // Function to add student details
    void addStudent(int rollNumber) {
        readStudents(); readAdmissions(); readFees(); readAcademics(); readHostelAndMess();
        string fullName, gender, fatherName, phoneNumber, homeAddress;
        cout << endl << "---------------------------------------------------" << endl;
        cout << "-----------------STUDENT DETAILS-------------------" << endl;
        cin.ignore();
        cout << "Enter Full Name: "; getline(cin, fullName);
        cout << "Enter Gender: "; getline(cin, gender);
        cout << "Enter Father's Name: "; getline(cin, fatherName);
        cout << "Enter Phone Number: "; getline(cin, phoneNumber);
        cout << "Enter Home Address: "; getline(cin, homeAddress);
        Student student(rollNumber, fullName, gender, fatherName, phoneNumber, homeAddress);
        ofstream("students.csv", ios::app) << rollNumber << "," << fullName << "," << gender << "," << fatherName << "," << phoneNumber << "," << homeAddress << endl;
        students.push_back(student);

        string jeeRollStr, admissionYearStr, category;
        cout << endl << "----------------ADMISSION DETAILS------------------" << endl;
        cout << "Enter JEE Roll Number: "; getline(cin, jeeRollStr);
        cout << "Enter Admission Category: "; getline(cin, category);
        cout << "Enter Admission Year: "; getline(cin, admissionYearStr);
        Admission admission(rollNumber, stol(jeeRollStr), category, stoi(admissionYearStr));
        ofstream("admissions.csv", ios::app) << rollNumber << "," << jeeRollStr << "," << category << "," << admissionYearStr << endl;
        admissionRecords.push_back(admission);

        string course, branch, semStr, yearStr, marksStr;
        cout << endl << "----------------ACADEMICS DETAILS------------------" << endl;
        cout << "Enter Course: "; getline(cin, course);
        cout << "Enter Branch: "; getline(cin, branch);
        cout << "Enter Academic Year: "; getline(cin, yearStr);
        cout << "Enter Semester: "; getline(cin, semStr);
        cout << "Enter Marks: "; getline(cin, marksStr);
        int marks = stoi(marksStr);
        Academics academics(rollNumber, course, branch, stoi(yearStr), stoi(semStr), marks, calculateGrade(marks));
        ofstream("academics.csv", ios::app) << rollNumber << "," << course << "," << branch << "," << yearStr << "," << semStr << "," << marksStr << "," << calculateGrade(marks) << endl;
        academicRecords.push_back(academics);

        string totalFeeStr, paidFeeStr;
        cout << endl << "-----------------FEE DETAILS-----------------------" << endl;
        cout << "Enter Total Fee: "; getline(cin, totalFeeStr);
        cout << "Enter Paid Fee: "; getline(cin, paidFeeStr);
        FeeTracker fee(rollNumber, stof(totalFeeStr), stof(paidFeeStr));
        ofstream("fees.csv", ios::app) << rollNumber << "," << totalFeeStr << "," << paidFeeStr << endl;
        feeRecords.push_back(fee);
    }

    // Function to add hostel and mess details
    void addHostelAndMessDetails(int rollNumber) {
        if (!recordExists(students, rollNumber)) {
            cout << "No student found with entered Roll Number." << endl;
            return;
        }
        if (recordExists(hostelAndMessRecords, rollNumber)) {
            cout << "Hostel and mess details for this student already exist." << endl;
            return;
        }
        int roomNumber; string floorNumber, diet;
        cout << endl << "-------------HOSTEL AND MESS DETAILS---------------" << endl;
        cout << "Enter Room Number of Hostel: "; cin >> roomNumber;
        cout << "Enter Floor Number: "; cin >> floorNumber;
        cout << "Enter Diet (Veg or Non-Veg): "; cin >> diet;
        HostelAndMess hm(rollNumber, roomNumber, floorNumber, diet);
        ofstream("hostel_and_mess.csv", ios::app) << rollNumber << "," << roomNumber << "," << floorNumber << "," << diet << endl;
        hostelAndMessRecords.push_back(hm);
    }

    // Search and display all information about a student
    void searchAndDisplay() {
        readStudents(); readAdmissions(); readFees(); readAcademics(); readHostelAndMess();
        int rollNumber;
        cout << "Enter Roll Number of student to search: "; cin >> rollNumber;
        if (!recordExists(students, rollNumber)) {
            cout << "STUDENT NOT FOUND." << endl;
            return;
        }
        Student s = searchStudent(rollNumber);
        cout << endl << "-----------------STUDENT DETAILS-------------------" << endl;
        s.display();
        if (recordExists(admissionRecords, rollNumber)) {
            cout << endl << "----------------ADMISSION DETAILS------------------" << endl;
            searchAdmissionRecord(rollNumber).display();
        }
        if (recordExists(academicRecords, rollNumber)) {
            cout << endl << "----------------ACADEMICS DETAILS------------------" << endl;
            searchAcademicRecord(rollNumber).display();
        }
        if (recordExists(feeRecords, rollNumber)) {
            cout << endl << "-----------------FEE DETAILS-----------------------" << endl;
            searchFeeRecord(rollNumber).display();
        }
        if (recordExists(hostelAndMessRecords, rollNumber)) {
            cout << endl << "-------------HOSTEL AND MESS DETAILS---------------" << endl;
            searchHostelAndMessRecord(rollNumber).display();
        }
    }

    // Main Menu Function
    void mainFunction() {
        int choice;
        do {
            cout << endl << "---------------------------------------------------" << endl;
            cout << "1. Add student and related information\n";
            cout << "2. Search and display student information\n";
            cout << "3. Exit\n";
            cout << "Enter your choice: "; cin >> choice;
            switch (choice) {
                case 1: {
                    int rollNumber; cout << "Enter Roll Number of student: "; cin >> rollNumber;
                    addStudent(rollNumber);
                    addHostelAndMessDetails(rollNumber);
                    break;
                }
                case 2: searchAndDisplay(); break;
                case 3: cout << "Exiting program. Goodbye!" << endl; break;
                default: cout << "Invalid choice. Please enter a valid option." << endl;
            }
        } while (choice != 3);
    }
};

// ===============================
// Main Function
// ===============================

int main() {
    StudentManagementSystem manager;
    manager.mainFunction();
    return 0;
}
