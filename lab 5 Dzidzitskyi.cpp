#include <iostream>
#include <string>
#include <vector>
#include <windows.h>

using namespace std;


class Employee {
protected:
    string name;
public:
    Employee(const string& name) : name(name) {}
    virtual ~Employee() = default;

    string getName() const { return name; }

    virtual double calculateSalary() const = 0;
};


class HourlyEmployee : public Employee {
    double hourlyRate;
    int hoursWorked;
public:
    HourlyEmployee(const string& name, double rate, int hours)
        : Employee(name), hourlyRate(rate), hoursWorked(hours) {
    }

    double calculateSalary() const override {
        return hourlyRate * hoursWorked;
    }
};


class SalariedEmployee : public Employee {
    double fixedSalary;
public:
    SalariedEmployee(const string& name, double salary)
        : Employee(name), fixedSalary(salary) {
    }

    double calculateSalary() const override {
        return fixedSalary;
    }
};

int main() {
    
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    vector<Employee*> staff = {
        
        new HourlyEmployee("Іваненко Іван", 250.0, 160),
        new SalariedEmployee("Петренко Олена", 35000.0),
        
        new HourlyEmployee("Коваленко Тарас", 320.5, 120),
        new SalariedEmployee("Сидоренко Марія", 42000.0)
    };

    for (const Employee* emp : staff) {
        cout << emp->getName() << " - нараховано: "
            << emp->calculateSalary() << " грн\n";
    }

    for (Employee* emp : staff) {
        delete emp;
    }

    return 0;
}
