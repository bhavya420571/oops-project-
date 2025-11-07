#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <algorithm>
using namespace std;


// 1. BASE CLASS: Student

class Student {
protected:
    int rollNo;
    string name;
    int age;
    double marks1, marks2, marks3;

public:
    static int totalStudents;

    Student(int r, const string& n, int a, double m1, double m2, double m3)
        : rollNo(r), name(n), age(a), marks1(m1), marks2(m2), marks3(m3) {
        ++totalStudents;
    }

    virtual ~Student() {
        --totalStudents;
    }

    virtual void display() const {
        cout << left << setw(8) << rollNo
             << setw(20) << name
             << setw(6) << age
             << setw(8) << marks1
             << setw(8) << marks2
             << setw(8) << marks3
             << setw(8) << calculateGrade()
             << endl;
    }

    int getRoll() const { return rollNo; }
    string getName() const { return name; }

    double totalMarks() const { return marks1 + marks2 + marks3; }

    virtual string calculateGrade() const = 0;
};
int Student::totalStudents = 0;


// 2. DERIVED CLASSES (Inheritance + Virtual Functions)

class EngineeringStudent : public Student {
public:
    EngineeringStudent(int r, const string& n, int a, double m1, double m2, double m3)
        : Student(r,n,a,m1,m2,m3) {}

    string calculateGrade() const override {
        double avg = totalMarks() / 3.0;
        if (avg >= 85) return "A+";
        if (avg >= 70) return "A";
        if (avg >= 55) return "B";
        if (avg >= 40) return "C";
        return "F";
    }
};

class MedicalStudent : public Student {
public:
    MedicalStudent(int r, const string& n, int a, double m1, double m2, double m3)
        : Student(r,n,a,m1,m2,m3) {}

    string calculateGrade() const override {
        double avg = totalMarks() / 3.0;
        if (avg >= 90) return "A+";
        if (avg >= 75) return "A";
        if (avg >= 60) return "B";
        if (avg >= 45) return "C";
        return "F";
    }
};

class ArtsStudent : public Student {
public:
    ArtsStudent(int r, const string& n, int a, double m1, double m2, double m3)
        : Student(r,n,a,m1,m2,m3) {}

    string calculateGrade() const override {
        double avg = totalMarks() / 3.0;
        if (avg >= 80) return "A+";
        if (avg >= 65) return "A";
        if (avg >= 50) return "B";
        if (avg >= 35) return "C";
        return "F";
    }
};

// 3. DEPARTMENT (like Inventory) stores Student* dynamically

class Department {
    vector<Student*> students;

public:
    Department() = default;

    
    ~Department() {
        for (Student* s : students) delete s;
        students.clear();
    }
   
    void addStudent(Student* s) {
        if (!s) throw invalid_argument("Null student pointer");
        
        if (search(s->getRoll()) != nullptr) {
            delete s; // avoid leak
            throw invalid_argument("Duplicate roll number");
        }
        students.push_back(s);
    }

    bool removeStudent(int roll) {
        auto it = find_if(students.begin(), students.end(),
                          [roll](Student* s){ return s->getRoll() == roll; });
        if (it != students.end()) {
            delete *it;
            students.erase(it);
            return true;
        }
        return false;
    }

    Student* search(int roll) const {
        for (Student* s : students)
            if (s->getRoll() == roll) return s;
        return nullptr;
    }

    Student* search(const string& name) const {
        for (Student* s : students)
            if (s->getName() == name) return s;
        return nullptr;
    }

    void displayAll() const {
        cout << "\nRoll    Name                 Age   M1      M2      M3      Grade\n";
        cout << "------------------------------------------------------------------\n";
        for (Student* s : students) s->display();
        cout << "------------------------------------------------------------------\n";
        cout << "Total Registered Students (static): " << Student::totalStudents << "\n";
    }

    vector<Student*>& getStudentsRef() { return students; }
};


// 4. Result (like Bill) operator+ overloaded to add student to result list

class Result {
    vector<Student*> passed;
    static int totalResults;

public:
    Result() = default;

    Result& operator+(Student* s) {
        if (!s) throw invalid_argument("Null student");
        auto it = find(passed.begin(), passed.end(), s);
        if (it == passed.end()) {
            passed.push_back(s);
            ++totalResults;
        }
        return *this;
    }

    void showResult() const {
        cout << "\n=== RESULT LIST ===\n";
        cout << left << setw(8) << "Roll" << setw(20) << "Name" << setw(8) << "Grade" << setw(10) << "Total" << "\n";
        cout << "------------------------------------------------\n";
        for (Student* s : passed) {
            cout << left << setw(8) << s->getRoll()
                 << setw(20) << s->getName()
                 << setw(8) << s->calculateGrade()
                 << setw(10) << s->totalMarks() << "\n";
        }
        cout << "------------------------------------------------\n";
        cout << "Total result entries so far (static): " << totalResults << "\n";
    }

    void saveToFile(const string& filename) const {
        ofstream fout(filename, ios::app);
        if (!fout) throw runtime_error("Cannot open file for writing: " + filename);
        fout << "=== RESULT ENTRY ===\n";
        for (Student* s : passed) {
            fout << "Roll: " << s->getRoll()
                 << ", Name: " << s->getName()
                 << ", Grade: " << s->calculateGrade()
                 << ", Total: " << s->totalMarks() << "\n";
        }
        fout << "=== END ENTRY ===\n\n";
        fout.close();
    }

