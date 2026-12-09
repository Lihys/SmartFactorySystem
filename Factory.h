#ifndef FACTORY_H
#define FACTORY_H

#include <iostream>
#include "FactoryConfig.h"

class Employee;
class ProductionLine;
class Machine;
class WorkOrder;

class Factory
{
private:
    char* factoryName;
    FactoryConfig config;

    Employee** employees;
    int employeeCount;

    ProductionLine** lines;
    int lineCount;

    Machine** machines;
    int machineCount;

    WorkOrder** allOrders;
    int totalOrderCount;

public:
    // Keren's 4:
    Factory(const char* factoryName, const FactoryConfig& config);
    Factory(const Factory& other) = delete;
    Factory& operator=(const Factory& other) = delete;
    ~Factory();

    // Gets:
    const char* getFactoryName() const;
    const FactoryConfig& getConfig() const;
    int getEmployeeCount() const;
    int getMachineCount() const;
    int getLineCount() const;
    int getOrderCount() const;

    // Sets:
    void setFactoryName(const char* name);

    // Employees - operator overloading:
    Factory& operator+=(Employee* employee);
    Employee& operator[](int index);
    const Employee& operator[](int index) const;

    // Machines and production lines:
    void addMachine(int machineId, const char* modelName);
    void addProductionLine(int lineId);
    void assignMachineToLine(int machineId, int lineId);
    void transferMachine(int sourceLineId, int targetLineId);
    void assignSupervisorToLine(int employeeId, int lineId);

    // Work orders:
    void createWorkOrder(int orderId, const char* description, int targetQty);
    void assignOrderToLine(int orderId, int lineId);

    // Factory operations:
    void operateMachine(int employeeId, int lineId, int orderId);
    void repairMachine(int employeeId, int machineId);
    void reportMachineFault(int machineId);
    void inspectOrder(int employeeId, int orderId, bool approved, const char* record);

    // Comparisons:
    bool compareEmployees(int firstId, int secondId);
    bool compareOrders(int firstId, int secondId);

    // Reports:
    double calculateTotalPayroll() const;
    void printAllQualityLogs() const;

    // Output - operator overloading:
    friend std::ostream& operator<<(std::ostream& os, const Factory& factory);

private:
    // Helper functions ---? do we keep these
    Employee* findEmployee(int id);
    Machine* findMachine(int id);
    ProductionLine* findLine(int id);
    WorkOrder* findOrder(int id);
};

#endif