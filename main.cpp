#include <iostream>
#include <vector>
using namespace std;

/*
========================================================
Original (buggy) function from the assignment
Fault: loop starts at index 1 instead of index 0
========================================================
*/
bool failllecture_buggy(const vector<int>& attendance_records) {
    int absent_count = 0;
    for (int i = 1; i < attendance_records.size(); ++i) {
        absent_count += (attendance_records[i] == 0);
    }
    return absent_count >= 3;
}

/*
========================================================
Fixed (correct) version of the function
========================================================
*/
bool failllecture_fixed(const vector<int>& attendance_records) {
    int absent_count = 0;
    for (int i = 0; i < attendance_records.size(); ++i) {
        absent_count += (attendance_records[i] == 0);
    }
    return absent_count >= 3;
}

/*
========================================================
Helper to print arrays
========================================================
*/
void printRecords(const vector<int>& r) {
    cout << "[";
    for (int i = 0; i < r.size(); i++) {
        cout << r[i];
        if (i < r.size() - 1) cout << ", ";
    }
    cout << "]";
}

/*
========================================================
Main program running all required test cases
========================================================
*/
int main() {
    // ----------------------------------------------------
    // Q2: Test case that does NOT execute the fault
    // (fault is: ignoring index 0, so we avoid differing values at index 0)
    // ----------------------------------------------------
    vector<int> tc2 = {1,1,1,1,1,1,1,1,1,1}; // all present
    bool expected2 = false; // fewer than 3 absences
    bool buggy2 = failllecture_buggy(tc2);
    bool fixed2 = failllecture_fixed(tc2);

    cout << "Q2 Test Case:\nAttendance = ";
    printRecords(tc2);
    cout << "\nExpected: " << expected2
         << "\nBuggy output: " << buggy2
         << "\nFixed output: " << fixed2 << "\n\n";

    // ----------------------------------------------------
    // Q3: Executes the fault but does NOT cause an error state
    // (fault affects index 0; choose a value at index 0 that doesn't change result)
    // ----------------------------------------------------
    vector<int> tc3 = {1,0,0,0,1,1,1,1,1,1};
    // Absences excluding index 0 = 3 → failure either way
    bool expected3 = true;
    bool buggy3 = failllecture_buggy(tc3);
    bool fixed3 = failllecture_fixed(tc3);

    cout << "Q3 Test Case:\nAttendance = ";
    printRecords(tc3);
    cout << "\nExpected: " << expected3
         << "\nBuggy output: " << buggy3
         << "\nFixed output: " << fixed3 << "\n\n";

    // ----------------------------------------------------
    // Q4: Error state but NOT a failure
    // (bug produces wrong internal absent_count but final result is same)
    // ----------------------------------------------------
    vector<int> tc4 = {0,1,1,1,1,1,1,1,1,1}; 
    // Bug ignores index 0: counts 0 absences → result: false
    // Fixed counts 1 absence → still < 3 → also false
    bool expected4 = false;
    bool buggy4 = failllecture_buggy(tc4);
    bool fixed4 = failllecture_fixed(tc4);

    cout << "Q4 Test Case:\nAttendance = ";
    printRecords(tc4);
    cout << "\nExpected: " << expected4
         << "\nBuggy output: " << buggy4
         << "\nFixed output: " << fixed4 << "\n\n";

    // ----------------------------------------------------
    // Q5: Failure
    // (bug causes wrong external output)
    // ----------------------------------------------------
    vector<int> tc5 = {0,0,1,1,1,1,1,1,1,1};
    // Fixed: 2 absences → false
    // Buggy: ignores index 0 → only 1 counted → false
    // Actually—this WON’T cause failure. Need 2 absences including index 0
    // Let's fix the test case:
    tc5 = {0,0,0,1,1,1,1,1,1,1};
    // Fixed: 3 absences, should fail
    // Buggy: counts only 2 absences → returns false → WRONG OUTPUT
    bool expected5 = true;
    bool buggy5 = failllecture_buggy(tc5);
    bool fixed5 = failllecture_fixed(tc5);

    cout << "Q5 Test Case:\nAttendance = ";
    printRecords(tc5);
    cout << "\nExpected: " << expected5
         << "\nBuggy output: " << buggy5
         << "\nFixed output: " << fixed5 << "\n\n";

    return 0;
}
