#ifndef __PRODUCTION_LINE_H
#define __PRODUCTION_LINE_H

#include "FactoryConfig.h"
#include "Machine.h"
#include "WorkOrder.h"

class ShiftSupervisor;

class ProductionLine
{
private:
    int lineId;
    const FactoryConfig& config;
    Machine* assignedMachine;
    WorkOrder** lineOrders;
    int lineOrderCount;
    int lineOrderCapacity;
    ShiftSupervisor* supervisor;

public:
    ProductionLine(int lineId, const FactoryConfig& config, Machine* machine = nullptr, int initialOrderCap = 8);
    ProductionLine(const ProductionLine& other) = delete;
    ProductionLine(ProductionLine&& other) noexcept = delete;
    ~ProductionLine();

    ProductionLine& operator=(const ProductionLine& other) = delete;
    ProductionLine& operator=(ProductionLine&& other) noexcept = delete;

    int getLineId() const;
    const FactoryConfig& getConfig() const;
    Machine* getAssignedMachine() const;
    int getLineOrderCount() const;
    ShiftSupervisor* getSupervisor() const;

    void setLineId(int newId);
    void setSupervisor(ShiftSupervisor* newSupervisor);

    void assignMachine(Machine& m);
    Machine* detachMachine();
    bool attachOrder(WorkOrder* order);

    WorkOrder* operator[](int index) const;
};

#endif // __PRODUCTION_LINE_H
