#ifndef __FACTORY_H
#define __FACTORY_H

#include <iostream>
#include "FactoryConfig.h"
#include "Employee.h"
#include "ProductionLine.h"
#include "Machine.h"
#include "WorkOrder.h"
using namespace std;

class Factory
{
private:
    char* factoryName;
    FactoryConfig config;
    Employee** employees;
    int employeeCount;
    int employeeCapacity;
    ProductionLine** lines;
    int lineCount;
    int lineCapacity;
    Machine** machines;
    int machineCount;
    int machineCapacity;
    WorkOrder** allOrders;
    int totalOrderCount;
    int orderCapacity;

public:
    Factory(const char* name, int maxEmp, int maxLines, int maxMachines, int maxOrders, double overtimeRate);
    Factory(const Factory& other) = delete;
    Factory(Factory&& other) noexcept = delete;
    ~Factory();

    Factory& operator=(const Factory& other) = delete;
    Factory& operator=(Factory&& other) noexcept = delete;

    const char* getFactoryName() const;
    const FactoryConfig& getConfig() const;
    int getEmployeeCount() const;
    int getLineCount() const;
    int getMachineCount() const;
    int getTotalOrderCount() const;

    void setFactoryName(const char* newName);

    Factory& operator+=(Employee* emp);
    bool addMachine(Machine* m);
    bool addProductionLine(int lineId, Machine* initialMachine = nullptr);
    bool moveMachine(int machineId, int fromLineId, int toLineId);
    bool addWorkOrder(WorkOrder* order, int lineId);

    double calculateTotalPayroll() const;
    void printAllQualityLogs() const;

    Employee* operator[](int index) const;

    friend ostream& operator<<(ostream& os, const Factory& f);
};

#endif // __FACTORY_H
