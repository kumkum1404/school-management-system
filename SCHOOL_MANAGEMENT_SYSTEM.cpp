#include <iostream>
#include <vector>       ///store dynamic array of elemenmt
#include <string>
#include <fstream>            // For file handling
#include <iomanip>           // For formatted output
#include<map>                // For mapping roll numbers to fee details

using namespace std;         // To avoid writing std:: prefix

//Student class to manage student details
class Student {
private:
    string name;
    int rollNumber;
    vector<bool> attendance;
public:
    // Constructor to initialize student details
    Student(string name = "", int rollNumber = 0) : name(name), rollNumber(rollNumber) {}   
    // Function to mark attendance                                          
    void markAttendance(bool present) { 
        attendance.push_back(present);  
    }
     
    void displayAttendance() const {                              // Function to display attendance record
        cout << "Attendance for " << name << ": ";
        for (bool present : attendance) {
            cout << (present ? "P" : "A") << " ";  }
        cout << endl;
    }

    // Getter functions for student details
    string getName() const { return name; }
    int getRollNumber() const { return rollNumber; }


    // Save student data to a file
    void saveToFile(ofstream &out) const {
        out << rollNumber << "\n" << name << "\n" << attendance.size() << "\n";
        for (bool present : attendance) {
            out << present << " ";  }
        out << "\n";
    }

    // read student data from a file
    void loadFromFile(ifstream &in) {
        int attendanceCount;
        in >> rollNumber;
        in.ignore();                       // Ignore newline character
        getline(in, name);               //read the full name
        in >> attendanceCount;          //read attendance count
        attendance.clear();            // Clear existing attendance
        for (int i = 0; i < attendanceCount; ++i) {
            bool present;
            in >> present;
            attendance.push_back(present);  }
    }
};

//Teacher class to manage teacher details
class Teacher {
private:
    string name;
    int teacherId;
public:
    // Constructor to initialize teacher details
    Teacher(string name = "", int teacherId = 0) : name(name), teacherId(teacherId) {}

   // Getter functions for teacher details
    string getName() const { return name; }
    int getTeacherId() const { return teacherId; }

     // Save teacher data to a file
    void saveToFile(ofstream &out) const {
        out << teacherId << "\n" << name << "\n";
    }

     // Load teacher data from a file
    void loadFromFile(ifstream &in) {
        in >> teacherId;
        in.ignore();
        getline(in, name);
    }
};

//Course class to manage course details
class Course {
private:
    string name;
    int courseId;

public:
    // Constructor to initialize course details
    Course(string name = "", int courseId = 0) : name(name), courseId(courseId) {}

    // Getter functions for course details
    string getName() const { return name; }
    int getCourseId() const { return courseId; }

    void saveToFile(ofstream &out) const {      // Save course data to a file
        out << courseId << "\n" << name << "\n";
    }

    void loadFromFile(ifstream &in) {      //load course data to a file
        in >> courseId;
        in.ignore();
        getline(in, name);
    }
};

//FeeManagement  class to manage fee details
class FeeManagement {
private:
    map<int , pair<double,double>>fees;          // rollNumber -> {totalFee, feesPaid}
    string feeFile = "fees.txt";   // feeFile is a variable that store the name of file named file.txt

public:
//Jaise hi program start hoga aur FeeManagement ka object create hoga, uske through file se fee data load ho jayega.
    FeeManagement() { loadFromFile();}     // Constructor loads fee data from file
     //Jaise hi FeeManagement ka object program se hatta, waise hi fee data file me save ho jayega.
    ~FeeManagement() { saveToFile();}       // Destructor saves fee data to file

    void addFee(int rollNumber, double totalFee) {
        if (fees.find(rollNumber) == fees.end()) {
            fees[rollNumber] = {totalFee, 0.0};
            cout << "Fee record added for Roll Number " << rollNumber << ". Total Fee: " << totalFee << endl;
        } else {
            cout << "Fee record already exists for Roll Number " << rollNumber << ".\n";
            cout<<endl;
        }
    }

       // Process fee payment for a student
    void payFee(int rollNumber, double amount) {
        if (fees.find(rollNumber) != fees.end()) {
            auto &feeDetails = fees[rollNumber];
            if (feeDetails.second + amount > feeDetails.first) {
                cout << "Excess payment! Total Fee: " << feeDetails.first 
                     << ", Already Paid: " << feeDetails.second << endl;
            } else {
                feeDetails.second += amount;
                cout << "Payment successful! Remaining Fee: " 
                     << (feeDetails.first - feeDetails.second) << endl;
            }
        } else {
            cout << "No fee record found for Roll Number " << rollNumber << ".\n";
        }
    }

