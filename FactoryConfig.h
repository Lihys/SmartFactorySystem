#ifndef __FACTORY_CONFIG_H
#define __FACTORY_CONFIG_H

class FactoryConfig
{
private:
    int maxEmployees;
    int maxLines;
    int maxMachines;
    int maxOrders;
    double overtimeRate;

public:
    FactoryConfig(int maxEmployees = 50, int maxLines = 10, int maxMachines = 20,
                  int maxOrders = 100, double overtimeRate = 1.25);
    FactoryConfig(const FactoryConfig& other) = default;
    FactoryConfig(FactoryConfig&& other) noexcept = default;
    ~FactoryConfig() = default;

    FactoryConfig& operator=(const FactoryConfig& other) = default;
    FactoryConfig& operator=(FactoryConfig&& other) noexcept = default;

    int getMaxEmployees() const;
    int getMaxLines() const;
    int getMaxMachines() const;
    int getMaxOrders() const;
    double getOvertimeRate() const;

    void setMaxEmployees(int newMax);
    void setMaxLines(int newMax);
    void setMaxMachines(int newMax);
    void setMaxOrders(int newMax);
    void setOvertimeRate(double newRate);
};

#endif // __FACTORY_CONFIG_H
