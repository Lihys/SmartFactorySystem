#include <iostream>
#include <cstring>
#include "Factory.h"
#include "FloorTechnician.h"
#include "QualityInspector.h"
#include "ShiftSupervisor.h"
#include "Machine.h"
#include "WorkOrder.h"

using namespace std;

void clearInputBuffer();
void readLine(const char* prompt, char* buffer, int size);
int readInt(const char* prompt);
double readDouble(const char* prompt);

void printMenu();
void hireEmployeeAction(Factory& factory);
void addMachineOrLineAction(Factory& factory);
void moveMachineAction(Factory& factory);
void createWorkOrderAction(Factory& factory);
void operateOrRepairAction(Factory& factory);
void inspectWorkOrderAction(Factory& factory);
void showFactoryReportAction(const Factory& factory);
void compareEntitiesAction(const Factory& factory);

int main()
{
    char* factoryName = new char[120];
    readLine("Enter factory name: ", factoryName, 120);

    int maxEmp = readInt("Enter max employees: ");
    int maxLines = readInt("Enter max production lines: ");
    int maxMachines = readInt("Enter max machines: ");
    int maxOrders = readInt("Enter max work orders: ");
    double overtimeRate = readDouble("Enter overtime rate (e.g. 1.25): ");

    Factory factory(factoryName, maxEmp, maxLines, maxMachines, maxOrders, overtimeRate);
    delete[] factoryName;

    int choice = -1;
    do
    {
        printMenu();
        choice = readInt("Select an action (1-8, 0 to exit): ");

        switch (choice)
        {
        case 1:
            hireEmployeeAction(factory);
            break;
        case 2:
            addMachineOrLineAction(factory);
            break;
        case 3:
            moveMachineAction(factory);
            break;
        case 4:
            createWorkOrderAction(factory);
            break;
        case 5:
            operateOrRepairAction(factory);
            break;
        case 6:
            inspectWorkOrderAction(factory);
            break;
        case 7:
            showFactoryReportAction(factory);
            break;
        case 8:
            compareEntitiesAction(factory);
            break;
        case 0:
            cout << "Shutting down factory system..." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
            break;
        }
    } while (choice != 0);

    return 0;
}

void clearInputBuffer()
{
    int ch = 0;
    while ((ch = cin.get()) != '\n' && ch != EOF)
    {
    }
}

void readLine(const char* prompt, char* buffer, int size)
{
    cout << prompt;
    cin.getline(buffer, size);
    if (cin.fail())
    {
        cin.clear();
        clearInputBuffer();
    }
}

int readInt(const char* prompt)
{
    int value = 0;
    cout << prompt;
    while (!(cin >> value))
    {
        cin.clear();
        clearInputBuffer();
        cout << "Invalid integer. " << prompt;
    }
    clearInputBuffer();
    return value;
}

double readDouble(const char* prompt)
{
    double value = 0.0;
    cout << prompt;
    while (!(cin >> value))
    {
        cin.clear();
        clearInputBuffer();
        cout << "Invalid number. " << prompt;
    }
    clearInputBuffer();
    return value;
}

void printMenu()
{
    cout << endl << "=== SmartFactorySystem Menu ===" << endl;
    cout << "1. Hire and add employee to Factory (+=)" << endl;
    cout << "2. Add Machine or open ProductionLine" << endl;
    cout << "3. Move Machine between ProductionLines" << endl;
    cout << "4. Create WorkOrder and attach to ProductionLine" << endl;
    cout << "5. Operate/repair Machine or advance WorkOrder (++)" << endl;
    cout << "6. Inspect WorkOrder and log quality record" << endl;
    cout << "7. Show Factory report (<<), quality logs, and payroll" << endl;
    cout << "8. Compare employees or work orders (==)" << endl;
    cout << "0. Exit" << endl;
}

void hireEmployeeAction(Factory& factory)
{
    int role = readInt("Role (1 - FloorTechnician, 2 - QualityInspector, 3 - ShiftSupervisor): ");
    int id = readInt("Employee ID: ");
    char* name = new char[100];
    readLine("Full name: ", name, 100);
    int shift = readInt("Shift number: ");
    double salary = readDouble("Base salary: ");

    Employee* emp = nullptr;

    if (role == 1)
    {
        int station = readInt("Station code: ");
        int units = readInt("Initial produced units: ");
        char* specialty = new char[100];
        readLine("Technical specialty: ", specialty, 100);
        int tickets = readInt("Repaired tickets: ");
        emp = new FloorTechnician(id, name, shift, salary, station, units, specialty, tickets);
        delete[] specialty;
    }
    else if (role == 2)
    {
        int inspected = readInt("Inspected batches: ");
        int rejected = readInt("Rejected batches: ");
        int cert = readInt("Certification level: ");
        emp = new QualityInspector(id, name, shift, salary, inspected, rejected, cert);
    }
    else if (role == 3)
    {
        int station = readInt("Station code: ");
        int units = readInt("Initial produced units: ");
        char* specialty = new char[100];
        readLine("Technical specialty: ", specialty, 100);
        int tickets = readInt("Repaired tickets: ");
        int inspected = readInt("Inspected batches: ");
        int rejected = readInt("Rejected batches: ");
        int cert = readInt("Certification level: ");
        double bonus = readDouble("Management bonus: ");
        emp = new ShiftSupervisor(id, name, shift, salary, station, units, specialty, tickets,
                                    inspected, rejected, cert, nullptr, bonus);
        delete[] specialty;
    }
    else
    {
        cout << "Unknown role." << endl;
        delete[] name;
        return;
    }

    factory += emp;
    delete[] name;
}