    void displayFeeDetails(int rollNumber) const {
        auto it = fees.find(rollNumber);
        if (it != fees.end()) {
            cout << "Fee Details for Roll Number " << rollNumber << ":\n";
            cout << "Total Fee: " << it->second.first 
                 << ", Fees Paid: " << it->second.second 
                 << ", Remaining: " << (it->second.first - it->second.second) << endl;
        } else {
            cout << "No fee record found for Roll Number " << rollNumber << ".\n";
        }
    }

      // Display fee details of all students
    void displayAllFees() const {
        cout << "Fee Details for All Students:\n";
        for (const auto &entry : fees) {
            cout << "Roll Number: " << entry.first 
                 << ", Total Fee: " << entry.second.first 
                 << ", Fees Paid: " << entry.second.second 
                 << ", Remaining: " << (entry.second.first - entry.second.second) << endl;
        }
    }

    // Save fee data to a file
    void saveToFile() const {
        ofstream outFile(feeFile);
        if (!outFile) {
            cout << "Error saving fee data to file.\n";
            return;
        }
        outFile << fees.size() << "\n";
        for (const auto &entry : fees) {
            outFile << entry.first << " " << entry.second.first << " " << entry.second.second << "\n";
        }
        cout << "Fee data saved successfully.\n";
        cout<<endl;
    }

       // Load fee data from a file
    void loadFromFile() {
        ifstream inFile(feeFile);
        if (!inFile) {
            cout << "No fee data file found. Starting fresh.\n";
            return;}
        int numRecords;
        inFile >> numRecords;
        fees.clear();        //clear existing fee
        for (int i = 0; i < numRecords; ++i) {
            int rollNumber;
            double totalFee, feesPaid;
            inFile >> rollNumber >> totalFee >> feesPaid;
            fees[rollNumber] = {totalFee, feesPaid};
        }
        cout << "Fee data loaded successfully.\n";
    }
};

/// School Management System (SMS) that manage all student, teacher, course class
class SchoolManagementSystem {
private:
    vector<Student> students;            // List of students
    vector<Teacher> teachers;           // List of teachers
    vector<Course> courses;             // List of courses

    string studentFile = "students.txt";       //student information file name 
    string teacherFile = "teachers.txt";         // teacher information file name 
    string courseFile = "courses.txt";          // course information file name

    
  
     // Method to check if a student ID (roll number) is unique
     //   true if the roll number is not found in the list of students (unique)
     //   false if the roll number already exists in the list of students
    bool isStudentIdUnique(int rollNumber) const {
        for (const Student &student : students) {
            if (student.getRollNumber() == rollNumber)
                return false;           // Roll number already exists
        }
        return true;           // Roll number is unique
    }


    bool isTeacherIdUnique(int teacherId) const {
        for (const Teacher &teacher : teachers) {
            if (teacher.getTeacherId() == teacherId)
                return false;         //teacher ID is exits
        }
        return true;             ///teacher ID is unique
    }


    bool isCourseIdUnique(int courseId) const {
        for (const Course &course : courses) {
            if (course.getCourseId() == courseId)
                return false;        //course ID is exits
        }
        return true;            //Course ID is unique
    }

public:
    SchoolManagementSystem() { loadFromFile(); }         //constructor load data from file
    ~SchoolManagementSystem() { saveToFile(); }          //destructor save data to file

    void addStudent(const string &name, int rollNumber) {    //for adding students
        if (isStudentIdUnique(rollNumber)) {
            students.emplace_back(name, rollNumber);
            cout << "Student added: " << name << endl;
        } else {
            cout << "Roll Number already exists. Try again with a unique ID.\n";
        }
    }

    void addTeacher(const string &name, int teacherId) {      //for adding teacher
        if (isTeacherIdUnique(teacherId)) {
            teachers.emplace_back(name, teacherId);
            cout << "Teacher added: " << name << endl;
        } else {
            cout << "Teacher ID already exists. Try again with a unique ID.\n";
        }
    }

    void addCourse(const string &name, int courseId) {       //for adding course
        if (isCourseIdUnique(courseId)) {
            courses.emplace_back(name, courseId);
            cout << "Course added: " << name << endl;
        } else {
            cout << "Course ID already exists. Try again with a unique ID.\n";
        }
    }

    void removeStudent(int rollNumber) {           //for remove students
        for (auto it = students.begin(); it != students.end(); ++it) {
            if (it->getRollNumber() == rollNumber) {
                cout << "Removing student: " << it->getName() << endl;
                students.erase(it);
                return;
            }
        }
        cout << "Student with Roll No " << rollNumber << " not found." << endl;
    }

    void removeTeacher(int teacherId) {         //for remove teacher
        for (auto it = teachers.begin(); it != teachers.end(); ++it) {
            if (it->getTeacherId() == teacherId) {
                cout << "Removing teacher: " << it->getName() << endl;
                teachers.erase(it);
                return;
            }
        }
        cout << "Teacher with ID " << teacherId << " not found." << endl;
    }

