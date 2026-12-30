#ifndef TYPES_H
#define TYPES_H

#include <string>

const int MAX_STUDENTS = 200;
const int MAX_LOGS = 5000;
const int MAX_HOLIDAYS = 60;

struct Config {
    double breakfastRate = 60.0;
    double lunchRate = 150.0;
    double dinnerRate = 180.0;
    double guestMealRate = 220.0;
    double dailyRebate = 100.0;
    double lateFeePerDay = 50.0;
    int graceDays = 5;
    std::string holidays[MAX_HOLIDAYS];
    int holidayCount = 0;
};

struct Student {
    int id = 0;
    std::string name;
    std::string room;
    std::string joinDate;     // YYYY-MM-DD
    bool active = true;
    bool feePaid = false;
    int daysLate = 0;
};

struct MealRecord {
    std::string date;         // YYYY-MM-DD
    int studentId = 0;
    bool breakfast = false;
    bool lunch = false;
    bool dinner = false;
    int guestMeals = 0;
    bool onLeave = false;
};

struct BillSummary {
    int studentId = 0;
    std::string name;
    int mealsTaken = 0;
    int guestMeals = 0;
    int leaveDays = 0;
    int holidayOverlapDays = 0;
    int effectiveRebateDays = 0;
    double mealCost = 0.0;
    double guestCost = 0.0;
    double rebateAmount = 0.0;
    double lateFee = 0.0;
    double totalBill = 0.0;
};

// File I/O & Audit
void ensureDirectories();
void writeDefaultConfig(const std::string& path);
bool loadConfig(const std::string& path, Config& cfg);
void appendAuditLog(const std::string& actor, const std::string& action);
void createBackup(const std::string& sourcePath, const std::string& backupName);

int loadStudents(const std::string& path, Student students[], int maxCount);
bool saveStudents(const std::string& path, const Student students[], int count);

int loadAttendance(const std::string& path, MealRecord logs[], int maxCount);
bool saveAttendance(const std::string& path, const MealRecord logs[], int count);

// Billing & Reports
bool isHoliday(const std::string& date, const Config& cfg);
int countActiveDaysInMonth(const std::string& joinDate, const std::string& yearMonth);
BillSummary calculateMonthlyBill(
    const Student& s,
    const MealRecord logs[],
    int logCount,
    const Config& cfg,
    const std::string& yearMonth
);
bool exportMonthlyBillsCSV(const std::string& outPath, const BillSummary bills[], int count, const std::string& yearMonth);
bool exportWastageReportTXT(const std::string& outPath, const MealRecord logs[], int logCount, const Config& cfg, const std::string& yearMonth);

// Input helpers
int readIntInRange(const std::string& prompt, int minVal, int maxVal);
bool isValidDateFormat(const std::string& d);

// Tests
void runAllTests();

#endif