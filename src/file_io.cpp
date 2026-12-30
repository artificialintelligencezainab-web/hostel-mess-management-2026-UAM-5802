#include "types.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>

using namespace std;

void ensureDirectories() {
#ifdef _WIN32
    system("if not exist backups mkdir backups");
    system("if not exist reports mkdir reports");
#else
    system("mkdir -p backups reports");
#endif
}

void writeDefaultConfig(const string& path) {
    ofstream out(path.c_str());
    out << "breakfast_rate=60\n";
    out << "lunch_rate=150\n";
    out << "dinner_rate=180\n";
    out << "guest_meal_rate=220\n";
    out << "daily_rebate=100\n";
    out << "late_fee_per_day=50\n";
    out << "grace_days=5\n";
    out << "holiday_dates=2026-03-23,2026-05-01\n";
}

static string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

bool loadConfig(const string& path, Config& cfg) {
    ifstream in(path.c_str());
    if (!in.is_open()) {
        writeDefaultConfig(path);
        in.open(path.c_str());
        if (!in.is_open()) return false;
    }

    string line;
    while (getline(in, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;

        size_t eq = line.find('=');
        if (eq == string::npos) continue;

        string key = trim(line.substr(0, eq));
        string val = trim(line.substr(eq + 1));

        if (key == "breakfast_rate") cfg.breakfastRate = atof(val.c_str());
        else if (key == "lunch_rate") cfg.lunchRate = atof(val.c_str());
        else if (key == "dinner_rate") cfg.dinnerRate = atof(val.c_str());
        else if (key == "guest_meal_rate") cfg.guestMealRate = atof(val.c_str());
        else if (key == "daily_rebate") cfg.dailyRebate = atof(val.c_str());
        else if (key == "late_fee_per_day") cfg.lateFeePerDay = atof(val.c_str());
        else if (key == "grace_days") cfg.graceDays = atoi(val.c_str());
        else if (key == "holiday_dates") {
            cfg.holidayCount = 0;
            stringstream ss(val);
            string item;
            while (getline(ss, item, ',') && cfg.holidayCount < MAX_HOLIDAYS) {
                item = trim(item);
                if (!item.empty()) {
                    cfg.holidays[cfg.holidayCount++] = item;
                }
            }
        }
    }
    return true;
}

void appendAuditLog(const string& actor, const string& action) {
    ofstream out("audit_log.txt", ios::app);
    if (out.is_open()) {
        out << "[" << actor << "] " << action << "\n";
    }
}

void createBackup(const string& sourcePath, const string& backupName) {
    ifstream in(sourcePath.c_str(), ios::binary);
    if (!in.is_open()) return;
    ofstream out(("backups/" + backupName).c_str(), ios::binary);
    out << in.rdbuf();
}

int loadStudents(const string& path, Student students[], int maxCount) {
    ifstream in(path.c_str());
    if (!in.is_open()) return 0;

    string line;
    int count = 0;
    while (getline(in, line) && count < maxCount) {
        line = trim(line);
        if (line.empty()) continue;

        stringstream ss(line);
        string f1, f2, f3, f4, f5, f6, f7;
        if (!getline(ss, f1, ',')) continue;
        if (!getline(ss, f2, ',')) continue;
        if (!getline(ss, f3, ',')) continue;
        if (!getline(ss, f4, ',')) continue;
        if (!getline(ss, f5, ',')) continue;
        if (!getline(ss, f6, ',')) continue;
        getline(ss, f7, ',');

        Student s;
        s.id = atoi(f1.c_str());
        s.name = f2;
        s.room = f3;
        s.joinDate = f4;
        s.active = (atoi(f5.c_str()) != 0);
        s.feePaid = (atoi(f6.c_str()) != 0);
        s.daysLate = atoi(f7.c_str());

        if (s.id > 0) {
            students[count++] = s;
        }
    }
    return count;
}

bool saveStudents(const string& path, const Student students[], int count) {
    createBackup(path, "students_backup.csv");
    ofstream out(path.c_str());
    if (!out.is_open()) return false;

    for (int i = 0; i < count; i++) {
        const Student& s = students[i];
        out << s.id << "," << s.name << "," << s.room << "," << s.joinDate << ","
            << (s.active ? 1 : 0) << "," << (s.feePaid ? 1 : 0) << "," << s.daysLate << "\n";
    }
    return true;
}

int loadAttendance(const string& path, MealRecord logs[], int maxCount) {
    ifstream in(path.c_str());
    if (!in.is_open()) return 0;

    string line;
    int count = 0;
    while (getline(in, line) && count < maxCount) {
        line = trim(line);
        if (line.empty()) continue;

        stringstream ss(line);
        string f1, f2, f3, f4, f5, f6, f7;
        if (!getline(ss, f1, ',')) continue;
        if (!getline(ss, f2, ',')) continue;
        if (!getline(ss, f3, ',')) continue;
        if (!getline(ss, f4, ',')) continue;
        if (!getline(ss, f5, ',')) continue;
        if (!getline(ss, f6, ',')) continue;
        getline(ss, f7, ',');

        MealRecord r;
        r.date = f1;
        r.studentId = atoi(f2.c_str());
        r.breakfast = (atoi(f3.c_str()) != 0);
        r.lunch = (atoi(f4.c_str()) != 0);
        r.dinner = (atoi(f5.c_str()) != 0);
        r.guestMeals = atoi(f6.c_str());
        r.onLeave = (atoi(f7.c_str()) != 0);

        if (r.studentId > 0 && isValidDateFormat(r.date)) {
            logs[count++] = r;
        }
    }
    return count;
}

bool saveAttendance(const string& path, const MealRecord logs[], int count) {
    createBackup(path, "attendance_backup.csv");
    ofstream out(path.c_str());
    if (!out.is_open()) return false;

    for (int i = 0; i < count; i++) {
        const MealRecord& r = logs[i];
        out << r.date << "," << r.studentId << ","
            << (r.breakfast ? 1 : 0) << ","
            << (r.lunch ? 1 : 0) << ","
            << (r.dinner ? 1 : 0) << ","
            << r.guestMeals << ","
            << (r.onLeave ? 1 : 0) << "\n";
    }
    return true;
}