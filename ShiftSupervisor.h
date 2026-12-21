#ifndef __SHIFTSUPERVISOR_H
#define __SHIFTSUPERVISOR_H

#include "FloorTechnician.h"
#include "QualityInspector.h"

class ProductionLine;

class ShiftSupervisor : public FloorTechnician, public QualityInspector
{
private:
    ProductionLine* managedLine;
    double managementBonus;

public:
    ShiftSupervisor(int id = 0, const char* name = "", int shiftNumber = 1, double baseSalary = 0.0,
                    int stationCode = 0, int producedUnits = 0, const char* specialty = "", int repairedTickets = 0,
                    int inspectedBatches = 0, int rejectedBatches = 0, int certificationLevel = 1,
                    ProductionLine* managedLine = nullptr, double managementBonus = 0.0);
    ShiftSupervisor(const ShiftSupervisor& other) = delete;
    ShiftSupervisor(ShiftSupervisor&& other) noexcept;
    ~ShiftSupervisor() override = default;

    ShiftSupervisor& operator=(const ShiftSupervisor& other) = delete;
    ShiftSupervisor& operator=(ShiftSupervisor&& other) noexcept;

    ProductionLine* getManagedLine() const;
    double getManagementBonus() const;

    void setManagedLine(ProductionLine* line);
    void setManagementBonus(double bonus);

    void assignLine(ProductionLine* line);

    double calculateMonthlySalary() const override;
    void printInfo() const override;
    Employee* clone() const override;
};

#endif // __SHIFTSUPERVISOR_H
