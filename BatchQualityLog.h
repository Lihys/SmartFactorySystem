#ifndef BATCHQUALITYLOG_H
#define BATCHQUALITYLOG_H

class BatchQualityLog
{
    private:
        char** records;
        int capacity;
        int count;

    public: 
        // Keren's four:
        BatchQualityLog(int capacity);
        BatchQualityLog(const BatchQualityLog& other);
        ~BatchQualityLog(); 
        BatchQualityLog& operator= (const BatchQualityLog& other);

        // gets:
        int getCapacity() const;
        int getCount() const;
        const char* getRecord(int index) const;

        void addRecord(const char* record);
        
        void print() const;
    
    private:
        void resize(); // ? to allow rellocation?
        void clear(); //?

};

#endif