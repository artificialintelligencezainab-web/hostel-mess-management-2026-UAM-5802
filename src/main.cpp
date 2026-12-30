#include "types.h"
#include <iostream>
#include <limits>

using namespace std;

bool isValidDateFormat(const string& d) {
    return d.size() == 10 && d[4] == '-' && d[7] == '-';
}

int readIntInRange(const string& prompt, int minVal, int maxVal) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x && x >= minVal && x <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cout << "Invalid input. Enter a number between " << minVal << " and " << maxVal << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

static int findStudentIndex(const Student students[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (students[i].id == id) return i;
    }
    return -1;
}

int main() {
    ensureDirectories();
    Config cfg;
    loadConfig("config.txt", cfg);

    Student students[MAX_STUDENTS];
    MealRecord logs[MAX_LOGS];

    int studentCount = loadStudents("students.csv", students, MAX_STUDENTS);
    int logCount = loadAttendance("attendance.csv", logs, MAX_LOGS);

    while (true) {
        cout << "\n=== HOSTEL MESS MANAGEMENT SYSTEM ===\n";
        cout << "1. Register Student\n";
        cout << "2. Record Daily Meals / Leave / Guests\n";
        cout << "3. Mark Fee Payment / Late Days\n";
        cout << "4. Generate Monthly Bills (CSV)\n";
        cout << "5. Generate Wastage & Summary Report (TXT)\n";
        cout << "6. Run Unit Tests (assert)\n";
        cout << "0. Save & Exit\n";

        int choice = readIntInRange("Select option: ", 0, 6);

        if (choice == 0) {
            saveStudents("students.csv", students, studentCount);
            saveAttendance("attendance.csv", logs, logCount);
            appendAuditLog("system", "Saved data and exited");
            break;
        }
        else if (choice == 1) {
            if (studentCount >= MAX_STUDENTS) {
                cout << "Student capacity reached.\n";
                continue;
            }
            Student s;
            s.id = readIntInRange("Student ID: ", 1, 999999);
            if (findStudentIndex(students, studentCount, s.id) != -1) {
                cout << "Duplicate ID.\n";
                continue;
            }
            cout << "Full Name: ";
            getline(cin, s.name);
            cout << "Room No: ";
            getline(cin, s.room);
            cout << "Join Date (YYYY-MM-DD): ";
            getline(cin, s.joinDate);
            if (!isValidDateFormat(s.joinDate)) {
                cout << "Invalid date format.\n";
                continue;
            }
            students[studentCount++] = s;
            saveStudents("students.csv", students, studentCount);
            appendAuditLog("mess_staff", "Registered student ID " + to_string(s.id));
            cout << "Student registered.\n";
        }
        else if (choice == 2) {
            if (logCount >= MAX_LOGS) {
                cout << "Attendance log full.\n";
                continue;
            }
            MealRecord r;
            r.studentId = readIntInRange("Student ID: ", 1, 999999);
            if (findStudentIndex(students, studentCount, r.studentId) == -1) {
                cout << "Student not found.\n";
                continue;
            }
            cout << "Date (YYYY-MM-DD): ";
            getline(cin, r.date);
            if (!isValidDateFormat(r.date)) {
                cout << "Invalid date format.\n";
                continue;
            }
            r.onLeave = (readIntInRange("On leave? (1=Yes, 0=No): ", 0, 1) == 1);
            if (!r.onLeave) {
                r.breakfast = (readIntInRange("Breakfast (1=Yes, 0=No): ", 0, 1) == 1);
                r.lunch     = (readIntInRange("Lunch (1=Yes, 0=No): ", 0, 1) == 1);
                r.dinner    = (readIntInRange("Dinner (1=Yes, 0=No): ", 0, 1) == 1);
            }
            r.guestMeals = readIntInRange("Guest meals count: ", 0, 20);

            logs[logCount++] = r;
            saveAttendance("attendance.csv", logs, logCount);
            appendAuditLog("mess_committee", "Logged meals for ID " + to_string(r.studentId) + " on " + r.date);
            cout << "Record saved.\n";
        }
        else if (choice == 3) {
            int id = readIntInRange("Student ID: ", 1, 999999);
            int idx = findStudentIndex(students, studentCount, id);
            if (idx == -1) {
                cout << "Student not found.\n";
                continue;
            }
            students[idx].feePaid = (readIntInRange("Fee paid? (1=Yes, 0=No): ", 0, 1) == 1);
            students[idx].daysLate = students[idx].feePaid ? 0 : readIntInRange("Days late: ", 0, 60);
            saveStudents("students.csv", students, studentCount);
            appendAuditLog("accounts", "Updated fee status for ID " + to_string(id));
            cout << "Fee status updated.\n";
        }
        else if (choice == 4) {
            string ym;
            cout << "Enter Month (YYYY-MM): ";
            getline(cin, ym);

            BillSummary bills[MAX_STUDENTS];
            for (int i = 0; i < studentCount; i++) {
                bills[i] = calculateMonthlyBill(students[i], logs, logCount, cfg, ym);
                cout << "ID " << bills[i].studentId << " | " << bills[i].name
                     << " | Total: " << bills[i].totalBill << "\n";
            }
            string outPath = "reports/bills_" + ym + ".csv";
            if (exportMonthlyBillsCSV(outPath, bills, studentCount, ym)) {
                cout << "Exported to " << outPath << "\n";
            }
        }
        else if (choice == 5) {
            string ym;
            cout << "Enter Month (YYYY-MM): ";
            getline(cin, ym);
            string outPath = "reports/summary_" + ym + ".txt";
            if (exportWastageReportTXT(outPath, logs, logCount, cfg, ym)) {
                cout << "Exported to " << outPath << "\n";
            }
        }
        else if (choice == 6) {
            runAllTests();
        }
    }
    return 0;
}