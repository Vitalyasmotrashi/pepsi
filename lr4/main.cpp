#include <iostream>
#include <string>

using namespace std;

class IGraphic {
public:
    virtual void draw(int x, int y) = 0;
    virtual ~IGraphic() {}
};

// РЕАЛЬНЫЙ 
class RealImage : public IGraphic {
private:
    string filename;
    int width;
    int height;
public:
    RealImage(string name, int w, int h) : filename(name), width(w), height(h) {
        cout << "  [Диск] Чтение файла '" << filename << "'... (Это может занять много времени)" << endl;
    }

    void draw(int x, int y) override {
        cout << "  [Экран] РЕАЛЬНОЕ ИЗОБРАЖЕНИЕ '" << filename 
             << "' (" << width << "x" << height << ") отрисовано на X=" << x << ", Y=" << y << endl;
    }
};

// Proxy
class ImageProxy : public IGraphic {
private:
    string filename;
    int width;
    int height;
    int x;
    int y;
    RealImage* realImage; 
public:
    ImageProxy(string name, int w, int h, int startX, int startY) 
        : filename(name), width(w), height(h), x(startX), y(startY), realImage(nullptr) {
        cout << "  [Proxy] Создан виртуальный заместитель (бокс) для '" << filename << "'.\n";
    }

    ~ImageProxy() {
        delete realImage;
    }

    void move(int dx, int dy) {
        x += dx;
        y += dy;
        cout << "  [Мышь] Бокс перемещен на (dx=" << dx << ", dy=" << dy 
             << "). Текущие координаты: X=" << x << ", Y=" << y << endl;
    }

    void doubleRightClick() {
        cout << "  [Мышь] Двойной клик ПКМ по боксу!\n";
        if (realImage == nullptr) {
            realImage = new RealImage(filename, width, height);
        } else {
            cout << "  [Proxy] Изображение уже было загружено ранее.\n";
        }
    }

    void draw(int drawX, int drawY) override {
        // если реальное загружено
        if (realImage != nullptr) {
            realImage->draw(drawX, drawY);
        } else {
            cout << "  [Экран] ПУСТОЙ БОКС (рамка) для '" << filename 
                 << "' (" << width << "x" << height << ") отрисован на X=" << drawX << ", Y=" << drawY << endl;
        }
    }

    void draw() {
        draw(x, y);
    }
};

int main() {
    cout << "=== СТАРТ ГРАФИЧЕСКОГО РЕДАКТОРА ===\n\n";

    // 1. прокси-объект 
    ImageProxy* proxy = new ImageProxy("TestImage.png", 1920, 1080, 0, 0);

    // 2. рисуется бокс.
    cout << "\n--- Вызов отрисовки холста ---\n";
    proxy->draw();

    // 3. пользователь "перетаскивает" 
    cout << "\n--- Пользователь перетаскивает бокс мышью ---\n";
    proxy->move(150, 200); 
    proxy->draw();         
    
    proxy->move(50, -50);  
    proxy->draw();         

    // 4. двойной клик 
    cout << "\n--- Пользователь кликает дважды ПКМ ---\n";
    proxy->doubleRightClick();

    // 5. рисуется РЕАЛЬНОЕ 
    cout << "\n--- Вызов отрисовки холста после загрузки ---\n";
    proxy->draw();

    // 6. передвинуть с загруженным 
    cout << "\n--- Пользователь перемещает загруженное изображение ---\n";
    proxy->move(-100, 0);
    proxy->draw();

    cout << "\n=== ЗАВЕРШЕНИЕ РАБОТЫ ===\n";
    delete proxy;
    
    return 0;
}
