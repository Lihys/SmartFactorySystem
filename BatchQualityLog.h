#ifndef __BATCH_QUALITY_LOG_H
#define __BATCH_QUALITY_LOG_H

class BatchQualityLog
{
private:
    char** records;
    int capacity;
    int count;

public:
    explicit BatchQualityLog(int capacity = 10);
    BatchQualityLog(const BatchQualityLog& other);
    BatchQualityLog(BatchQualityLog&& other) noexcept;
    ~BatchQualityLog();

    BatchQualityLog& operator=(const BatchQualityLog& other);
    BatchQualityLog& operator=(BatchQualityLog&& other) noexcept;

    int getCapacity() const;
    int getCount() const;
    const char* getRecord(int index) const;

    bool addRecord(const char* entry);
};

#endif // __BATCH_QUALITY_LOG_H
