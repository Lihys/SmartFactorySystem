#ifndef __QUALITY_INSPECTOR_H
#define __QUALITY_INSPECTOR_H

#include "Employee.h"
#include "WorkOrder.h"

class QualityInspector : virtual public Employee
{
private:
    int inspectedBatches;
    int rejectedBatches;
    int certificationLevel;

public:
    QualityInspector(int id = 0, const char* name = "", int shiftNumber = 1, double baseSalary = 0.0,
                     int inspectedBatches = 0, int rejectedBatches = 0, int certificationLevel = 1);
    QualityInspector(const QualityInspector& other) = delete;
    QualityInspector(QualityInspector&& other) noexcept = default;
    ~QualityInspector() override = default;

    QualityInspector& operator=(const QualityInspector& other) = delete;
    QualityInspector& operator=(QualityInspector&& other) noexcept = default;

    int getInspectedBatches() const;
    int getRejectedBatches() const;
    int getCertificationLevel() const;

    void setInspectedBatches(int newInspected);
    void setRejectedBatches(int newRejected);
    void setCertificationLevel(int newLevel);

    bool inspectOrder(WorkOrder& order, bool passed, const char* note);

    double calculateMonthlySalary() const override;
    void printInfo() const override;
    Employee* clone() const override;
};

#endif // __QUALITY_INSPECTOR_H