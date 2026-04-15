#include <iostream>
#include <string>

using namespace std;

// ==========================================
// ИНТЕРФЕЙС (Subject)
// Задает общий интерфейс для реального объекта и его заместителя
// ==========================================
class IGraphic {
public:
    virtual void draw(int x, int y) = 0;
    virtual ~IGraphic() {}
};

// ==========================================
// РЕАЛЬНЫЙ СУБЪЕКТ (RealSubject)
// "Тяжелый" объект, создание которого занимает время/ресурсы
// ==========================================
class RealImage : public IGraphic {
private:
    string filename;
    int width;
    int height;
public:
    RealImage(string name, int w, int h) : filename(name), width(w), height(h) {
        // Имитация долгой загрузки с диска
        cout << "  [Диск] Чтение файла '" << filename << "'... (Это может занять много времени)" << endl;
    }

    void draw(int x, int y) override {
        cout << "  [Экран] РЕАЛЬНОЕ ИЗОБРАЖЕНИЕ '" << filename 
             << "' (" << width << "x" << height << ") отрисовано на X=" << x << ", Y=" << y << endl;
    }
};

// ==========================================
// ЗАМЕСТИТЕЛЬ (Proxy)
// "Легкий" суррогат, который перехватывает вызовы
// ==========================================
class ImageProxy : public IGraphic {
private:
    string filename;
    int width;
    int height;
    int x;
    int y;
    RealImage* realImage; // Ссылка на оригинальный объект
public:
    // При создании Proxy мы передаем только размеры и координаты. Сам файл не грузится.
    ImageProxy(string name, int w, int h, int startX, int startY) 
        : filename(name), width(w), height(h), x(startX), y(startY), realImage(nullptr) {
        cout << "  [Proxy] Создан виртуальный заместитель (бокс) для '" << filename << "'.\n";
    }

    ~ImageProxy() {
        delete realImage;
    }

    // Имитация перемещения выделенного бокса с помощью мыши
    void move(int dx, int dy) {
        x += dx;
        y += dy;
        cout << "  [Мышь] Бокс перемещен на (dx=" << dx << ", dy=" << dy 
             << "). Текущие координаты: X=" << x << ", Y=" << y << endl;
    }

    // Событие из задания: двойной клик правой кнопкой мыши (ПКМ)
    void doubleRightClick() {
        cout << "  [Мышь] Двойной клик ПКМ по боксу!\n";
        // Отложенная инициализация (lazy initialization)
        if (realImage == nullptr) {
            realImage = new RealImage(filename, width, height);
        } else {
            cout << "  [Proxy] Изображение уже было загружено ранее.\n";
        }
    }

    // Имплементация отрисовки
    void draw(int drawX, int drawY) override {
        // Если реальное изображение уже загружено, переадресуем запрос ему
        if (realImage != nullptr) {
            realImage->draw(drawX, drawY);
        } else {
            // Если нет, рисуем просто габаритный "бокс"
            cout << "  [Экран] ПУСТОЙ БОКС (рамка) для '" << filename 
                 << "' (" << width << "x" << height << ") отрисован на X=" << drawX << ", Y=" << drawY << endl;
        }
    }

    // Вспомогательный метод для удобного вызова без передачи координат,
    // так как редактор работает с внутренними координатами Proxy
    void draw() {
        draw(x, y);
    }
};

// ==========================================
// ГЛАВНАЯ ФУНКЦИЯ (Клиент)
// ==========================================
int main() {
    cout << "=== СТАРТ ГРАФИЧЕСКОГО РЕДАКТОРА ===\n\n";

    // 1. Создаем прокси-объект (координаты 0:0, размеры бокса 1920x1080)
    ImageProxy* proxy = new ImageProxy("TestImage.png", 1920, 1080, 0, 0);

    // 2. Делаем первую отрисовку. Изображение не загружено, рисуется бокс.
    cout << "\n--- Вызов отрисовки холста ---\n";
    proxy->draw();

    // 3. Пользователь "перетаскивает" мышью бокс
    cout << "\n--- Пользователь перетаскивает бокс мышью ---\n";
    proxy->move(150, 200); // Сместили
    proxy->draw();         // Отрисовали на новом месте (все еще бокс)
    
    proxy->move(50, -50);  // Сместили еще раз
    proxy->draw();         // Отрисовали

    // 4. Двойной клик ПКМ (Событие загрузки)
    cout << "\n--- Пользователь кликает дважды ПКМ ---\n";
    proxy->doubleRightClick();

    // 5. Отрисовка после клика — теперь рисуется РЕАЛЬНОЕ изображение
    cout << "\n--- Вызов отрисовки холста после загрузки ---\n";
    proxy->draw();

    // 6. Попробуем снова передвинуть уже с загруженным изображением
    cout << "\n--- Пользователь перемещает загруженное изображение ---\n";
    proxy->move(-100, 0);
    proxy->draw();

    cout << "\n=== ЗАВЕРШЕНИЕ РАБОТЫ ===\n";
    delete proxy;
    
    return 0;
}
