#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <ctime>
#include <iomanip>
#include <algorithm>
#include <limits>
#include <sstream>

using namespace std;

// Student class
class Student {
private:
    string id;
    string name;
    string className;
    string contactNumber;

public:
    Student() {}
    Student(string id, string name, string className, string contactNumber)
        : id(id), name(name), className(className), contactNumber(contactNumber) {}

    // Getters
    string getId() const { return id; }
    string getName() const { return name; }
    string getClassName() const { return className; }
    string getContactNumber() const { return contactNumber; }

    // Display student info
    void display() const {
        cout << left << setw(10) << id 
             << setw(25) << name 
             << setw(15) << className 
             << setw(15) << contactNumber << endl;
    }

    // Serialization for file storage
    friend ostream& operator<<(ostream& os, const Student& s) {
        os << s.id << "," << s.name << "," << s.className << "," << s.contactNumber;
        return os;
    }

    // Deserialization
    friend istream& operator>>(istream& is, Student& s) {
        string line;
        getline(is, line);
        stringstream ss(line);
        getline(ss, s.id, ',');
        getline(ss, s.name, ',');
        getline(ss, s.className, ',');
        getline(ss, s.contactNumber, ',');
        return is;
    }
};

// Attendance Record class
class AttendanceRecord {
private:
    string studentId;
    string date;
    string status; // Present/Absent/Late

public:
    AttendanceRecord() {}
    AttendanceRecord(string studentId, string date, string status)
        : studentId(studentId), date(date), status(status) {}

    // Getters
    string getStudentId() const { return studentId; }
    string getDate() const { return date; }
    string getStatus() const { return status; }

    // Display record
    void display(const map<string, Student>& students) const {
        auto it = students.find(studentId);
        if (it != students.end()) {
            cout << left << setw(10) << studentId 
                 << setw(25) << it->second.getName()
                 << setw(15) << date 
                 << setw(10) << status << endl;
        }
    }

    // Serialization
    friend ostream& operator<<(ostream& os, const AttendanceRecord& ar) {
        os << ar.studentId << "," << ar.date << "," << ar.status;
        return os;
    }

    // Deserialization
    friend istream& operator>>(istream& is, AttendanceRecord& ar) {
        string line;
        getline(is, line);
        stringstream ss(line);
        getline(ss, ar.studentId, ',');
        getline(ss, ar.date, ',');
        getline(ss, ar.status, ',');
        return is;
    }
};

// School Attendance System class
class SchoolAttendanceSystem {
private:
    map<string, Student> students;
    vector<AttendanceRecord> attendanceRecords;
    const string STUDENT_FILE = "students.dat";
    const string ATTENDANCE_FILE = "attendance.dat";

    // Load data from files
    void loadData() {
        // Load students
        ifstream studentFile(STUDENT_FILE);
        if (studentFile) {
            Student s;
            while (studentFile >> s) {
                students[s.getId()] = s;
            }
            studentFile.close();
        }

        // Load attendance records
        ifstream attendanceFile(ATTENDANCE_FILE);
        if (attendanceFile) {
            AttendanceRecord ar;
            while (attendanceFile >> ar) {
                attendanceRecords.push_back(ar);
            }
            attendanceFile.close();
        }
    }

    // Save data to files
    void saveData() {
        // Save students
        ofstream studentFile(STUDENT_FILE);
        for (const auto& pair : students) {
            studentFile << pair.second << "\n";
        }
        studentFile.close();

        // Save attendance records
        ofstream attendanceFile(ATTENDANCE_FILE);
        for (const auto& ar : attendanceRecords) {
            attendanceFile << ar << "\n";
        }
        attendanceFile.close();
    }

    // Get current date as string
    string getCurrentDate() {
        time_t now = time(0);
        tm* ltm = localtime(&now);
        stringstream ss;
        ss << 1900 + ltm->tm_year << "-" 
           << setw(2) << setfill('0') << 1 + ltm->tm_mon << "-"
           << setw(2) << setfill('0') << ltm->tm_mday;
        return ss.str();
    }

