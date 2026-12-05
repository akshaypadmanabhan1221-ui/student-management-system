#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cstdio>
#include <string>
#include <vector>
#include <regex>

using namespace std;

const string DATA_FILE = "studentRecord.txt";
const string TEMP_FILE = "tempRecord.txt";
const string SEP = "|||";

bool checkEmail(const string& e) {
    regex pat(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");
    return regex_match(e, pat);
}

bool checkRoll(const string& r) {
    regex pat(R"([A-Za-z0-9]{3,20})");
    return regex_match(r, pat);
}

bool checkPhone(const string& p) {
    if (p.length() != 10) {
        return false;
    }
    for (int i = 0; i < 10; i++) {
        if (p[i] < '0' || p[i] > '9') {
            return false;
        }
    }
    return true;
}

struct StudentData {
    string name, roll, course, email, phone, address;

    string toLine() const {
        return name + SEP + roll + SEP + course + SEP + email + SEP + phone + SEP + address;
    }

    bool fromLine(string line) {
        vector<string> parts;
        size_t pos;
        while ((pos = line.find(SEP)) != string::npos) {
            parts.push_back(line.substr(0, pos));
            line.erase(0, pos + SEP.length());
        }
        parts.push_back(line);

        if (parts.size() != 6) {
            return false;
        }
        name = parts[0];
        roll = parts[1];
        course = parts[2];
        email = parts[3];
        phone = parts[4];
        address = parts[5];
        return true;
    }

    void show(string tabs) const {
        cout << tabs << "Name: " << name << endl;
        cout << tabs << "Roll No.: " << roll << endl;
        cout << tabs << "Course: " << course << endl;
        cout << tabs << "Email Id: " << email << endl;
        cout << tabs << "Contact No.: " << phone << endl;
        cout << tabs << "Address: " << address << endl;
    }
};

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void waitEnter() {
    string temp;
    cout << "\n\tPress Enter to continue...";
    getline(cin, temp);
}

string getInput(string message) {
    string text;
    while (true) {
        cout << message;
        if (!getline(cin, text)) {
            exit(0);
        }
        if (text.empty()) {
            cout << "\tThis cannot be empty.\n";
        } else if (text.find('|') != string::npos) {
            cout << "\tThe | character is not allowed.\n";
        } else {
            return text;
        }
    }
}

bool loadStudents(vector<StudentData>& students) {
    students.clear();
    ifstream in(DATA_FILE);
    if (!in) {
        return false;
    }
    string line;
    while (getline(in, line)) {
        StudentData st;
        if (!line.empty() && st.fromLine(line)) {
            students.push_back(st);
        }
    }
    return true;
}

bool saveStudents(const vector<StudentData>& students) {
    ofstream out(TEMP_FILE, ios::out | ios::trunc);
    if (!out) {
        cout << "\n\tCould not save, nothing was changed.\n";
        return false;
    }
    for (size_t i = 0; i < students.size(); i++) {
        out << students[i].toLine() << "\n";
    }
    out.close();

    remove(DATA_FILE.c_str());
    if (rename(TEMP_FILE.c_str(), DATA_FILE.c_str()) != 0) {
        cout << "\n\tCould not update the data file.\n";
        return false;
    }
    return true;
}

int findStudent(const vector<StudentData>& students, const string& roll, int ignore = -1) {
    for (int i = 0; i < (int)students.size(); i++) {
        if (i != ignore && students[i].roll == roll) {
            return i;
        }
    }
    return -1;
}

class Student {
private:
    StudentData askDetails(const vector<StudentData>& students, int ignore, string tabs) {
        StudentData st;
        st.name = getInput(tabs + "Enter Name: ");

        while (true) {
            st.roll = getInput(tabs + "Enter Roll No.: ");
            if (!checkRoll(st.roll)) {
                cout << tabs << "Invalid Roll Number! Try Again.\n";
            } else if (findStudent(students, st.roll, ignore) != -1) {
                cout << tabs << "This Roll Number already exists! Try Again.\n";
            } else {
                break;
            }
        }

        st.course = getInput(tabs + "Enter Course: ");

        while (true) {
            st.email = getInput(tabs + "Enter Email Id: ");
            if (checkEmail(st.email)) {
                break;
            }
            cout << tabs << "Invalid Email! Try Again.\n";
        }

        while (true) {
            st.phone = getInput(tabs + "Enter Contact No (10 digits): ");
            if (checkPhone(st.phone)) {
                break;
            }
            cout << tabs << "Invalid Contact Number! Enter 10 digits.\n";
        }

        st.address = getInput(tabs + "Enter Address: ");
        return st;
    }

public:
    void menu();
    void addStudent();
    void showAll();
    void updateStudent();
    void searchStudent();
    void deleteStudent();
};

void Student::menu() {
    while (true) {
        clearScreen();

        cout << "\t\t\t-----------------------------\n";
        cout << "\t\t\t| STUDENT MANAGEMENT SYSTEM |\n";
        cout << "\t\t\t-----------------------------\n";
        cout << "\t\t\t 1. Enter New Record\n";
        cout << "\t\t\t 2. Display Record\n";
        cout << "\t\t\t 3. Modify Record\n";
        cout << "\t\t\t 4. Search Record\n";
        cout << "\t\t\t 5. Delete Record\n";
        cout << "\t\t\t 6. Exit\n";
        cout << "\t\t\tChoose an Option: ";

        string input;
        if (!getline(cin, input)) {
            return;
        }

        int choice = 0;
        if (input.length() == 1 && input[0] >= '1' && input[0] <= '6') {
            choice = input[0] - '0';
        }

        if (choice == 1) {
            string again;
            do {
                addStudent();
                cout << "\n\t\t\tAdd Another Student Record (Y/N): ";
                getline(cin, again);
            } while (!again.empty() && (again[0] == 'y' || again[0] == 'Y'));
        } else if (choice == 2) {
            showAll();
            waitEnter();
        } else if (choice == 3) {
            updateStudent();
            waitEnter();
        } else if (choice == 4) {
            searchStudent();
            waitEnter();
        } else if (choice == 5) {
            deleteStudent();
            waitEnter();
        } else if (choice == 6) {
            cout << "\n\t\t\tExiting Program...\n";
            return;
        } else {
            cout << "\n\t\t\tInvalid Choice... Try Again.\n";
            waitEnter();
        }
    }
}

void Student::addStudent() {
    vector<StudentData> students;
    loadStudents(students);

    cout << "\n";
    StudentData st = askDetails(students, -1, "\t");

    ofstream out(DATA_FILE, ios::app);
    if (!out) {
        cout << "\n\tError opening file!\n";
        return;
    }
    out << st.toLine() << "\n";
    out.close();

    cout << "\n\t\t\tRecord Added Successfully!\n";
}

void Student::showAll() {
    vector<StudentData> students;
    if (!loadStudents(students)) {
        cout << "\n\t\tNo Data is Present...\n";
        return;
    }
    if (students.empty()) {
        cout << "\n\t\tNo Data Found...\n";
        return;
    }

    for (size_t i = 0; i < students.size(); i++) {
        cout << "\n\tStudent No.: " << i + 1 << "\n";
        students[i].show("\t");

        if ((i + 1) % 5 == 0 && i + 1 != students.size()) {
            waitEnter();
        }
    }
}

void Student::updateStudent() {
    cout << "\n------------------ Student Modify Details ------------------\n";

    vector<StudentData> students;
    if (!loadStudents(students)) {
        cout << "\n\t\t\tNo Data is Present..\n";
        return;
    }

    string roll;
    cout << "\nEnter Roll No. of Student which you want to Modify: ";
    getline(cin, roll);

    int pos = findStudent(students, roll);
    if (pos == -1) {
        cout << "\n\t\t\tStudent Roll No. Not Found....\n";
        return;
    }

    cout << "\n\t\t\tCurrent Details:\n";
    students[pos].show("\t\t\t");

    cout << "\n\t\t\tEnter New Details:\n";
    students[pos] = askDetails(students, pos, "\t\t\t");

    if (saveStudents(students)) {
        cout << "\n\t\t\tRecord Updated Successfully!\n";
    }
}

void Student::searchStudent() {
    cout << "\n------------------ Student Search ------------------\n";

    vector<StudentData> students;
    if (!loadStudents(students)) {
        cout << "\n\t\t\tNo Data is Present...\n";
        return;
    }

    string roll;
    cout << "\nEnter Roll No. of Student which you want to search: ";
    getline(cin, roll);

    int pos = findStudent(students, roll);
    if (pos == -1) {
        cout << "\n\t\t\tStudent Roll No. Not Found....\n";
        return;
    }

    cout << "\n";
    students[pos].show("\t\t\t");
}

void Student::deleteStudent() {
    cout << "\n------------------ Delete Student Details ------------------\n";

    vector<StudentData> students;
    if (!loadStudents(students)) {
        cout << "\n\t\t\tNo Data is Present..\n";
        return;
    }

    string roll;
    cout << "\nEnter Roll No. of Student which you want to Delete: ";
    getline(cin, roll);

    int pos = findStudent(students, roll);
    if (pos == -1) {
        cout << "\n\t\t\tStudent Roll No. Not Found....\n";
        return;
    }

    cout << "\n";
    students[pos].show("\t\t\t");

    string sure;
    cout << "\n\t\tAre you sure you want to delete this record? (Y/N): ";
    getline(cin, sure);
    if (sure.empty() || (sure[0] != 'Y' && sure[0] != 'y')) {
        cout << "\n\t\tDeletion cancelled.\n";
        return;
    }

    students.erase(students.begin() + pos);
    if (saveStudents(students)) {
        cout << "\n\t\t\tSuccessfully Deleted Data\n";
    }
}

int main() {
    Student s;
    s.menu();
    return 0;
}
