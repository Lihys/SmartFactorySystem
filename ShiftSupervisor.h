#ifndef SHIFTSUPERVISOR_H
#define SHIFTSUPERVISOR_H

#include "Employee.h"
#include "QualityInspector .h"

class ShiftSupervisor : public FloorTechnician, public QualityInspector
{
    private:
        ProductionLine* managedLine;
        double managementBonus;

    public:
        
        ShiftSupervisor(ProductionLine* managedLine, double managementBonus);

        void setManagementBonus(double bonus);

        bool operator==(const Employee& other) const;


        void print() const;
};

#endif