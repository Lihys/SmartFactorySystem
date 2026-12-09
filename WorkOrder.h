#ifndef WORKORDER_H
#define WORKORDER_H

#include "BatchQualityLog.h"

class WorkOrder
{
    private:
        int orderId;
        char* description;
        int targetQty;
        bool qualityApproved;
        BatchQualityLog qualityLog;

    public:
        // Keren's 4: 
        WorkOrder(int orderId, char* description, int targetQty);
        WorkOrder(const WorkOrder& other);
        WorkOrder& operator=(const WorkOrder& other);
        ~WorkOrder();

        // gets:
        int getOrderId() const;
        const char* getDescription() const;
        int getTargetQty() const;
        int getCompletedQty() const;
        bool isQualityApproved() const;
        const BatchQualityLog& getQualityLog() const;

        // sets:
        void setDescription(const char* description);

        void addCompletedUnits(int amount);
        void recordQualityCheck(bool approved, const char* record);
        bool isCompleted() const;

        // operator overloading:
        bool operator==(const WorkOrder& other) const;
        WorkOrder& operator++(); // prefix
        WorkOrder operator++(int); //postfix

        void print() const;

};

#endif