#include "types.h"
#include <cassert>
#include <iostream>

using namespace std;

void runAllTests() {
    Config cfg;
    cfg.breakfastRate = 50.0;
    cfg.lunchRate = 100.0;
    cfg.dinnerRate = 150.0;
    cfg.guestMealRate = 200.0;
    cfg.dailyRebate = 80.0;
    cfg.lateFeePerDay = 20.0;
    cfg.graceDays = 3;
    cfg.holidays[0] = "2026-04-10";
    cfg.holidayCount = 1;

    Student s;
    s.id = 101;
    s.name = "Test Student";
    s.joinDate = "2026-04-01";
    s.feePaid = false;
    s.daysLate = 5;

    MealRecord logs[3];
    logs[0] = {"2026-04-01", 101, true, true, false, 1, false};
    logs[1] = {"2026-04-02", 101, false, false, false, 0, true};
    logs[2] = {"2026-04-10", 101, false, false, false, 0, true};

    BillSummary b = calculateMonthlyBill(s, logs, 3, cfg, "2026-04");
    assert(b.mealsTaken == 2);
    assert(b.guestMeals == 1);
    assert(b.holidayOverlapDays == 1);
    assert(b.effectiveRebateDays == 1);
    assert(b.totalBill == 310.0);

    assert(countActiveDaysInMonth("2026-04-26", "2026-04") == 5);
    assert(countActiveDaysInMonth("2026-05-01", "2026-04") == 0);

    cout << "All assert unit tests passed!\n";
}