    // Validate date format (YYYY-MM-DD)
    bool isValidDate(const string& date) {
        if (date.length() != 10) return false;
        if (date[4] != '-' || date[7] != '-') return false;
        
        try {
            int year = stoi(date.substr(0, 4));
            int month = stoi(date.substr(5, 2));
            int day = stoi(date.substr(8, 2));
            
            if (year < 2000 || year > 2100) return false;
            if (month < 1 || month > 12) return false;
            if (day < 1 || day > 31) return false;
            
            return true;
        } catch (...) {
            return false;
        }
    }

    // Clear input buffer
    void clearInputBuffer() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

public:
    SchoolAttendanceSystem() {
        loadData();
    }

    ~SchoolAttendanceSystem() {
        saveData();
    }

    // Add new student
    void addStudent() {
        string id, name, className, contactNumber;

        cout << "\n--- Add New Student ---\n";
        
        // Generate ID (you can modify this as needed)
        id = "STU" + to_string(students.size() + 1001);
        
        cout << "Enter student name: ";
        getline(cin, name);
        
        cout << "Enter class: ";
        getline(cin, className);
        
        cout << "Enter contact number: ";
        getline(cin, contactNumber);

        Student newStudent(id, name, className, contactNumber);
        students[id] = newStudent;
        
        cout << "\nStudent added successfully!\n";
        cout << "Generated Student ID: " << id << endl;
    }

    // Mark attendance
    void markAttendance() {
        string date, status;
        vector<string> studentIds;

        cout << "\n--- Mark Attendance ---\n";
        
        // Use current date or allow custom date
        cout << "Enter date (YYYY-MM-DD) or press Enter for today (" << getCurrentDate() << "): ";
        getline(cin, date);
        
        if (date.empty()) {
            date = getCurrentDate();
        } else if (!isValidDate(date)) {
            cout << "Invalid date format. Please use YYYY-MM-DD.\n";
            return;
        }

        // Check if attendance already marked for this date
        bool attendanceExists = any_of(attendanceRecords.begin(), attendanceRecords.end(),
            [&date](const AttendanceRecord& ar) { return ar.getDate() == date; });
        
        if (attendanceExists) {
            cout << "Attendance already marked for " << date << ". Overwrite? (y/n): ";
            char choice;
            cin >> choice;
            clearInputBuffer();
            
            if (tolower(choice) != 'y') {
                return;
            }
            
            // Remove existing records for this date
            attendanceRecords.erase(
                remove_if(attendanceRecords.begin(), attendanceRecords.end(),
                    [&date](const AttendanceRecord& ar) { return ar.getDate() == date; }),
                attendanceRecords.end());
        }

        // Mark attendance for each student
        cout << "\nMarking attendance for " << date << "\n";
        cout << "Enter 'p' for Present, 'a' for Absent, 'l' for Late\n\n";
        
        // Display student list header
        cout << left << setw(10) << "ID" 
             << setw(25) << "Name" 
             << setw(15) << "Class" 
             << setw(15) << "Status" << endl;
        cout << string(65, '-') << endl;

        for (const auto& pair : students) {
            const Student& s = pair.second;
            cout << left << setw(10) << s.getId() 
                 << setw(25) << s.getName() 
                 << setw(15) << s.getClassName();
            
            status = "Present"; // default
            cout << "[p/a/l] (default p): ";
            char stat;
            cin >> stat;
            clearInputBuffer();
            
            switch (tolower(stat)) {
                case 'a': status = "Absent"; break;
                case 'l': status = "Late"; break;
                default: status = "Present";
            }
            
            attendanceRecords.emplace_back(s.getId(), date, status);
        }

        cout << "\nAttendance marked successfully for " << date << endl;
    }

