#ifndef MACHINE_H
#define MACHINE_H

class Machine
{
    private:
        int machineId;
        char* modelName;
        bool operational;
        int workHours;

    public:
        //Keren's 4:
        Machine(int machineId, const char* modelName);
        Machine(const Machine& other);
        Machine& operator=(const Machine& other);
        ~Machine();

        // gets:
        int getMachineId() const;
        const char* getModelName() const;
        bool isOperational() const;
        double getWorkHours() const;

        // sets:
        void setModelName(const char* name);

        // TODO: add functions for machines ?

        void print() const;
};

#endif