#ifndef PRODUCTIONLINE_H
#define PRODUCTIONLINE_H

class ProductionLine
{
    private:
        int lineId;
        const FactoryCOnfig& config;
        Machine* assignedMachine;
        WorkOrder** lineOrders;
        int lineOrderCount;
        ShiftSupervisor* supervisor;

    public:
        ProductionLine(int lineId, const FactoryConfig& config);

        ProductionLine(const ProductionLine& other);
        ProductionLine& operator=(const ProductionLine& other) = delete;
        ~ProductionLine();

        int getLineId() const;
        int getLineOrderCount() const;

        const FactoryConfig& getConfig() const;
        const Machine* getAssignedMachine() const;
        const ShiftSupervisor* getSupervisor() const;

        void assignMachine(Machine& machine);
        void detachMachine();

        void assignSupervisor(ShiftSupervisor& supervisor);
        void detachSupervisor();

        void addOrder(WorkOrder& order);
        void removeOrder(int orderId);

        WorkOrder& operator[](int index);
        const WorkOrder& operator[](int index) const;

        void print() const;

};

#endif