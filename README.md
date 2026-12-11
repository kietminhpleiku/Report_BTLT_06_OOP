# Composition over Inheritance — C++ Source Code

- **Student Name:** Đặng Tuấn Kiệt
- **Student ID:** 25120085
- **Course:** Phương pháp lập trình hướng đối tượng (Object-Oriented Programming)

## Repository / Archive Structure

Each source file corresponds directly to the sections in the report:

1. `part2_ex1_notification_system.cpp` — **Part 2 (Section 2.1.4):** Notification System combining the Strategy (`Channel`) and Decorator (`ChannelDecorator`) patterns for runtime behavior composition.
2. `part3_case_study_inheritance.cpp` — **Part 3 (Section 3.2.1):** Problematic inheritance implementation (`CountingSet : public Set`) demonstrating the Fragile Base Class double-counting bug.
3. `part3_case_study_composition.cpp` — **Part 3 (Section 3.2.3):** Refactored composition implementation (`CountingSet` wrapping `unique_ptr<ISet>`) resolving the double-counting defect.

## Prerequisites

- A C++ compiler supporting **C++14 or newer** (e.g., `g++` or `clang++`).

## How to Build and Run

Open a terminal in this directory and run the following commands:

### 1. Part 2 – Example 1: Notification System
```bash
g++ -std=c++17 -Wall -Wextra part2_ex1_notification_system.cpp -o part2_ex1_notification_system
./part2_ex1_notification_system
```
**Expected Output:**
```text
Name: Đặng Tuấn Kiệt | ID: 25120085
[EMAIL] to an@example.com: hello
[SMS]   to 0901234567: !!! URGENT !!! server down
(log) sending to device-42
[PUSH]  to device-42: !!! URGENT !!! <enc>def abc
```

### 2. Part 3 – Case Study (Inheritance Version)
```bash
g++ -std=c++17 -Wall -Wextra part3_case_study_inheritance.cpp -o part3_case_study_inheritance
./part3_case_study_inheritance
```
**Expected Output:**
```text
Name: Đặng Tuấn Kiệt | ID: 25120085
Elements added   : 3
Expected count   : 3
Actual count     : 6
```

### 3. Part 3 – Case Study (Refactored Composition Version)
```bash
g++ -std=c++17 -Wall -Wextra part3_case_study_composition.cpp -o part3_case_study_composition
./part3_case_study_composition
```
**Expected Output:**
```text
Name: Đặng Tuấn Kiệt | ID: 25120085
Elements added   : 3
Expected count   : 3
Actual count     : 3
```
