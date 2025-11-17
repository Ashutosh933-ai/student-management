#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
using namespace std;

struct Address {
    string city;
    string state;
};

class Person {
protected:
    string name;
public:
    Person(const string &n = "Unknown") : name(n) {}
    virtual ~Person() {}
    virtual void printInfo() const = 0;
};

class HasID {
protected:
    const int id;
    static int nextId;
public:
    HasID() : id(nextId++) {}
    int getId() const { return id; }
    static int getNextId() { return nextId; }
};
int HasID::nextId = 1;

class Student : public Person, public HasID {
    Address address;
    vector<int> marks;
    string course;
    double cgpa;
    static int studentCount;
public:
    Student(const string &name = "Unknown",
            const string &course = "B.Tech",
            const Address &addr = {"NA", "NA"})
        : Person(name), HasID(), address(addr),
          course(course), cgpa(0.0) {
        ++studentCount;
    }

    virtual ~Student() { --studentCount; }

    void addMark(int m) {
        marks.push_back(m);
        if (!marks.empty()) {
            int sum = 0;
            for (int x : marks) sum += x;
            cgpa = (double)sum / (marks.size() * 10.0);
        }
    }

    void printInfo() const override {
        cout << "ID: " << id
             << " | Name: " << name
             << " | Course: " << course
             << " | CGPA: " << fixed << setprecision(2) << cgpa << "\n";
        cout << "  Address: " << address.city << ", " << address.state << "\n";
        cout << "  Marks: ";
        for (int x : marks) cout << x << " ";
        cout << "\n";
    }

    const Address& getAddress() const { return address; }
    string getName() const { return name; }
    static int getStudentCount() { return studentCount; }
};
int Student::studentCount = 0;

class Hosteller : public Student {
    string hostelName;
public:
    Hosteller(const string &name,
              const string &course,
              const Address &addr,
              const string &hostel)
        : Student(name, course, addr), hostelName(hostel) {}

    void printInfo() const override {
        Student::printInfo();
        cout << "  Hostel: " << hostelName << "\n";
    }
};

class Scholar : public Hosteller {
    double stipend;
public:
    Scholar(const string &name,
            const string &course,
            const Address &addr,
            const string &hostel,
            double stipend)
        : Hosteller(name, course, addr, hostel), stipend(stipend) {}

    void printInfo() const override {
        Hosteller::printInfo();
        cout << "  Stipend: " << stipend << "\n";
    }
};

class StudentManager {
    vector<Student*> students;
public:
    ~StudentManager() {
        for (Student* s : students) delete s;
    }

    void addStudent(Student* s) {
        students.push_back(s);
    }

    void listStudents() const {
        cout << "\n--- Student List ---\n";
        for (const Student* s : students) {
            s->printInfo();
            cout << "------------------------\n";
        }
    }

    Student* findById(int id) const {
        for (Student* s : students)
            if (s->getId() == id) return s;
        return nullptr;
    }

    void saveToFile(const string &filename) const {
        ofstream out(filename);
        if (!out) throw runtime_error("File not opening");
        for (const Student* s : students)
            out << s->getId() << "," << s->getName() << "\n";
        out.close();
    }
};

int main() {
    StudentManager manager;
    int choice;

    do {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. Add Hosteller\n";
        cout << "3. Add Scholar\n";
        cout << "4. Add Marks to Student\n";
        cout << "5. Search Student by ID\n";
        cout << "6. Display All Students\n";
        cout << "7. Save Report to File\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            string name, course, city, state;
            cout << "Name: "; cin >> ws; getline(cin, name);
            cout << "Course: "; getline(cin, course);
            cout << "City: "; getline(cin, city);
            cout << "State: "; getline(cin, state);
            manager.addStudent(new Student(name, course, {city, state}));
            cout << "Student added successfully!\n";
        }

        else if (choice == 2) {
            string name, course, city, state, hostel;
            cout << "Name: "; cin >> ws; getline(cin, name);
            cout << "Course: "; getline(cin, course);
            cout << "City: "; getline(cin, city);
            cout << "State: "; getline(cin, state);
            cout << "Hostel Name: "; getline(cin, hostel);
            manager.addStudent(new Hosteller(name, course, {city, state}, hostel));
            cout << "Hosteller added successfully!\n";
        }

        else if (choice == 3) {
            string name, course, city, state, hostel;
            double stipend;
            cout << "Name: "; cin >> ws; getline(cin, name);
            cout << "Course: "; getline(cin, course);
            cout << "City: "; getline(cin, city);
            cout << "State: "; getline(cin, state);
            cout << "Hostel Name: "; getline(cin, hostel);
            cout << "Monthly Stipend: "; cin >> stipend;
            manager.addStudent(new Scholar(name, course, {city, state}, hostel, stipend));
            cout << "Scholar added successfully!\n";
        }

        else if (choice == 4) {
            int id, mark;
            cout << "Enter Student ID: ";
            cin >> id;
            Student* s = manager.findById(id);
            if (s) {
                cout << "Enter mark: ";
                cin >> mark;
                s->addMark(mark);
                cout << "Mark added successfully!\n";
            } else cout << "Student not found!\n";
        }

        else if (choice == 5) {
            int id;
            cout << "Enter Student ID: ";
            cin >> id;
            Student* s = manager.findById(id);
            if (s) s->printInfo();
            else cout << "Student not found!\n";
        }

        else if (choice == 6) {
            manager.listStudents();
        }

        else if (choice == 7) {
            try {
                manager.saveToFile("students.txt");
                cout << "Saved to students.txt Successfully!\n";
            }
            catch (exception &e) {
                cout << e.what() << "\n";
            }
        }
    } while (choice != 0);

    cout << "\nProgram Ended.\n";
    return 0;
}