void addMachineOrLineAction(Factory& factory)
{
    int mode = readInt("Add (1 - Machine, 2 - ProductionLine): ");
    if (mode == 1)
    {
        int machineId = readInt("Machine ID: ");
        char* model = new char[100];
        readLine("Machine model: ", model, 100);
        Machine* m = new Machine(machineId, model);
        if (!factory.addMachine(m))
        {
            delete m;
            cout << "Failed to add machine." << endl;
        }
        delete[] model;
    }
    else if (mode == 2)
    {
        int lineId = readInt("New ProductionLine ID: ");
        if (!factory.addProductionLine(lineId, nullptr))
        {
            cout << "Failed to add production line." << endl;
        }
    }
    else
    {
        cout << "Invalid selection." << endl;
    }
}

void moveMachineAction(Factory& factory)
{
    int machineId = readInt("Machine ID to move: ");
    int fromLineId = readInt("Source ProductionLine ID: ");
    int toLineId = readInt("Target ProductionLine ID: ");

    if (factory.moveMachine(machineId, fromLineId, toLineId))
    {
        cout << "Machine moved successfully." << endl;
    }
    else
    {
        cout << "Failed to move machine." << endl;
    }
}

void createWorkOrderAction(Factory& factory)
{
    int orderId = readInt("WorkOrder ID: ");
    char* desc = new char[200];
    readLine("Description: ", desc, 200);
    int targetQty = readInt("Target quantity: ");
    int logCap = readInt("Quality log capacity: ");
    int lineId = readInt("Target ProductionLine ID: ");

    WorkOrder* order = new WorkOrder(orderId, desc, targetQty, logCap);
    if (!factory.addWorkOrder(order, lineId))
    {
        delete order;
        cout << "Failed to add work order." << endl;
    }
    delete[] desc;
}

void operateOrRepairAction(Factory& factory)
{
    int empIndex = readInt("Employee index in Factory []: ");
    Employee* emp = factory[empIndex];
    FloorTechnician* tech = dynamic_cast<FloorTechnician*>(emp);
    if (tech == nullptr)
    {
        cout << "Selected employee is not a FloorTechnician/ShiftSupervisor." << endl;
        return;
    }

    int op = readInt("Action (1 - Advance WorkOrder (++), 2 - Repair/Operate note): ");
    if (op == 1)
    {
        cout << "Use WorkOrder pointer from Factory line in .cpp implementation to apply ++." << endl;
        cout << "Technician #" << tech->getId() << " produced units: " << tech->getProducedUnits() << endl;
    }
    else if (op == 2)
    {
        cout << "Technician #" << tech->getId() << " repaired tickets: " << tech->getRepairedTickets() << endl;
    }
}

void inspectWorkOrderAction(Factory& factory)
{
    int empIndex = readInt("Inspector/Supervisor index in Factory []: ");
    Employee* emp = factory[empIndex];
    QualityInspector* inspector = dynamic_cast<QualityInspector*>(emp);
    if (inspector == nullptr)
    {
        cout << "Selected employee cannot inspect orders." << endl;
        return;
    }

    int passedInput = readInt("Batch passed? (1 - Yes, 0 - No): ");
    char* note = new char[200];
    readLine("Inspection note: ", note, 200);
    cout << "Prepared inspection (" << (passedInput != 0 ? "PASS" : "FAIL") << "): " << note << endl;
    delete[] note;
}

void showFactoryReportAction(const Factory& factory)
{
    cout << factory;
    factory.printAllQualityLogs();
    cout << "Total monthly payroll: " << factory.calculateTotalPayroll() << endl;
}

void compareEntitiesAction(const Factory& factory)
{
    int idxA = readInt("First employee index: ");
    int idxB = readInt("Second employee index: ");
    Employee* a = factory[idxA];
    Employee* b = factory[idxB];

    if (a != nullptr && b != nullptr)
    {
        cout << ((*a == *b) ? "Employees are equal." : "Employees are not equal.") << endl;
    }
    else
    {
        cout << "Invalid employee index." << endl;
    }
}
