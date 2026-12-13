#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

class Employee
{
private:
    int empId;
    string name;
    double salary;
    int performanceRating;

public:
    Employee(int id, const string &empName,
             double sal, int rating)
    {
        empId = id;
        name = empName;
        salary = sal;
        performanceRating = rating;
    }

    double calculateBonus() const
    {
        double bonusPercentage = 0;

        switch (performanceRating)
        {
        case 5:
            bonusPercentage = 20;
            break;

        case 4:
            bonusPercentage = 15;
            break;

        case 3:
            bonusPercentage = 10;
            break;

        case 2:
            bonusPercentage = 5;
            break;

        case 1:
            bonusPercentage = 0;
            break;
        }

        return salary * bonusPercentage / 100;
    }

    void displayDetails() const
    {
        cout << fixed << setprecision(0);

        cout << "ID: "
             << setw(3) << setfill('0') << empId
             << setfill(' ')
             << " | Name: " << name
             << " | Salary: " << salary
             << " | Rating: " << performanceRating
             << " | Bonus: " << calculateBonus()
             << endl;
    }

    double getBonus() const
    {
        return calculateBonus();
    }

    string getName() const
    {
        return name;
    }
};

int main()
{
    Employee employees[5] =
        {
            Employee(1, "Raj Kumar", 50000, 4),
            Employee(2, "Priya Singh", 60000, 5),
            Employee(3, "Arun Patel", 45000, 3),
            Employee(4, "Deepa Sharma", 55000, 4),
            Employee(5, "Vikram Singh", 52000, 2)};

    for (int i = 0; i < 5; i++)
        employees[i].displayDetails();

    int maxIndex = 0;

    for (int i = 1; i < 5; i++)
    {
        if (employees[i].getBonus() >
            employees[maxIndex].getBonus())
        {
            maxIndex = i;
        }
    }

    cout << "Employee with Maximum Bonus: "
         << employees[maxIndex].getName()
         << " with Bonus: "
         << employees[maxIndex].getBonus()
         << endl;

    return 0;
}