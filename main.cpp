#include <iostream>
#include <string>
using namespace std;

template<typename T>
class MeasurementLog {
private:
    const string deviceId;
    const int capacity;
    T* data;
    int count;
    static int totalLogs;

public:
    explicit MeasurementLog(const string& id, int cap) : deviceId(id), capacity(cap), count(0) 
    {
        data = new T[capacity];
        totalLogs++;
    }

    MeasurementLog(const MeasurementLog& other) : deviceId(other.deviceId), capacity(other.capacity), count(other.count) 
    {
        data = new T[capacity];
        for (int i = 0; i < count; i++) 
            data[i] = other.data[i];
        totalLogs++;
    }

    ~MeasurementLog() { 
        delete[] data; 
    }

    void add(const T& value) { 
        if (count < capacity) data[count++] = value; 
    }

    const T& get(int index) const { 
        return data[index]; 
    }

    const string& getDeviceId() const { return deviceId; }
    int getCount() const { return count; }
    int getCapacity() const { return capacity; }
    static int getTotalLogs() { return totalLogs; }

    template<typename U>
    friend ostream& operator<<(ostream& os, const MeasurementLog<U>& log);

    template<typename U>
    friend bool operator==(const MeasurementLog<U>& lhs, const MeasurementLog<U>& rhs);

    template<typename U>
    friend MeasurementLog<U> operator+(const MeasurementLog<U>& lhs, const MeasurementLog<U>& rhs);
};
