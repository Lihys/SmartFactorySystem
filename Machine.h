#ifndef __MACHINE_H
#define __MACHINE_H

class Machine
{
private:
    int machineId;
    char* modelName;
    bool operational;
    int workHours;

public:
    Machine(int machineId = 0, const char* modelName = "");
    Machine(const Machine& other);
    Machine(Machine&& other) noexcept;
    ~Machine();

    Machine& operator=(const Machine& other);
    Machine& operator=(Machine&& other) noexcept;

    int getMachineId() const;
    const char* getModelName() const;
    bool isOperational() const;
    int getWorkHours() const;

    void setMachineId(int newId);
    void setModelName(const char* newModel);
    void setOperational(bool status);
    void setWorkHours(int hours);

    bool runCycle();
    void reportFault();
    void repair();
};

#endif // __MACHINE_H
