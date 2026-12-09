#ifndef FLOORTECHNICIAN_H
#define FLOORTECHNICIAN_H

#include "Employee.h"

class FloorTechnician : virtual public Employee
{
    private:
        int stationCode;
        int producedUnits;
        char* specialty;
        int repairedTickets;

    public:
        // Keren's 4:
        FloorTechnician(int stationCode, int producedUnits, char* specialty, int repairedTickets);
        FloorTechnician(const FloorTechnician& other);
        FloorTechnician& operator=(const FloorTechnician& other);
        ~FloorTechnician();

        // Gets:
        int getStationCode() const;
        int getProducedUnits() const;
        const char* getSpecialty() const;
        int getRepairedTickets() const;

        // Sets:
        void setStationCode(int code);
        void setSpecialty(const char* specialty);

        // Operation overloading
        bool operator==(const Employee& other) const override;


        // Floor technician's jobs:
        bool operateMachine(Machine& machine, WorkOrder& order);
        void repairMachine(Machine& machine);

        void print() const;

};

#endif