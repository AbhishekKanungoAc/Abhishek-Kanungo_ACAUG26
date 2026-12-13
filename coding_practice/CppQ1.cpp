#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

class Student
{
private:
    int rollNumber;
    string name;
    double percentage;
    static int totalStudents;

public:
    Student(int roll, const string& studentName)
    {
        rollNumber = roll;
        name = studentName;
        percentage = 0;
        totalStudents++;
        cout << "[Student Created] Roll: " << rollNumber
             << ", Name: " << name << endl;
    }

    Student(const Student& other)
    {
        rollNumber = other.rollNumber;
        name = other.name;
        percentage = other.percentage;
        totalStudents++;
        cout << "[Copy Constructor Called]" << endl;
    }

    ~Student()
    {
        totalStudents--;
        cout << "[Student Deleted] Roll: "
             << rollNumber << endl;
    }

    void setPercentage(double percent)
    {
        if (percent >= 0 && percent <= 100)
            percentage = percent;
    }

    double getPercentage() const
    {
        return percentage;
    }

    char calculateGrade() const
    {
        if (percentage >= 80)
            return 'A';
        else if (percentage >= 70)
            return 'B';
        else if (percentage >= 60)
            return 'C';
        else if (percentage >= 50)
            return 'D';
        else
            return 'F';
    }

    int getRollNumber() const
    {
        return rollNumber;
    }

    string getName() const
    {
        return name;
    }

    bool operator==(const Student& other) const
    {
        return rollNumber == other.rollNumber;
    }

    static int getTotalStudents()
    {
        return totalStudents;
    }

    friend ostream& operator<<(ostream& out, const Student& student);
};

int Student::totalStudents = 0;

ostream& operator<<(ostream& out, const Student& student)
{
    out << fixed << setprecision(1);
    out << "Roll: " << student.rollNumber
        << " | Name: " << student.name
        << " | Percentage: " << student.percentage << "%"
        << " | Grade: " << student.calculateGrade();

    return out;
}

int main()
{
    vector<Student> students;

    students.emplace_back(101, "Raj Kumar");
    students.emplace_back(102, "Priya Singh");
    students.emplace_back(103, "Arun Patel");
    students.emplace_back(104, "Deepa Sharma");
    students.emplace_back(105, "Vikram Singh");

    students[0].setPercentage(86.6);
    students[1].setPercentage(90.8);
    students[2].setPercentage(70.0);
    students[3].setPercentage(80.0);
    students[4].setPercentage(55.0);

    cout << "\nStudent Details:\n";

    for (const Student& student : students)
        cout << student << endl;

    cout << "\nTotal Students: "
         << Student::getTotalStudents() << endl;

    int highestIndex = 0;
    int lowestIndex = 0;

    for (int i = 1; i < students.size(); i++)
    {
        if (students[i].getPercentage() >
            students[highestIndex].getPercentage())
            highestIndex = i;

        if (students[i].getPercentage() <
            students[lowestIndex].getPercentage())
            lowestIndex = i;
    }

    cout << "Highest Percentage: "
         << students[highestIndex].getName()
         << " (" << students[highestIndex].getPercentage()
         << "%)" << endl;

    cout << "Lowest Percentage: "
         << students[lowestIndex].getName()
         << " (" << students[lowestIndex].getPercentage()
         << "%)" << endl;

    int gradeA = 0, gradeB = 0, gradeC = 0;
    int gradeD = 0, gradeF = 0;

    for (const Student& student : students)
    {
        char grade = student.calculateGrade();

        if (grade == 'A')
            gradeA++;
        else if (grade == 'B')
            gradeB++;
        else if (grade == 'C')
            gradeC++;
        else if (grade == 'D')
            gradeD++;
        else
            gradeF++;
    }

    cout << "\nGrade Distribution:\n";
    cout << "Grade A: " << gradeA << " students\n";
    cout << "Grade B: " << gradeB << " students\n";
    cout << "Grade C: " << gradeC << " students\n";
    cout << "Grade D: " << gradeD << " students\n";
    cout << "Grade F: " << gradeF << " students\n";

    Student copiedStudent = students[0];

    cout << "Total Students after copy: "
         << Student::getTotalStudents() << endl;

    if (students[0] == copiedStudent)
        cout << "Roll numbers match." << endl;
    else
        cout << "Roll numbers do not match." << endl;

    return 0;
}