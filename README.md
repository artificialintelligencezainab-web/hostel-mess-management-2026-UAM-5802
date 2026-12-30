# Hostel Mess Management System

Programming Fundamentals (PF GE-303) semester project for managing hostel student records, meal attendance, billing, and monthly reports.

## Student Details
- **Name:** Zainab Ihsan
- **Roll No:** 2026-UAM-5802
- **Course:** PF GE-303

## Project Structure
- `src/` — C++ source and header files
- `students.csv` — Student records (`100`, `101`, `102`, `103`)
- `attendance.csv` — Meal and leave attendance records
- `config.txt` — System configuration settings
- `compile.bat` — Build script for compiling the project
- `reports/` — Generated monthly reports (`bills_2026-12.csv`, `summary_2026-12.txt`)
- `backups/` — Backup files
- `audit_log.txt` — Activity/audit log
- `.gitignore` — Ignored build/data rules

## How to Compile and Run (Windows PowerShell)
1. Open PowerShell in the project folder.
2. Compile using `compile.bat` (or your configured C++ compiler).
3. Run the generated executable and use the menu options to manage attendance and generate reports (`2026-12`).

## Notes
- Data and generated `2026-12` reports are included for grading verification.
- Unneeded build artifacts (`*.o`, `*.exe`) are excluded via `.gitignore`.
