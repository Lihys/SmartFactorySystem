#ifndef __FLOOR_TECHNICIAN_H
#define __FLOOR_TECHNICIAN_H

#include "Employee.h"
#include "Machine.h"
#include "WorkOrder.h"

class FloorTechnician : virtual public Employee
{
private:
    int stationCode;
    int producedUnits;
    char* specialty;
    int repairedTickets;

public:
    FloorTechnician(int id = 0, const char* name = "", int shiftNumber = 1, double baseSalary = 0.0,
                    int stationCode = 0, int producedUnits = 0, const char* specialty = "", int repairedTickets = 0);
    FloorTechnician(const FloorTechnician& other) = delete;
    FloorTechnician(FloorTechnician&& other) noexcept;
    ~FloorTechnician() override;

    FloorTechnician& operator=(const FloorTechnician& other) = delete;
    FloorTechnician& operator=(FloorTechnician&& other) noexcept;

    int getStationCode() const;
    int getProducedUnits() const;
    const char* getSpecialty() const;
    int getRepairedTickets() const;

    void setStationCode(int newStation);
    void setProducedUnits(int newUnits);
    void setSpecialty(const char* newSpecialty);
    void setRepairedTickets(int newTickets);

    void operateMachine(Machine& m, WorkOrder& order);
    void repairMachine(Machine& m);

    double calculateMonthlySalary() const override;
    void printInfo() const override;
    Employee* clone() const override;
};

#endif // __FLOOR_TECHNICIAN_H
