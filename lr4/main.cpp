#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <cmath>

using namespace std;

class IGraphic {
public:
    virtual void draw(sf::RenderWindow& window, float x, float y) = 0;
    virtual ~IGraphic() {}
};

class RealImage : public IGraphic {
private:
    sf::Texture texture;
    sf::Sprite sprite;
    string filename;
    float width, height;
public:
    RealImage(string name, float w, float h) : filename(name), width(w), height(h) {
        cout << "  [Диск] Чтение файла '" << filename << "'... (Загрузка ресурса)" << endl;
        
        if (!texture.loadFromFile(filename)) {
            sf::Image img;
            img.create((unsigned int)width, (unsigned int)height);
            for (unsigned int i = 0; i < (unsigned int)width; ++i) {
                for (unsigned int j = 0; j < (unsigned int)height; ++j) {
                    img.setPixel(i, j, sf::Color(i % 255, 100, j % 255, 200));
                }
            }
            texture.loadFromImage(img);
        }
        sprite.setTexture(texture);
        
        sf::FloatRect bounds = sprite.getLocalBounds();
        if (bounds.width > 0 && bounds.height > 0) {
            sprite.setScale(width / bounds.width, height / bounds.height);
        }
    }

    void draw(sf::RenderWindow& window, float x, float y) override {
        sprite.setPosition(x, y);
        window.draw(sprite);
    }
    
    void printDrawLog(float x, float y) {
        cout << "  [Экран] РЕАЛЬНОЕ ИЗОБРАЖЕНИЕ '" << filename 
             << "' (" << width << "x" << height << ") отрисовано. Координаты: X=" << x << ", Y=" << y << endl;
    }
};

class ImageProxy : public IGraphic {
private:
    string filename;
    float width, height;
    RealImage* realImage; 
    sf::RectangleShape box;
    float lastLogX, lastLogY;
public:
    float x, y;

    ImageProxy(string name, float w, float h, float startX, float startY) 
        : filename(name), width(w), height(h), x(startX), y(startY), realImage(nullptr),
          lastLogX(-1000), lastLogY(-1000) {
        cout << "  [Proxy] Создан виртуальный заместитель (бокс) для '" << filename << "'.\n";
        box.setSize(sf::Vector2f(width, height));
        box.setFillColor(sf::Color(100, 100, 100, 150)); 
        box.setOutlineColor(sf::Color::Yellow);
        box.setOutlineThickness(3.f);
    }

    ~ImageProxy() {
        if (realImage) delete realImage;
    }

    bool containsPoint(float px, float py) const {
        return px >= x && px <= x + width && py >= y && py <= y + height;
    }

    void triggerLoad() {
        cout << "  [Мышь] Двойной клик по объекту! Инициирую загрузку..." << endl;
        if (realImage == nullptr) {
            realImage = new RealImage(filename, width, height);
            lastLogX = -1000; 
        } else {
            cout << "  [Proxy] Изображение уже было загружено ранее.\n";
        }
    }

    void logMove() {
        cout << "  [Мышь] Объект перемещен. Новые координаты: X=" << x << ", Y=" << y << endl;
    }

    void draw(sf::RenderWindow& window, float drawX, float drawY) override {
        if (realImage != nullptr) {
            realImage->draw(window, drawX, drawY);
            if (lastLogX != drawX || lastLogY != drawY) {
                realImage->printDrawLog(drawX, drawY);
                lastLogX = drawX; lastLogY = drawY;
            }
        } else {
            box.setPosition(drawX, drawY);
            window.draw(box);
            if (lastLogX != drawX || lastLogY != drawY) {
                cout << "  [Экран] ПУСТОЙ БОКС (рамка) для '" << filename 
                     << "' отрисован. Координаты: X=" << drawX << ", Y=" << drawY << endl;
                lastLogX = drawX; lastLogY = drawY;
            }
        }
    }
};

int main() {
    cout << "=== СТАРТ ГРАФИЧЕСКОГО РЕДАКТОРА (SFML) ===\n\n";

    sf::RenderWindow window(sf::VideoMode(800, 600), "Proxy Pattern");
    window.setFramerateLimit(60);

    ImageProxy proxy("TestImage.png", 300, 200, 250, 200);

    bool isDragging = false;
    sf::Vector2f dragOffset;
    sf::Vector2f startDragPos;
    
    sf::Clock clickClock;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            
            if (event.type == sf::Event::MouseButtonPressed) {
                float mouseX = (float)event.mouseButton.x;
                float mouseY = (float)event.mouseButton.y;
                
                if (proxy.containsPoint(mouseX, mouseY)) {
                    // Отработка двойного клика (ТЕПЕРЬ ДЛЯ ЛЮБОЙ КНОПКИ)
                    float timeSinceLastClick = clickClock.getElapsedTime().asSeconds();
                    clickClock.restart();
                    
                    if (timeSinceLastClick > 0.01f && timeSinceLastClick < 0.45f) {
                        proxy.triggerLoad();
                    }

                    if (event.mouseButton.button == sf::Mouse::Left) {
                        isDragging = true;
                        dragOffset.x = mouseX - proxy.x;
                        dragOffset.y = mouseY - proxy.y;
                        startDragPos.x = proxy.x;
                        startDragPos.y = proxy.y;
                    }
                }
            }

            if (event.type == sf::Event::MouseButtonReleased) {
                if (event.mouseButton.button == sf::Mouse::Left && isDragging) {
                    isDragging = false;
                    // Исправлена проблема ложных логов: пишем только если реально сдвинули рамку
                    if (std::abs(startDragPos.x - proxy.x) > 1.f || std::abs(startDragPos.y - proxy.y) > 1.f) {
                        proxy.logMove(); 
                    }
                }
            }
        }

        if (isDragging) {
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            proxy.x = mousePos.x - dragOffset.x;
            proxy.y = mousePos.y - dragOffset.y;
        }

        window.clear(sf::Color(50, 50, 50));
        proxy.draw(window, proxy.x, proxy.y);
        window.display();
    }

    cout << "\n=== ЗАВЕРШЕНИЕ РАБОТЫ ===\n";
    return 0;
}