    void removeCourse(int courseId) {               //for remove course 
        for (auto it = courses.begin(); it != courses.end(); ++it) {
            if (it->getCourseId() == courseId) {
                cout << "Removing course: " << it->getName() << endl;
                courses.erase(it);
                return;
            }
        }
        cout << "Course with ID " << courseId << " not found." << endl;
    }

    void displayStudents() const {           //display students
        cout << "STUDENT'S LIST:\n";
        for (const Student &student : students) {
            cout << "Name: " << student.getName() << ", Roll No: " << student.getRollNumber() << endl;
        }
    }

    void displayTeachers() const {               //display teachers
        cout << "TEACHER'S LIST:\n";
        for (const Teacher &teacher : teachers) {
            cout << "Name: " << teacher.getName() << ", ID: " << teacher.getTeacherId() << endl;
        }
    }

    void displayCourses() const {           //display courses
        cout << "COURSE LIST:\n";
        for (const Course &course : courses) {
            cout << "Name: " << course.getName() << ", ID: " << course.getCourseId() << endl;
        }
    }

    void displayAllDetails() const {       ///display the details of students, teachers, courses
    displayStudents();
    cout<<endl;
    displayTeachers();
    cout<<endl;
    displayCourses();
    }

    void markAttendance(int rollNumber, bool present) {       //function for marking attendance
        for (Student &student : students) {
            if (student.getRollNumber() == rollNumber) {
                student.markAttendance(present);
                cout << "Attendance marked for: " << student.getName() << endl;
                return;
            }
        }
        cout << "Student with Roll No " << rollNumber << " not found." << endl;
    }


    // Method to load all data (students, courses, and fees) from files
    void loadFromFile() {

            // Open input file streams for students, teachers, and courses
        ifstream studentIn(studentFile), teacherIn(teacherFile), courseIn(courseFile);           
        if (studentIn) {
            int studentCount;     // /Variable to store the number of students
            studentIn >> studentCount;             // Read the number of students from the file
            students.clear();                    // Clear any existing data in the students vector

            for (int i = 0; i < studentCount; ++i) {
                Student student;               // Temporary student object
                student.loadFromFile(studentIn);                  // Load student data from file
                students.push_back(student);                     // Add the student to the students vector
            }
        }

        if (teacherIn) {
            int teacherCount;                   
            teacherIn >> teacherCount;
            teachers.clear();
            for (int i = 0; i < teacherCount; ++i) {
                Teacher teacher;
                teacher.loadFromFile(teacherIn);   //load teacher data from file
                teachers.push_back(teacher);         //add new teacher to the teacher vector
            }
        }

        if (courseIn) {
            int courseCount;
            courseIn >> courseCount;
            courses.clear();
            for (int i = 0; i < courseCount; ++i) {
                Course course;
                course.loadFromFile(courseIn);
                courses.push_back(course);
            }
        }
    }

    // Method to save all data (students, courses, and fees) to files
    void saveToFile() const {

        // Open output file streams for students, teachers, and courses
        ofstream studentOut(studentFile), teacherOut(teacherFile), courseOut(courseFile);

        studentOut << students.size() << "\n";     // Write the number of students to the student file

        for (const Student &student : students) {           // Loop through each student and save their data to the file
            student.saveToFile(studentOut);                  // Call the saveToFile method of the Student class
        
        }

     // Write the number of teachers to the teacher file
        teacherOut << teachers.size() << "\n";
        for (const Teacher &teacher : teachers) {
            teacher.saveToFile(teacherOut);                   // Call the saveToFile method of the Teacher class
        }

      // Write the number of courses to the course file
        courseOut << courses.size() << "\n";            
        for (const Course &course : courses) {
            course.saveToFile(courseOut);                  // Call the saveToFile method of the Course class

        }
    }
};

