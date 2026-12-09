#ifndef EMPLOYEE_H
#define EMPLOYEE_H

// Abstract Class
class Employee
{
    private:
        int id;
        char* name;
        int shiftNumber;
        double baseSalary;

    public:
        // Keren's four:
        Employee(int id, char* name, int shiftNumber, double baseSalary);
        Employee(const Employee& other);
        Employee& operator=(const Employee& other);
        virtual ~Employee();

        // Gets:
        int getId() const;
        const char* getName() const;
        int getShiftNumber() const;
        double getBaseSalary() const;

        // Sets:
        void setName(const char* name);
        void setShiftNumber(int shiftNumber);
        void setBaseSalary(double salary);

        // Operation-overloading:
        virtual bool operator==(const Employee& other) const;

        // need to add more functions:

        virtual void print() const =0;

};


#endif