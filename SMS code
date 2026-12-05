#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cstdio>
#include <string>
#include <vector>
#include <regex>
#include <limits>

using namespace std;

// ---------- Constants ----------
const string FILENAME = "studentRecord.txt";
const string TEMP_FILENAME = "tempRecord.txt";
const string DELIMITER = "|||";

// ---------- Validation ----------
bool isValidEmail(const string& email) {
    static const regex pattern(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");
    return regex_match(email, pattern);
}

bool isValidRollNo(const string& roll_no) {
    static const regex pattern(R"([A-Za-z0-9]{3,20})");
    return regex_match(roll_no, pattern);
}

// Contact number is kept as a string: exactly 10 digits
bool isValidContactNo(const string& contact) {
    if (contact.size() != 10) return false;
    for (char c : contact) {
        if (c < '0' || c > '9') return false;
    }
    return true;
}

// ---------- Record ----------
struct StudentRecord {
    string name, roll_no, course, email_id, contact_no, address;

    string toLine() const {
        return name + DELIMITER + roll_no + DELIMITER + course + DELIMITER +
               email_id + DELIMITER + contact_no + DELIMITER + address;
    }

    // Returns false if the line is malformed
    static bool fromLine(const string& line, StudentRecord& r) {
        vector<string> parts;
        string rest = line;
        size_t pos;
        while ((pos = rest.find(DELIMITER)) != string::npos) {
            parts.push_back(rest.substr(0, pos));
            rest.erase(0, pos + DELIMITER.length());
        }
        parts.push_back(rest);
        if (parts.size() != 6) return false;

        r.name = parts[0];
        r.roll_no = parts[1];
        r.course = parts[2];
        r.email_id = parts[3];
        r.contact_no = parts[4];
        r.address = parts[5];
        return true;
    }

    void print(const string& indent = "\t") const {
        cout << indent << "Name: " << name << "\n"
             << indent << "Roll No.: " << roll_no << "\n"
             << indent << "Course: " << course << "\n"
             << indent << "Email Id: " << email_id << "\n"
             << indent << "Contact No.: " << contact_no << "\n"
             << indent << "Address: " << address << "\n";
    }
};

// ---------- Input / UI helpers ----------
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pause() {
    cout << "\n\tPress Enter to continue...";
    string dummy;
    getline(cin, dummy);
}

// Reads one line, rejecting empty input and the '|' character
// (which would corrupt the file format).
string readField(const string& prompt) {
    string value;
    while (true) {
        cout << prompt;
        if (!getline(cin, value)) {
            // Input stream closed; avoid an infinite loop
            cout << "\n\tInput closed. Exiting.\n";
            exit(1);
        }
        if (value.empty()) {
            cout << "\tThis field cannot be empty.\n";
        } else if (value.find('|') != string::npos) {
            cout << "\tThe '|' character is not allowed.\n";
        } else {
            return value;
        }
    }
}

// ---------- File helpers ----------
// Loads all valid records. Returns false if the file cannot be opened.
bool loadAll(vector<StudentRecord>& records) {
    records.clear();
    ifstream file(FILENAME);
    if (!file) return false;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        StudentRecord r;
        if (StudentRecord::fromLine(line, r)) {
            records.push_back(r);
        }
    }
    return true;
}

// Writes to a temp file first, and only replaces the real file if that succeeded.
bool saveAll(const vector<StudentRecord>& records) {
    {
        ofstream temp(TEMP_FILENAME, ios::out | ios::trunc);
        if (!temp) {
            cout << "\n\tError: could not create temporary file. No changes saved.\n";
            return false;
        }
        for (const auto& r : records) {
            temp << r.toLine() << "\n";
        }
        temp.flush();
        if (!temp) {
            cout << "\n\tError while writing data. No changes saved.\n";
            return false;
        }
    }
    if (remove(FILENAME.c_str()) != 0) {
        // File may simply not exist yet; that's fine
    }
    if (rename(TEMP_FILENAME.c_str(), FILENAME.c_str()) != 0) {
        cout << "\n\tError: could not replace data file. Data is in "
             << TEMP_FILENAME << "\n";
        return false;
    }
    return true;
}

// Returns index of record with this roll no, or -1. 'skip' is an index to ignore.
int findByRoll(const vector<StudentRecord>& records, const string& roll, int skip = -1) {
    for (size_t i = 0; i < records.size(); i++) {
        if ((int)i == skip) continue;
        if (records[i].roll_no == roll) return (int)i;
    }
    return -1;
}

