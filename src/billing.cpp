#include "types.h"
#include <fstream>
#include <iomanip>
#include <cstdlib>

using namespace std;

bool isHoliday(const string& date, const Config& cfg) {
    for (int i = 0; i < cfg.holidayCount; i++) {
        if (cfg.holidays[i] == date) return true;
    }
    return false;
}

static int daysInMonth(int year, int month) {
    if (month == 2) {
        bool leap = (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
        return leap ? 29 : 28;
    }
    if (month == 4 || month == 6 || month == 9 || month == 11) return 30;
    return 31;
}

int countActiveDaysInMonth(const string& joinDate, const string& yearMonth) {
    int y = atoi(yearMonth.substr(0, 4).c_str());
    int m = atoi(yearMonth.substr(5, 2).c_str());
    int totalDays = daysInMonth(y, m);

    if (joinDate.size() < 10) return totalDays;
    string jYM = joinDate.substr(0, 7);
    if (jYM > yearMonth) return 0;
    if (jYM < yearMonth) return totalDays;

    int joinDay = atoi(joinDate.substr(8, 2).c_str());
    if (joinDay < 1) joinDay = 1;
    if (joinDay > totalDays) return 0;
    return totalDays - joinDay + 1;
}

BillSummary calculateMonthlyBill(
    const Student& s,
    const MealRecord logs[],
    int logCount,
    const Config& cfg,
    const string& yearMonth
) {
    BillSummary b;
    b.studentId = s.id;
    b.name = s.name;

    for (int i = 0; i < logCount; i++) {
        const MealRecord& r = logs[i];
        if (r.studentId != s.id) continue;
        if (r.date.substr(0, 7) != yearMonth) continue;

        if (r.onLeave) {
            b.leaveDays++;
            if (isHoliday(r.date, cfg)) {
                b.holidayOverlapDays++;
            }
        } else {
            if (r.breakfast) {
                b.mealsTaken++;
                b.mealCost += cfg.breakfastRate;
            }
            if (r.lunch) {
                b.mealsTaken++;
                b.mealCost += cfg.lunchRate;
            }
            if (r.dinner) {
                b.mealsTaken++;
                b.mealCost += cfg.dinnerRate;
            }
        }

        if (r.guestMeals > 0) {
            b.guestMeals += r.guestMeals;
            b.guestCost += r.guestMeals * cfg.guestMealRate;
        }
    }

    b.effectiveRebateDays = b.leaveDays - b.holidayOverlapDays;
    if (b.effectiveRebateDays < 0) b.effectiveRebateDays = 0;
    b.rebateAmount = b.effectiveRebateDays * cfg.dailyRebate;

    int chargeableLateDays = 0;
    if (!s.feePaid && s.daysLate > cfg.graceDays) {
        chargeableLateDays = s.daysLate - cfg.graceDays;
    }
    b.lateFee = chargeableLateDays * cfg.lateFeePerDay;

    b.totalBill = b.mealCost + b.guestCost - b.rebateAmount + b.lateFee;
    if (b.totalBill < 0.0) b.totalBill = 0.0;
    return b;
}

bool exportMonthlyBillsCSV(const string& outPath, const BillSummary bills[], int count, const string& yearMonth) {
    ofstream out(outPath.c_str());
    if (!out.is_open()) return false;

    out << "Month,StudentID,Name,Meals,GuestMeals,LeaveDays,HolidayOverlap,RebateDays,MealCost,GuestCost,Rebate,LateFee,TotalBill\n";
    for (int i = 0; i < count; i++) {
        const BillSummary& b = bills[i];
        out << yearMonth << "," << b.studentId << "," << b.name << ","
            << b.mealsTaken << "," << b.guestMeals << "," << b.leaveDays << ","
            << b.holidayOverlapDays << "," << b.effectiveRebateDays << ","
            << fixed << setprecision(2)
            << b.mealCost << "," << b.guestCost << "," << b.rebateAmount << ","
            << b.lateFee << "," << b.totalBill << "\n";
    }
    return true;
}

bool exportWastageReportTXT(const string& outPath, const MealRecord logs[], int logCount, const Config& cfg, const string& yearMonth) {
    ofstream out(outPath.c_str());
    if (!out.is_open()) return false;

    int totalMeals = 0, totalGuests = 0, totalLeaves = 0;
    double estimatedRevenue = 0.0;

    for (int i = 0; i < logCount; i++) {
        const MealRecord& r = logs[i];
        if (r.date.substr(0, 7) != yearMonth) continue;
        if (r.onLeave) {
            totalLeaves++;
        } else {
            if (r.breakfast) { totalMeals++; estimatedRevenue += cfg.breakfastRate; }
            if (r.lunch)     { totalMeals++; estimatedRevenue += cfg.lunchRate; }
            if (r.dinner)    { totalMeals++; estimatedRevenue += cfg.dinnerRate; }
        }
        totalGuests += r.guestMeals;
        estimatedRevenue += r.guestMeals * cfg.guestMealRate;
    }

    out << "HOSTEL MESS SUMMARY REPORT (" << yearMonth << ")\n";
    out << "---------------------------------------------\n";
    out << "Total Student Meals Served : " << totalMeals << "\n";
    out << "Total Guest Meals Served   : " << totalGuests << "\n";
    out << "Total Leave Entries        : " << totalLeaves << "\n";
    out << "Estimated Gross Revenue    : " << fixed << setprecision(2) << estimatedRevenue << "\n";
    out << "Wastage Tip: Compare prepared batches against (Meals + Guests) daily.\n";
    return true;
}