// Main function drives the program execution
int main(){
    SchoolManagementSystem sms;         //create object sms for SchoolManagementSystem
    FeeManagement feeManager;            //create object feeManager for Fee Management
    int choice;
    char z;

    do {
        // display the main menu
        cout << "\n\t\t\t\t--------------------------\t\t\t\t\n";
        cout << "\t\t\t\t SCHOOL MANAGEMENT SYSTEM \t\t\t\t";
        cout << "\n\t\t\t\t--------------------------\t\t\t\t\n";
        cout << "\n\tPress any key to continue: ";
        cin >> z;
        cout<<"\n=============================== MAIN MENU ====================================\t\n";
        cout<<endl;
        cout<<"1. ADD\n";
        cout<<"2. REMOVE\n";
        cout<<"3. MARK ATTENDANCE\n";
        cout<<"4. FEE MANAGEMENT\n";
        cout<<"5. DISPLAY\n";
        cout<<"6. EXIT\n";
        cout<<"\n==============================================================================\t\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cout
        <<endl;

        switch (choice) {
            case 1: {
                int subChoice;
                cout << "1. Add Student\n2. Add Teacher\n3. Add Course\n";
                cout << "Enter your choice: ";
                cin >> subChoice;
                if (subChoice == 1) {            //Add Students
                    string name;
                    int rollNumber;
                    cout << "Enter Student Name: ";
                    cin >> ws;
                    getline(cin, name);    ///read the line from input stream (cin)
                    cout << "Enter Roll Number: ";
                    cin >> rollNumber;
                    sms.addStudent(name, rollNumber);  
                }
                else if (subChoice == 2) {         // Add Teachers
                    string name;
                    int teacherId;
                    cout << "Enter Teacher Name: ";
                    cin >> ws;
                    getline(cin, name);
                    cout << "Enter Teacher ID: ";
                    cin >> teacherId;
                    sms.addTeacher(name, teacherId);
                } 
                 else if (subChoice == 3) {         /// Add Courses
                    string name;
                    int courseId;
                    cout << "Enter Course Name: ";
                    cin >> ws;
                    getline(cin, name);
                    cout << "Enter Course ID: ";
                    cin >> courseId;
                    sms.addCourse(name, courseId);
                }
                break;
            }

            case 2: {
                int subChoice;
                cout << "1. Remove Student\n2. Remove Teacher\n3. Remove Course\n";
                cout << "Enter your choice: ";
                cin >> subChoice;

                if (subChoice == 1) {           // Remove Student
                    int rollNumber;
                    cout << "Enter Roll Number of Student: ";
                    cin >> rollNumber;
                    sms.removeStudent(rollNumber);
                } 
                else if (subChoice == 2) {          // Remove Teacher
                    int teacherId;
                    cout << "Enter Teacher ID: ";
                    cin >> teacherId;
                    sms.removeTeacher(teacherId);
                }
                 else if (subChoice == 3) {            // Remove Course
                    int courseId;
                    cout << "Enter Course ID: ";
                    cin >> courseId;
                    sms.removeCourse(courseId);  }
                break;
            }

            case 3: {                    /// Mark Attendance for each students
                int rollNumber;
                char attendance;
                cout << "Enter Roll Number: ";
                cin >> rollNumber;
                cout << "Mark Attendance (P/A): ";
                cin >> attendance;
                sms.markAttendance(rollNumber, attendance == 'P');
                break;
            }

            case 4: {
                 int subChoice;
                 cout << "1. Add Fee Record\n2. Pay Fees\n3. Display Fee Details\n4. Display All Fees\n";
                 cout<<endl;
                 cout << "Enter your choice: ";
                 cin >> subChoice;
                 if (subChoice == 1) {       /// Add Fee for each student
                     int rollNumber;
                     double totalFee;
                     cout << "Enter Roll Number: ";
                     cin >> rollNumber;
                     cout << "Enter Total Fee: ";
                     cin >> totalFee;
                     feeManager.addFee(rollNumber, totalFee);
                }
                else if (subChoice == 2) {         ///  Pay Fees 
                     int rollNumber;
                     double amount;
                     cout << "Enter Roll Number: ";
                     cin >> rollNumber;
                     cout << "Enter Payment Amount: ";
                     cin >> amount;
                     feeManager.payFee(rollNumber, amount);
                }
                else if (subChoice == 3) {           // Display Fee Details
                      int rollNumber;
                     cout << "Enter Roll Number: ";
                     cin >> rollNumber;
                     feeManager.displayFeeDetails(rollNumber);
                }
                 else if (subChoice == 4) {            // Display all fees 
                     feeManager.displayAllFees();
                }
                 else {
                     cout << "Invalid choice. Try again.\n";
                }
                 break;
            }

            case 5: {
                int subChoice;
                cout << "1. Display Students\n2. Display Teachers\n3. Display Courses\n4. Display All Details";
                cout<<endl;
                cout << "Enter your choice: ";
                cin >> subChoice;
                cout<<endl;
                if (subChoice == 1) sms.displayStudents();         //display all students details 
                else if (subChoice == 2) sms.displayTeachers();    //display all teachers details
                else if (subChoice == 3) sms.displayCourses();     //display all course details
                else if (subChoice == 4) sms.displayAllDetails();   //display all details of students , teachers, courses
                break;
            }
            case 6: 
                cout << "Exiting...";
                cout<<endl;
                cout<<endl;
                cout<<endl;
                cout << "\n\n\n*************************   T H A N K   Y O U    ******************************\t";
                break;
            default:
               cout << "Invalid choice. Please try again." << endl;
            }
    } while(choice != 6);

    return 0;
}