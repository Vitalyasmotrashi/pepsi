#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

// ПРОДУКТ 
class Transport {
public:
    string type;
    int maxCapacity;
    int currentPassengers = 0;
    
    bool hasDriver = false;
    string driverCategory;
    
    // Специфично такси
    int childSeats = 0;
    
    // Специфично автобус
    double totalTicketPrice = 0.0;

    void info() {
        cout << "--- " << type << " ---" << endl;
        cout << "Водитель: " << (hasDriver ? "Есть (Кат. " + driverCategory + ")" : "Нет") << endl;
        cout << "Пассажиров: " << currentPassengers << " / " << maxCapacity << endl;
        
        if (type == "Такси") {
            cout << "Детских кресел установлено: " << childSeats << endl;
        } else if (type == "Автобус") {
            cout << "Выручка за билеты: " << totalTicketPrice << " руб." << endl;
        }
    }

    void depart() {
        cout << "[Проверка готовности " << type << " к отправлению...]" << endl;
        if (!hasDriver) {
            cout << " -> ОШИБКА: Без водителя машина не поедет!" << endl;
            return;
        }
        if (currentPassengers == 0) {
            cout << " -> ОШИБКА: Без пассажиров машины не поедут!" << endl;
            return;
        }
        cout << " -> УСПЕХ: " << type << " отправляется маршрутом!" << endl;
    }
};

// АБСТРАКТНЫЙ СТРОИТЕЛЬ

class TransportBuilder {
protected:
    Transport* p;
public:
    TransportBuilder() : p(nullptr) {}
    virtual ~TransportBuilder() {}
    
    virtual void createTransport() = 0;
    virtual void buildDriver() = 0;
    virtual void buildAdult(int count) = 0;
    virtual void buildChild(int count) = 0;
    
    // метод с реализацией по умолчанию 
    virtual void buildBenefit(int count) {} 
    
    virtual Transport* getResult() { return p; }
};


// КОНКРЕТНЫЙ СТРОИТЕЛЬ (Такси)

class TaxiBuilder : public TransportBuilder {
public:
    void createTransport() override {
        p = new Transport();
        p->type = "Такси";
        p->maxCapacity = 4;
    }
    
    void buildDriver() override {
        if (p->hasDriver) {
            cout << "[!] В такси уже есть водитель. Два водителя сесть не могут." << endl;
        } else {
            p->hasDriver = true;
            p->driverCategory = "B";
        }
    }
    
    void buildAdult(int count) override {
        int toBoard = min(count, p->maxCapacity - p->currentPassengers);
        p->currentPassengers += toBoard;
    }
    
    void buildChild(int count) override {
        int toBoard = min(count, p->maxCapacity - p->currentPassengers);
        p->currentPassengers += toBoard;
        p->childSeats += toBoard; // для каждого ребенка - кресло
    }
};


// КОНКРЕТНЫЙ СТРОИТЕЛЬ (Автобус)

class BusBuilder : public TransportBuilder {
public:
    void createTransport() override {
        p = new Transport();
        p->type = "Автобус";
        p->maxCapacity = 30;
    }
    
    void buildDriver() override {
        if (p->hasDriver) {
            cout << "[!] В автобусе уже есть водитель. Два водителя сесть не могут." << endl;
        } else {
            p->hasDriver = true;
            p->driverCategory = "D";
        }
    }
    
    void buildAdult(int count) override {
        int toBoard = min(count, p->maxCapacity - p->currentPassengers);
        p->currentPassengers += toBoard;
        p->totalTicketPrice += toBoard * 100.0; 
    }
    
    void buildChild(int count) override {
        int toBoard = min(count, p->maxCapacity - p->currentPassengers);
        p->currentPassengers += toBoard;
        p->totalTicketPrice += toBoard * 50.0; 
    }
    
    void buildBenefit(int count) override {
        int toBoard = min(count, p->maxCapacity - p->currentPassengers);
        p->currentPassengers += toBoard;
        p->totalTicketPrice += toBoard * 70.0; 
    }
};


// РАСПОРЯДИТЕЛЬ (Director)

class TransportDirector {
public:
    // семейное такси: водитель, 2 взрослых, 2 ребенка
    Transport* createFamilyTaxi(TransportBuilder& builder) {
        builder.createTransport();
        builder.buildDriver();
        builder.buildAdult(2);
        builder.buildChild(2);
        return builder.getResult();
    }

    // "собрать" утренний городской автобус
    Transport* createCityBus(TransportBuilder& builder) {
        builder.createTransport();
        builder.buildDriver();
        builder.buildAdult(15);
        builder.buildBenefit(10); // льготники
        builder.buildChild(5);
        return builder.getResult();
    }
    
    // машина без водителя (тест ошибки отправления)
    Transport* createDriverlessTransport(TransportBuilder& builder) {
        builder.createTransport();
        builder.buildAdult(3);
        // buildDriver() НЕ ВЫЗЫВАЕТСЯ
        return builder.getResult();
    }
    
    // пустая машина (тест ошибки отправления)
    Transport* createEmptyTransport(TransportBuilder& builder) {
        builder.createTransport();
        builder.buildDriver();
        // пассажиров нет
        return builder.getResult();
    }
};

// ==========================================
// ГЛАВНАЯ ФУНКЦИЯ
// ==========================================
int main() {
    TransportDirector director;
    TaxiBuilder taxiBuilder;
    BusBuilder busBuilder;

    cout << "===== ТЕСТ 1: Успешное Такси =====" << endl;
    Transport* myTaxi = director.createFamilyTaxi(taxiBuilder);
    myTaxi->info();
    myTaxi->depart();
    cout << endl;
    delete myTaxi;

    cout << "===== ТЕСТ 2: Успешный Автобус =====" << endl;
    Transport* myBus = director.createCityBus(busBuilder);
    myBus->info();
    myBus->depart();
    cout << endl;
    delete myBus;

    cout << "===== ТЕСТ 3: Такси без водителя =====" << endl;
    Transport* errorTaxi = director.createDriverlessTransport(taxiBuilder);
    errorTaxi->info();
    errorTaxi->depart();
    cout << endl;
    delete errorTaxi;

    cout << "===== ТЕСТ 4: Автобус без пассажиров =====" << endl;
    Transport* emptyBus = director.createEmptyTransport(busBuilder);
    emptyBus->info();
    emptyBus->depart();
    cout << endl;
    delete emptyBus;

    return 0;
}
