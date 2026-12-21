#ifndef __WORK_ORDER_H
#define __WORK_ORDER_H

#include "BatchQualityLog.h"

class WorkOrder
{
private:
    int orderId;
    char* description;
    int targetQty;
    int completedQty;
    bool qualityApproved;
    BatchQualityLog qualityLog;

public:
    WorkOrder(int orderId = 0, const char* description = "", int targetQty = 0, int logCapacity = 10);
    WorkOrder(const WorkOrder& other);
    WorkOrder(WorkOrder&& other) noexcept;
    ~WorkOrder();

    WorkOrder& operator=(const WorkOrder& other);
    WorkOrder& operator=(WorkOrder&& other) noexcept;

    int getOrderId() const;
    const char* getDescription() const;
    int getTargetQty() const;
    int getCompletedQty() const;
    bool isQualityApproved() const;
    const BatchQualityLog& getQualityLog() const;

    void setOrderId(int newId);
    void setDescription(const char* newDescription);
    void setTargetQty(int newTargetQty);
    void setCompletedQty(int newCompletedQty);
    void setQualityApproved(bool approved);

    bool addQualityRecord(const char* note);

    bool operator==(const WorkOrder& other) const;
    WorkOrder& operator++();
    WorkOrder operator++(int);
};

#endif // __WORK_ORDER_H
