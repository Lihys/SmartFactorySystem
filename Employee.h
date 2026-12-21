#ifndef __EMPLOYEE_H
#define __EMPLOYEE_H

#include <iostream>
using namespace std;

class Employee
{
private:
    int id;
    char* name;
    int shiftNumber;
    double baseSalary;

public:
    Employee(int id = 0, const char* name = "", int shiftNumber = 1, double baseSalary = 0.0);
    Employee(const Employee& other) = delete;
    Employee(Employee&& other) noexcept;
    virtual ~Employee();

    Employee& operator=(const Employee& other) = delete;
    Employee& operator=(Employee&& other) noexcept;

    int getId() const;
    const char* getName() const;
    int getShiftNumber() const;
    double getBaseSalary() const;

    void setId(int newId);
    void setName(const char* newName);
    void setShiftNumber(int newShift);
    void setBaseSalary(double newSalary);

    virtual double calculateMonthlySalary() const = 0;
    virtual void printInfo() const = 0;
    virtual Employee* clone() const = 0;
    virtual bool operator==(const Employee& other) const;
};

#endif // __EMPLOYEE_H
