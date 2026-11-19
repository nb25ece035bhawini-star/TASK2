
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
#include <iterator>
#include <limits>
#include <stdexcept>

using namespace std;

// BASE CLASS
class Student {
private:
    string name, usn;

public:
    Student(string n, string u) : name(n), usn(u) {}

    string getName() const { return name; }
    string getUSN() const { return usn; }

    virtual void display() const {
        cout << "Name: " << name << "\nUSN: " << usn << endl;
    }

    virtual ~Student() {}
};

// DERIVED CLASS
class Result : public Student {
private:
    double marks;

public:
    Result(string n, string u, double m) : Student(n, u), marks(m) {
        if (m < 0 || m > 100)
            throw invalid_argument("Marks must be between 0 and 100.");
    }

    double getMarks() const { return marks; }

    string getStatus() const {
        return marks >= 40 ? "PASS" : "FAIL";
    }

    // Function overriding
    void display() const override {
        cout << "Name   : " << getName()
             << "\nUSN    : " << getUSN()
             << "\nMarks  : " << fixed << setprecision(2) << marks
             << "/100\nResult : " << getStatus() << endl;
    }
};

// ADD STUDENT
void addStudent(vector<Result>& records) {
    string name, usn;
    double marks;

    cout << "Enter name: ";
    getline(cin >> ws, name);

    cout << "Enter USN: ";
    getline(cin, usn);

    if (name.empty() || usn.empty())
        throw invalid_argument("Name and USN cannot be empty.");

    // Check duplicate USN using STL and lambda
    if (any_of(records.begin(), records.end(),
        [&usn](const Result& r) { return r.getUSN() == usn; }))
        throw invalid_argument("USN already exists.");

    cout << "Enter marks (0-100): ";
    if (!(cin >> marks)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw invalid_argument("Enter numeric marks.");
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    records.emplace_back(name, usn, marks);
    cout << "Record added successfully.\n";
}

// DISPLAY STUDENTS
void displayStudents(const vector<Result>& records) {
    if (records.empty()) {
        cout << "No records available.\n";
        return;
    }

    for (const Result& r : records) {
        // Runtime polymorphism
        const Student* ptr = &r;
        ptr->display();
        cout << "-------------------------\n";
    }
}

// SAVE RECORDS
void saveRecords(const vector<Result>& records) {
    ofstream file("student_results.txt");

    if (!file)
        throw runtime_error("Unable to open file.");

    for (const Result& r : records)
        file << quoted(r.getName()) << " "
             << quoted(r.getUSN()) << " "
             << r.getMarks() << "\n";

    if (!file)
        throw runtime_error("Error writing file.");

    cout << records.size() << " record(s) saved successfully.\n";
}

// LOAD RECORDS
void loadRecords(vector<Result>& records) {
    ifstream file("student_results.txt");

    if (!file)
        throw runtime_error("File not found. Save records first.");

    vector<Result> temp;
    string name, usn;
    double marks;
    int count = 0;

    while (file >> quoted(name) >> quoted(usn) >> marks) {
        try {
            if (any_of(temp.begin(), temp.end(),
                [&usn](const Result& r) { return r.getUSN() == usn; }))
                continue;

            temp.emplace_back(name, usn, marks);
            count++;
        }
        catch (const invalid_argument& e) {
            cout << "Invalid record skipped: " << e.what() << endl;
        }
    }

    if (!file.eof())
        throw runtime_error("File contains invalid data.");

    records = temp;
    cout << count << " record(s) loaded successfully.\n";
}

// FILTER PASSED STUDENTS
void filterPassedStudents(const vector<Result>& records) {
    vector<Result> passed;

    copy_if(records.begin(), records.end(), back_inserter(passed),
        [](const Result& r) { return r.getMarks() >= 40; });

    cout << "\nPASSED STUDENTS\n";

    if (passed.empty()) {
        cout << "No students passed.\n";
        return;
    }

    for (const Result& r : passed)
        cout << r.getName() << " | " << r.getUSN()
             << " | " << r.getMarks() << endl;
}

// SORT STUDENTS
void sortByMarks(vector<Result>& records) {
    sort(records.begin(), records.end(),
        [](const Result& a, const Result& b) {
            return a.getMarks() > b.getMarks();
        });

    cout << "Records sorted by marks (descending).\n";
    displayStudents(records);
}

// MAIN FUNCTION
int main() {
    vector<Result> records;
    int choice;

    do {
        cout << "\n===== STUDENT RESULT MANAGEMENT =====\n"
             << "1. Add Student Record\n"
             << "2. Display All Records\n"
             << "3. Save Records\n"
             << "4. Load Records\n"
             << "5. Filter Passed Students\n"
             << "6. Sort by Marks\n"
             << "7. Exit\n"
             << "Enter choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter a number.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        try {
            switch (choice) {
                case 1: addStudent(records); break;
                case 2: displayStudents(records); break;
                case 3: saveRecords(records); break;
                case 4: loadRecords(records); break;
                case 5: filterPassedStudents(records); break;
                case 6:
                    if (records.empty())
                        cout << "No records to sort.\n";
                    else
                        sortByMarks(records);
                    break;
                case 7: cout << "Exiting system.\n"; break;
                default: cout << "Invalid choice. Select 1-7.\n";
            }
        }
        catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }

    } while (choice != 7);

    return 0;
}