    static void showTotalResults() {
        cout << "Total Result Entries: " << totalResults << "\n";
    }
};
int Result::totalResults = 0;

// 5. Template: generic report generator

template <typename T>
class ReportGenerator {
public:
    void generate(T& t, const string& filename) {
        t.saveToFile(filename);
    }
};

// 6. Admin (like Supplier) and validation

class Admin {
    string code;
    string name;

public:
    Admin(const string& c, const string& n) : code(c), name(n) {
        if (code.size() < 3) throw invalid_argument("Invalid admin code");
    }

    string getCode() const { return code; }
    string getName() const { return name; }

    void display() const {
        cout << "Admin: " << name << " (" << code << ")\n";
    }
};

// 7. Helper: safe integer read (prevents input state errors)

int readInt() {
    int x;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter an integer: ";
    }
    return x;
}

// 8. MAIN: interactive menu

int main() {
    try {
        Department dept;

        Admin admin("ADM01", "Principal Sharma");
        admin.display();

        Result result;
        ReportGenerator<Result> generator;

        try {
            dept.addStudent(new EngineeringStudent(101, "Aman", 19, 88, 79, 91));
            dept.addStudent(new MedicalStudent(201, "Sneha", 20, 92, 85, 90));
            dept.addStudent(new ArtsStudent(301, "Ravi", 18, 72, 68, 75));
        } catch (const exception& e) {
            cerr << "Initialization error: " << e.what() << "\n";
        }

        int choice;
        do {
            cout << "\n===== STUDENT MANAGEMENT MENU =====\n";
            cout << "1. Display All Students\n";
            cout << "2. Add Student\n";
            cout << "3. Remove Student (by roll)\n";
            cout << "4. Search by Roll\n";
            cout << "5. Search by Name\n";
            cout << "6. Add Student to Result\n";
            cout << "7. Show Result List\n";
            cout << "8. Save Result to File\n";
            cout << "9. Show Static Counters\n";
            cout << "0. Exit\n";
            cout << "Enter choice: ";
            choice = readInt();

            if (choice == 1) {
                dept.displayAll();
            }
            else if (choice == 2) {
                cout << "Select Student Type: 1.Engineering 2.Medical 3.Arts\nChoice: ";
                int t = readInt();
                cout << "Enter Roll (int): "; int r = readInt();
                cout << "Enter Name (single word or use underscore): ";
                string name; cin >> name;
                cout << "Enter Age: "; int age = readInt();
                cout << "Enter marks1 marks2 marks3 (space separated): ";
                double m1,m2,m3; cin >> m1 >> m2 >> m3;

                if (dept.search(r)) {
                    cout << "Error: roll number already exists!\n";
                    continue;
                }

                Student* s = nullptr;
                if (t == 1) s = new EngineeringStudent(r, name, age, m1, m2, m3);
                else if (t == 2) s = new MedicalStudent(r, name, age, m1, m2, m3);
                else if (t == 3) s = new ArtsStudent(r, name, age, m1, m2, m3);
                else {
                    cout << "Invalid type chosen.\n";
                    continue;
                }

                try {
                    dept.addStudent(s);
                    cout << "Student added successfully.\n";
                } catch (const exception& e) {
                    cerr << "Add Student Error: " << e.what() << "\n";
                }
            }
            else if (choice == 3) {
                cout << "Enter roll to remove: ";
                int roll = readInt();
                if (dept.removeStudent(roll)) cout << "Removed.\n";
                else cout << "Roll not found.\n";
            }
            else if (choice == 4) {
                cout << "Enter roll to search: ";
                int roll = readInt();
                Student* s = dept.search(roll);
                if (s) s->display();
                else cout << "Not found.\n";
            }
            else if (choice == 5) {
                cout << "Enter name to search (exact match): ";
                string name; cin >> ws; getline(cin, name);
                Student* s = dept.search(name);
                if (s) s->display();
                else cout << "Not found.\n";
            }
            else if (choice == 6) {
                cout << "Enter roll to add to result: ";
                int roll = readInt();
                Student* s = dept.search(roll);
                if (!s) {
                    cout << "Student not found.\n";
                } else {
                    try {
                        result + s; // operator overloaded
                        cout << "Added to result list.\n";
                    } catch (const exception& e) {
                        cerr << "Error adding to result: " << e.what() << "\n";
                    }
                }
            }
            else if (choice == 7) {
                result.showResult();
            }
            else if (choice == 8) {
                try {
                    string fname = "results.txt";
                    generator.generate(result, fname);
                    cout << "Result saved to " << fname << "\n";
                } catch (const exception& e) {
                    cerr << "File save error: " << e.what() << "\n";
                }
            }
            else if (choice == 9) {
                cout << "Static counters:\n";
                cout << "Total Students (live): " << Student::totalStudents << "\n";
                Result::showTotalResults();
            }
            else if (choice == 0) {
                cout << "Exiting. Goodbye!\n";
            }
            else {
                cout << "Invalid choice.\n";
            }
        } while (choice != 0);

    } catch (const invalid_argument& ia) {
        cerr << "Validation error: " << ia.what() << "\n";
    } catch (const exception& ex) {
        cerr << "Error: " << ex.what() << "\n";
    }

    return 0;
}