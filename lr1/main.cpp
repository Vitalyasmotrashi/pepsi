#include <iostream>
#include <string>

// ==========================================
// ПАТТЕРН "ОДИНОЧКА" (Singleton)
// ==========================================

// Базовый класс водителя
class Driver {
public:
    virtual std::string getCategory() const = 0;
    virtual ~Driver() {}
};

// Водитель такси (Singleton Мэйерса)
class TaxiDriver : public Driver {
private:
    TaxiDriver() {}
    TaxiDriver(const TaxiDriver&) = delete;
    TaxiDriver& operator=(const TaxiDriver&) = delete;
public:
    static TaxiDriver& getInstance() {
        static TaxiDriver instance;
        return instance;
    }
    std::string getCategory() const override { return "B"; }
    std::string getName() const { return "Таксист Джо"; }
};

// Водитель автобуса (Singleton Мэйерса)
class BusDriver : public Driver {
private:
    BusDriver() {}
    BusDriver(const BusDriver&) = delete;
    BusDriver& operator=(const BusDriver&) = delete;
public:
    static BusDriver& getInstance() {
        static BusDriver instance;
        return instance;
    }
    std::string getCategory() const override { return "D"; }
    std::string getName() const { return "Водитель автобуса Боб"; }
};

// ==========================================
// ПАТТЕРН "АБСТРАКТНАЯ ФАБРИКА" (Abstract Factory)
// ==========================================

// Абстрактный продукт A (Транспортное средство)
class Vehicle {
protected:
    int capacity;
    int passengers;
    Driver* driver;
public:
    Vehicle(int cap) : capacity(cap), passengers(0), driver(nullptr) {}
    virtual ~Vehicle() {}

    void addPassengers(int count) {
        if (passengers + count > capacity) {
            std::cout << "[!] Слишком много пассажиров. Лимит: " << capacity << ", садится " << count << ". Берем только до лимита." << std::endl;
            passengers = capacity;
        } else {
            passengers += count;
            std::cout << "[+] Посадка " << count << " пассажиров. Всего в салоне: " << passengers << std::endl;
        }
    }

    void assignDriver(Driver* d) {
        if (driver != nullptr) {
            std::cout << "[!] Ошибка: В машине уже есть водитель! Два водителя в одну машину сесть не могут." << std::endl;
            return;
        }
        driver = d;
        std::cout << "[+] Водитель (Категория " << driver->getCategory() << ") сел в машину." << std::endl;
    }

    virtual void depart() {
        std::cout << "--- Проверка готовности к отправлению ---" << std::endl;
        if (driver == nullptr) {
            std::cout << "[X] Отправление отменено: Без водителя машина не поедет." << std::endl;
            return;
        }
        if (passengers == 0) {
            std::cout << "[X] Отправление отменено: Без пассажиров машины не поедут." << std::endl;
            return;
        }
        std::cout << "[V] Успешное отправление! Транспорт едет с " << passengers << " пассажирами." << std::endl;
    }
};

// Конкретный продукт (Такси)
class Taxi : public Vehicle {
public:
    Taxi() : Vehicle(4) {}
};

// Конкретный продукт (Автобус)
class Bus : public Vehicle {
public:
    Bus() : Vehicle(30) {}
};

// Абстрактная фабрика
class TransportFactory {
public:
    virtual Vehicle* createVehicle() = 0;
    virtual Driver* getDriver() = 0;
    virtual ~TransportFactory() {}
};

// Конкретная фабрика такси
class TaxiFactory : public TransportFactory {
public:
    Vehicle* createVehicle() override {
        return new Taxi();
    }
    Driver* getDriver() override {
        return &TaxiDriver::getInstance(); // Получаем водителя из Singleton
    }
};

// Конкретная фабрика автобусов
class BusFactory : public TransportFactory {
public:
    Vehicle* createVehicle() override {
        return new Bus();
    }
    Driver* getDriver() override {
        return &BusDriver::getInstance(); // Получаем водителя из Singleton
    }
};

// ==========================================
// ОСНОВНАЯ ПРОГРАММА
// ==========================================

void simulate(TransportFactory& factory) {
    Vehicle* vehicle = factory.createVehicle();
    Driver* driver = factory.getDriver();
    
    // Пытаемся поехать пустой машиной без водителя
    vehicle->depart();

    // Садим водителя
    vehicle->assignDriver(driver);
    
    // Пытаемся посадить второго (того же или другого, неважно, главное что место занято)
    vehicle->assignDriver(driver);

    // Пытаемся поехать без пассажиров
    vehicle->depart();

    // Садим пассажиров
    vehicle->addPassengers(2);
    
    // Едем!
    vehicle->depart();

    std::cout << "---------------------------------------" << std::endl;
    delete vehicle;
}

int main() {
    std::cout << "===== ТЕСТИРОВАНИЕ ТАКСИ =====" << std::endl;
    TaxiFactory taxiFactory;
    simulate(taxiFactory);

    std::cout << "===== ТЕСТИРОВАНИЕ АВТОБУСА =====" << std::endl;
    BusFactory busFactory;
    
    Vehicle* bus = busFactory.createVehicle();
    Driver* busDriver = busFactory.getDriver();
    
    // Садим в автобус толпу
    bus->assignDriver(busDriver);
    bus->addPassengers(15);
    bus->addPassengers(20); // Превышение лимита (15+20=35 > 30)
    bus->depart();
    
    delete bus;

    return 0;
}
