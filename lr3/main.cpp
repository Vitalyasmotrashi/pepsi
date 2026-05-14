#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdlib>

using namespace std;


class FlightComponent {
public:
    virtual int getLuggageWeight() = 0;
    virtual int getOverweight() = 0;
    virtual void printInfo() = 0;
    
    // для составных 
    virtual void add(FlightComponent* c) {}
    
    // снятие лишнего багажа. 
    virtual int removeExcessLuggage(int neededToRemove) {
        return 0; 
    }
    
    virtual ~FlightComponent() {}
};


class Pilot : public FlightComponent {
public:
    int getLuggageWeight() override { return 0; }
    int getOverweight() override { return 0; }
    void printInfo() override {
        cout << "  [Пилот] Багажа нет." << endl;
    }
};

class Stewardess : public FlightComponent {
public:
    int getLuggageWeight() override { return 0; }
    int getOverweight() override { return 0; }
    void printInfo() override {
        cout << "  [Стюардесса] Багажа нет." << endl;
    }
};

class FirstClassPassenger : public FlightComponent {
private:
    int luggage;
public:
    FirstClassPassenger(int w) : luggage(w) {}
    int getLuggageWeight() override { return luggage; }
    int getOverweight() override { return 0; } 
    void printInfo() override {
        cout << "  [Пассажир: Первый класс] Багаж: " << luggage << " кг (перевеса нет)" << endl;
    }
};

class BusinessClassPassenger : public FlightComponent {
private:
    int luggage;
public:
    BusinessClassPassenger(int w) : luggage(w) {}
    int getLuggageWeight() override { return luggage; }
    int getOverweight() override { return max(0, luggage - 35); } // бесплатно 35 кг
    void printInfo() override {
        cout << "  [Пассажир: Бизнес класс] Багаж: " << luggage 
             << " кг, Перевес (к оплате): " << getOverweight() << " кг" << endl;
    }
};

class EconomyClassPassenger : public FlightComponent {
private:
    int luggage;
    bool isLuggageRemoved;
public:
    EconomyClassPassenger(int w) : luggage(w), isLuggageRemoved(false) {}
    
    int getLuggageWeight() override { return isLuggageRemoved ? 0 : luggage; }
    int getOverweight() override { return isLuggageRemoved ? 0 : max(0, luggage - 20); } // 20 кг
    
    void printInfo() override {
        if (isLuggageRemoved) {
            cout << "  [Пассажир: Эконом класс] Багаж СНЯТ С РЕЙСА (" << luggage << " кг)" << endl;
        } else {
            cout << "  [Пассажир: Эконом класс] Багаж: " << luggage 
                 << " кг, Перевес (к оплате): " << getOverweight() << " кг" << endl;
        }
    }

    int removeExcessLuggage(int needed) override {
        if (isLuggageRemoved || needed <= 0 || luggage == 0) return 0;
        
        // багаж целиком
        isLuggageRemoved = true;
        return luggage;
    }
};


// Composite
class CompositeSection : public FlightComponent {
private:
    string name;
    vector<FlightComponent*> children;
public:
    CompositeSection(string n) : name(n) {}

    void add(FlightComponent* c) override {
        children.push_back(c);
    }

    int getLuggageWeight() override {
        int total = 0;
        for (auto c : children) {
            total += c->getLuggageWeight();
        }
        return total;
    }

    int getOverweight() override {
        int total = 0;
        for (auto c : children) {
            total += c->getOverweight();
        }
        return total;
    }

    void printInfo() override {
        cout << "\n=== Отсек: " << name << " ===" << endl;
        cout << "Общий вес багажа в отсеке: " << getLuggageWeight() << " кг" << endl;
        for (auto c : children) {
            c->printInfo();
        }
    }

    int removeExcessLuggage(int needed) override {
        int removedTotal = 0;
        for (auto c : children) {
            if (needed <= 0) break;
            
            // кроме эконома - 0
            int removed = c->removeExcessLuggage(needed);
            removedTotal += removed;
            needed -= removed;
        }
        return removedTotal;
    }

    ~CompositeSection() {
        for (auto c : children) {
            delete c;
        }
    }
};

int main() {
    srand(42); 

    CompositeSection* airplane = new CompositeSection("САМОЛЕТ ЦЕЛИКОМ");
    CompositeSection* crewSection = new CompositeSection("Экипаж");
    CompositeSection* firstClass = new CompositeSection("Первый класс (до 10 чел)");
    CompositeSection* businessClass = new CompositeSection("Бизнес класс (до 20 чел)");
    CompositeSection* economyClass = new CompositeSection("Эконом класс (до 150 чел)");

    airplane->add(crewSection);
    airplane->add(firstClass);
    airplane->add(businessClass);
    airplane->add(economyClass);

    // пилотов 2 по заданию
    for (int i = 0; i < 2; i++) crewSection->add(new Pilot());
    // стюардесс 6 по заданию
    for (int i = 0; i < 6; i++) crewSection->add(new Stewardess());

    // от 5 до 60 кг
    for (int i = 0; i < 5; i++)  firstClass->add(new FirstClassPassenger(  5 + rand() % 56 ));
    for (int i = 0; i < 10; i++) businessClass->add(new BusinessClassPassenger( 5 + rand() % 56 ));
    for (int i = 0; i < 30; i++) economyClass->add(new EconomyClassPassenger( 5 + rand() % 56 )); 
    // 30 эконома 

    int maxAllowedLuggage = 600; 

    cout << "\n================ КАРТА ЗАГРУЗКИ (ОЖИДАЕМАЯ) ================\n";
    airplane->printInfo();

    int totalLuggage = airplane->getLuggageWeight();
    int totalOverweightToPay = airplane->getOverweight();

    cout << "\n------------------------------------------------------------\n";
    cout << "Суммарный вес багажа на борту: " << totalLuggage << " кг\n";
    cout << "Суммарный перевес (за который придется доплатить пассажирам): " << totalOverweightToPay << " кг\n";
    cout << "МАКСИМАЛЬНО ДОПУСТИМАЯ ЗАГРУЗКА: " << maxAllowedLuggage << " кг\n";

    if (totalLuggage > maxAllowedLuggage) {
        int excessToDrop = totalLuggage - maxAllowedLuggage;
        cout << "\n[!] ВНИМАНИЕ: Слишком много багажа! Превышение лимита самолета на " << excessToDrop << " кг.\n";
        cout << "[!] Начинаем снимать багаж пассажиров Эконом-класса...\n";

        int removed = airplane->removeExcessLuggage(excessToDrop);
        
        cout << "\n[V] Снято багажа на: " << removed << " кг.\n";
        
        cout << "\n================ КАРТА ЗАГРУЗКИ (ФАКТИЧЕСКАЯ ПОСЛЕ СНЯТИЯ) ================\n";
        airplane->printInfo();
        
        cout << "\n------------------------------------------------------------\n";
        cout << "ИТОГОВЫЙ вес багажа на борту: " << airplane->getLuggageWeight() << " кг\n";
        if (airplane->getLuggageWeight() <= maxAllowedLuggage) {
             cout << "ГОТОВНОСТЬ: Самолет готов к отправлению!\n";
        } else {
             cout << "ГОТОВНОСТЬ: Багажа эконом-класса не хватило, чтобы покрыть перевес!\n";
        }
    } else {
        cout << "\nГОТОВНОСТЬ: Вес в норме. Самолет готов к отправлению!\n";
    }

    delete airplane;
    return 0;
}