// ---------- Student class ----------
class Student {
private:
    // Prompts for all fields. 'selfIndex' is the record being edited (or -1 for new),
    // so its own roll number isn't treated as a duplicate.
    StudentRecord readRecord(const vector<StudentRecord>& existing, int selfIndex,
                             const string& indent) {
        StudentRecord r;
        r.name = readField(indent + "Enter Name: ");

        while (true) {
            r.roll_no = readField(indent + "Enter Roll No. (3-20 letters/digits): ");
            if (!isValidRollNo(r.roll_no)) {
                cout << indent << "Invalid Roll Number! Try Again.\n";
            } else if (findByRoll(existing, r.roll_no, selfIndex) != -1) {
                cout << indent << "That Roll Number already exists! Try Again.\n";
            } else {
                break;
            }
        }

        r.course = readField(indent + "Enter Course: ");

        while (true) {
            r.email_id = readField(indent + "Enter Email Id: ");
            if (isValidEmail(r.email_id)) break;
            cout << indent << "Invalid Email! Try Again.\n";
        }

        while (true) {
            r.contact_no = readField(indent + "Enter Contact No (10 digits): ");
            if (isValidContactNo(r.contact_no)) break;
            cout << indent << "Invalid Contact Number! Enter exactly 10 digits.\n";
        }

        r.address = readField(indent + "Enter Address: ");
        return r;
    }

public:
    void menu();
    void insert();
    void display();
    void modify();
    void search();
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
        if (!getline(cin, input)) return;  // end of input

        int choice = 0;
        try {
            size_t used = 0;
            choice = stoi(input, &used);
            if (used != input.size()) choice = 0;
        } catch (...) {
            choice = 0;
        }

        switch (choice) {
            case 1: {
                string again;
                do {
                    insert();
                    cout << "\n\t\t\tAdd Another Student Record (Y/N): ";
                    getline(cin, again);
                } while (!again.empty() && (again[0] == 'y' || again[0] == 'Y'));
                break;
            }
            case 2: display(); pause(); break;
            case 3: modify(); pause(); break;
            case 4: search(); pause(); break;
            case 5: deleteStudent(); pause(); break;
            case 6:
                cout << "\n\t\t\tExiting Program...\n";
                return;
            default:
                cout << "\n\t\t\tInvalid Choice... Try Again.\n";
                pause();
        }
    }
}

void Student::insert() {
    vector<StudentRecord> records;
    loadAll(records);  // OK if the file doesn't exist yet

    cout << "\n";
    StudentRecord r = readRecord(records, -1, "\t");

    ofstream file(FILENAME, ios::app);
    if (!file) {
        cout << "\n\tError opening file for writing!\n";
        return;
    }
    file << r.toLine() << "\n";
    file.close();

    cout << "\n\t\t\tRecord Added Successfully!\n";
}

void Student::display() {
    vector<StudentRecord> records;
    if (!loadAll(records)) {
        cout << "\n\t\tNo Data is Present...\n";
        return;
    }
    if (records.empty()) {
        cout << "\n\t\tNo Data Found...\n";
        return;
    }

    int total = 0;
    for (const auto& r : records) {
        cout << "\n\tStudent No.: " << ++total << "\n";
        r.print();

        if (total % 5 == 0 && total != (int)records.size()) {
            pause();
        }
    }
}

void Student::modify() {
    cout << "\n------------------------------ Student Modify Details ------------------------------\n";

    vector<StudentRecord> records;
    if (!loadAll(records)) {
        cout << "\n\t\t\tNo Data is Present..\n";
        return;
    }

    string rollno;
    cout << "\nEnter Roll No. of Student which you want to Modify: ";
    getline(cin, rollno);

    int idx = findByRoll(records, rollno);
    if (idx == -1) {
        cout << "\n\t\t\tStudent Roll No. Not Found....\n";
        return;
    }

    cout << "\n\t\t\tCurrent Details:\n";
    records[idx].print("\t\t\t");

    cout << "\n\t\t\tEnter New Details:\n";
    StudentRecord updated = readRecord(records, idx, "\t\t\t");
    records[idx] = updated;

    if (saveAll(records)) {
        cout << "\n\t\t\tRecord Updated Successfully!\n";
    }
}

void Student::search() {
    cout << "\n------------------------------ Student Search ------------------------------\n";

    vector<StudentRecord> records;
    if (!loadAll(records)) {
        cout << "\n\t\t\tNo Data is Present...\n";
        return;
    }

    string rollno;
    cout << "\nEnter Roll No. of Student which you want to search: ";
    getline(cin, rollno);

    int idx = findByRoll(records, rollno);
    if (idx == -1) {
        cout << "\n\t\t\tStudent Roll No. Not Found....\n";
        return;
    }

    cout << "\n";
    records[idx].print("\t\t\t");
}

void Student::deleteStudent() {
    cout << "\n------------------------------ Delete Student Details ------------------------------\n";

    vector<StudentRecord> records;
    if (!loadAll(records)) {
        cout << "\n\t\t\tNo Data is Present..\n";
        return;
    }

    string roll;
    cout << "\nEnter Roll No. of Student which you want to Delete: ";
    getline(cin, roll);

    int idx = findByRoll(records, roll);
    if (idx == -1) {
        cout << "\n\t\t\tStudent Roll No. Not Found....\n";
        return;
    }

    cout << "\n";
    records[idx].print("\t\t\t");

    string confirm;
    cout << "\n\t\tAre you sure you want to delete this record? (Y/N): ";
    getline(cin, confirm);
    if (confirm.empty() || (confirm[0] != 'Y' && confirm[0] != 'y')) {
        cout << "\n\t\tDeletion cancelled.\n";
        return;
    }

    records.erase(records.begin() + idx);
    if (saveAll(records)) {
        cout << "\n\t\t\tSuccessfully Deleted Data\n";
    }
}

int main() {
    Student project;
    project.menu();
    return 0;
}

