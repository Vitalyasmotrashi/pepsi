#include <iostream>
#include <string>


// базовый 
class Driver {
public:
    virtual std::string getCategory() const = 0;
    virtual ~Driver() {}
};

// Singleton Мэйерса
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

// Abstract Factory

// абстрактный продукт 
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

// конкретный 
class Taxi : public Vehicle {
public:
    Taxi() : Vehicle(4) {}
};

// конкретный 
class Bus : public Vehicle {
public:
    Bus() : Vehicle(30) {}
};

// абстрактная фабрика
class TransportFactory {
public:
    virtual Vehicle* createVehicle() = 0;
    virtual Driver* getDriver() = 0;
    virtual ~TransportFactory() {}
};

// конкретная фабрика
class TaxiFactory : public TransportFactory {
public:
    Vehicle* createVehicle() override {
        return new Taxi();
    }
    Driver* getDriver() override {
        return &TaxiDriver::getInstance(); // водитель из singleton
    }
};

// конкретная фабрика
class BusFactory : public TransportFactory {
public:
    Vehicle* createVehicle() override {
        return new Bus();
    }
    Driver* getDriver() override {
        return &BusDriver::getInstance(); // водитель из singleton
    }
};


void simulate(TransportFactory& factory) {
    Vehicle* vehicle = factory.createVehicle();
    Driver* driver = factory.getDriver();
    
    // ехать пустой машиной без водителя
    vehicle->depart();

    // с водителя
    vehicle->assignDriver(driver);
    
    // посадка 2го
    vehicle->assignDriver(driver);

    // ехать без пассажиров
    vehicle->depart();

    // с пассажирами
    vehicle->addPassengers(2);
    
    // 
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
    
    // толпа в абобусе
    bus->assignDriver(busDriver);
    bus->addPassengers(15);
    bus->addPassengers(20); // 15+20 > 30
    bus->depart();
    
    delete bus;

    return 0;
}
