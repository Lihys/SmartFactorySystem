#ifndef QUALITYINSPECTOR_H
#define QUALITYINSPECTOR_H

#include "Employee.h"


class QualityInspector : virtual public Employee
{
    private:
        int inspectedBatches;
        int rejectedBatches;
        int certificationLevel;

    public:
        QualityInspector( int inspectedBatches, int rejectedBatches, int certificationLevel);

        // Gets:
        int getInspectedBatches() const;
        int getRejectedBatches() const;
        int getCertificationLevel() const;

        // Sets:
        void setCertificationLevel(int level);

        // Operation overloading:
        bool operator==(const Employee& other) const;

        // Quality Inspector jobs:
        void inspectOrder(WorkOrder& order, bool approved, const char* record);

        void print() const ;
};

#endif