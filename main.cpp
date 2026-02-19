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
// Инициализация
template<typename T>
int MeasurementLog<T>::totalLogs = 0;

//Оператора вывода
template<typename T>
ostream& operator<<(ostream& os, const MeasurementLog<T>& log) {
    os << "[" << log.deviceId << "] Log (" << log.count << "/" << log.capacity << "):\n";
    for (int i = 0; i < log.count; i++) {
        os << "  #" << (i + 1) << ": " << log.data[i] << "\n";
    }
    return os;
}

// Оператор сравнения
template<typename T>
bool operator==(const MeasurementLog<T>& lhs, const MeasurementLog<T>& rhs) {
    if (lhs.count != rhs.count) return false;
    for (int i = 0; i < lhs.count; i++) {
        if (lhs.data[i] != rhs.data[i]) return false;
    }
    return true;
}

// Оператор объединения
template<typename T>
MeasurementLog<T> operator+(const MeasurementLog<T>& lhs, const MeasurementLog<T>& rhs) {
    MeasurementLog<T> result(lhs.deviceId, lhs.capacity + rhs.capacity);

    // Копирование данных из первого журнала
    for (int i = 0; i < lhs.count; i++) {
        result.add(lhs.data[i]);
    }

    // Копирование данных из второго журнала
    for (int i = 0; i < rhs.count && result.count < result.capacity; i++) {
        result.add(rhs.data[i]);
    }

    return result;
}

int main() {
    setlocale(LC_ALL, "RUS");
    cout << " Тест 1:\n";
    MeasurementLog<double> log1("TEMP-01", 3);
    log1.add(22.1);
    log1.add(22.5);
    cout << log1 << endl;

    cout << "Тест 2:\n";
    MeasurementLog<double> log2 = log1;
    log2.add(23.0);
    cout << "log2:\n" << log2 << endl;

    cout << "Тест 3:\n";
    MeasurementLog<double> log3("FAKE", 2);
    log3.add(22.1);
    log3.add(22.5);

    if (log1 == log3) {
        cout << "log1 и log3 равны по значениям\n";
    }
    else {
        cout << "log1 и log3 не равны\n";
    }

    if (log1 == log2) {
        cout << "log1 и log2 равны\n";
    }
    else {
        cout << "log1 и log2 не равны\n";
    }

    cout << "Тест 4:\n";
    auto combined = log1 + log2;
    cout << "Combined:\n" << combined << endl;

    cout << "Тест 5:\n";
    cout << "Total logs created: " << MeasurementLog<double>::getTotalLogs() << endl;

    cout << "Тест 6:\n";
    MeasurementLog<int> intLog("COUNTER", 3);
    intLog.add(10);
    intLog.add(20);
    intLog.add(30);
    cout << intLog << endl;

    MeasurementLog<string> strLog("TEXT", 2);
    strLog.add("Hello");
    strLog.add("World");
    cout << strLog << endl;

    return 0;
}