    // View attendance by date
    void viewAttendanceByDate() {
        string date;
        
        cout << "\n--- View Attendance by Date ---\n";
        cout << "Enter date (YYYY-MM-DD): ";
        getline(cin, date);
        
        if (!isValidDate(date)) {
            cout << "Invalid date format. Please use YYYY-MM-DD.\n";
            return;
        }

        // Filter records for this date
        vector<AttendanceRecord> filteredRecords;
        copy_if(attendanceRecords.begin(), attendanceRecords.end(), 
                back_inserter(filteredRecords),
                [&date](const AttendanceRecord& ar) { return ar.getDate() == date; });
        
        if (filteredRecords.empty()) {
            cout << "No attendance records found for " << date << endl;
            return;
        }

        // Display results
        cout << "\nAttendance for " << date << ":\n";
        cout << left << setw(10) << "ID" 
             << setw(25) << "Name" 
             << setw(15) << "Date" 
             << setw(10) << "Status" << endl;
        cout << string(60, '-') << endl;

        for (const auto& ar : filteredRecords) {
            ar.display(students);
        }

        // Show summary
        int present = count_if(filteredRecords.begin(), filteredRecords.end(),
            [](const AttendanceRecord& ar) { return ar.getStatus() == "Present"; });
        int late = count_if(filteredRecords.begin(), filteredRecords.end(),
            [](const AttendanceRecord& ar) { return ar.getStatus() == "Late"; });
        int absent = count_if(filteredRecords.begin(), filteredRecords.end(),
            [](const AttendanceRecord& ar) { return ar.getStatus() == "Absent"; });

        cout << "\nSummary: Present: " << present 
             << " | Late: " << late 
             << " | Absent: " << absent << endl;
    }

    // View student attendance
    void viewStudentAttendance() {
        string studentId;
        
        cout << "\n--- View Student Attendance ---\n";
        cout << "Enter student ID: ";
        getline(cin, studentId);
        
        if (students.find(studentId) == students.end()) {
            cout << "Student not found.\n";
            return;
        }

        // Filter records for this student
        vector<AttendanceRecord> filteredRecords;
        copy_if(attendanceRecords.begin(), attendanceRecords.end(), 
                back_inserter(filteredRecords),
                [&studentId](const AttendanceRecord& ar) { return ar.getStudentId() == studentId; });
        
        if (filteredRecords.empty()) {
            cout << "No attendance records found for student " << studentId << endl;
            return;
        }

        // Display student info
        const Student& s = students[studentId];
        cout << "\nStudent: " << s.getName() << " (" << s.getId() << ")\n";
        cout << "Class: " << s.getClassName() << "\n\n";
        
        // Display attendance records
        cout << left << setw(15) << "Date" 
             << setw(10) << "Status" << endl;
        cout << string(25, '-') << endl;

        for (const auto& ar : filteredRecords) {
            cout << left << setw(15) << ar.getDate() 
                 << setw(10) << ar.getStatus() << endl;
        }

        // Calculate attendance percentage
        int total = filteredRecords.size();
        int present = count_if(filteredRecords.begin(), filteredRecords.end(),
            [](const AttendanceRecord& ar) { 
                return ar.getStatus() == "Present" || ar.getStatus() == "Late"; 
            });
        
        double percentage = (total > 0) ? (present * 100.0 / total) : 0;
        
        cout << fixed << setprecision(1);
        cout << "\nAttendance Percentage: " << percentage << "% (" 
             << present << "/" << total << ")\n";
    }

