#ifndef FACTORYCONFIG_H
#define FACTORYCONFIG_H

class FactoryCongif
{
    private:
        int maxEmployees;
        int maxLines;
        int maxMachines;
        int maxOrders;
        double overtimeRate;

    public:
        FactoryConfig(int maxEmployees, int maxLines, int maxMachines, int maxOrders, double overtimeRate);

        //get:
        int getMaxEmployees() const;
        int getMaxLines() const;
        int getMaxMachines() const;
        int getMaxOrders() const;
        double getOvertimeRate() const;

        // set:
        void setOvertimeRate(double rate);

        void printInfo() const;
};

#endif