    // Generate attendance report
    void generateReport() {
        string className, startDate, endDate;
        
        cout << "\n--- Generate Attendance Report ---\n";
        cout << "Enter class (leave empty for all classes): ";
        getline(cin, className);
        
        cout << "Enter start date (YYYY-MM-DD): ";
        getline(cin, startDate);
        if (!isValidDate(startDate)) {
            cout << "Invalid start date format.\n";
            return;
        }
        
        cout << "Enter end date (YYYY-MM-DD): ";
        getline(cin, endDate);
        if (!isValidDate(endDate)) {
            cout << "Invalid end date format.\n";
            return;
        }

        // Filter students by class if specified
        vector<string> studentIds;
        for (const auto& pair : students) {
            if (className.empty() || pair.second.getClassName() == className) {
                studentIds.push_back(pair.first);
            }
        }

        if (studentIds.empty()) {
            cout << "No students found for the specified criteria.\n";
            return;
        }

        // Filter records for these students and date range
        map<string, vector<AttendanceRecord>> studentRecords;
        for (const auto& ar : attendanceRecords) {
            if (find(studentIds.begin(), studentIds.end(), ar.getStudentId()) != studentIds.end() &&
                ar.getDate() >= startDate && ar.getDate() <= endDate) {
                studentRecords[ar.getStudentId()].push_back(ar);
            }
        }

        // Generate report
        cout << "\nAttendance Report\n";
        cout << "Class: " << (className.empty() ? "All Classes" : className) << "\n";
        cout << "Period: " << startDate << " to " << endDate << "\n\n";
        
        cout << left << setw(10) << "ID" 
             << setw(25) << "Name" 
             << setw(15) << "Class" 
             << setw(10) << "Present" 
             << setw(10) << "Late" 
             << setw(10) << "Absent" 
             << setw(15) << "Percentage" << endl;
        cout << string(95, '-') << endl;

        for (const auto& studentId : studentIds) {
            const Student& s = students[studentId];
            const auto& records = studentRecords[studentId];
            
            int present = count_if(records.begin(), records.end(),
                [](const AttendanceRecord& ar) { return ar.getStatus() == "Present"; });
            int late = count_if(records.begin(), records.end(),
                [](const AttendanceRecord& ar) { return ar.getStatus() == "Late"; });
            int absent = count_if(records.begin(), records.end(),
                [](const AttendanceRecord& ar) { return ar.getStatus() == "Absent"; });
            
            int total = present + late + absent;
            double percentage = (total > 0) ? ((present + late) * 100.0 / total) : 0;
            
            cout << left << setw(10) << s.getId() 
                 << setw(25) << s.getName() 
                 << setw(15) << s.getClassName() 
                 << setw(10) << present 
                 << setw(10) << late 
                 << setw(10) << absent 
                 << fixed << setprecision(1) 
                 << setw(15) << percentage << "%" << endl;
        }
    }

    // Display all students
    void displayAllStudents() {
        if (students.empty()) {
            cout << "No students registered.\n";
            return;
        }

        cout << "\n--- All Students ---\n";
        cout << left << setw(10) << "ID" 
             << setw(25) << "Name" 
             << setw(15) << "Class" 
             << setw(15) << "Contact" << endl;
        cout << string(65, '-') << endl;

        for (const auto& pair : students) {
            pair.second.display();
        }
        cout << "\nTotal students: " << students.size() << endl;
    }

    // Main menu
    void showMenu() {
        int choice;
        do {
            cout << "\n===== School Attendance System =====\n";
            cout << "1. Add New Student\n";
            cout << "2. Mark Attendance\n";
            cout << "3. View Attendance by Date\n";
            cout << "4. View Student Attendance\n";
            cout << "5. Generate Attendance Report\n";
            cout << "6. Display All Students\n";
            cout << "7. Exit\n";
            cout << "Enter your choice: ";
            
            cin >> choice;
            clearInputBuffer();
            
            switch (choice) {
                case 1: addStudent(); break;
                case 2: markAttendance(); break;
                case 3: viewAttendanceByDate(); break;
                case 4: viewStudentAttendance(); break;
                case 5: generateReport(); break;
                case 6: displayAllStudents(); break;
                case 7: cout << "Exiting system...\n"; break;
                default: cout << "Invalid choice. Please try again.\n";
            }
        } while (choice != 7);
    }
};

int main() {
    SchoolAttendanceSystem system;
    system.showMenu();
    return 0;
}