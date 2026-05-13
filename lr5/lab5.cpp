#include <iostream>
#include <string>
#include <vector>
#include <regex>

using namespace std;

// ==========================================
// 1. CONTEXT (Контекст)
// Хранит глобальную информацию (наш текст), 
// которая изменяется в процессе интерпретации.
// ==========================================
class Context {
public:
    string text;
    Context(const string& t) : text(t) {}
};

// ==========================================
// 2. ABSTRACT EXPRESSION (Абстрактное выражение)
// Базовый класс для всех правил грамматики.
// ==========================================
class AbstractExpression {
public:
    virtual void interpret(Context& context) = 0;
    virtual ~AbstractExpression() {}
};

// ==========================================
// 3. TERMINAL EXPRESSIONS (Терминальные выражения)
// Конкретные правила исправления структурных ошибок
// ==========================================

// Правило 4: Неправильное использование табуляторов
class TabInterpreter : public AbstractExpression {
public:
    void interpret(Context& context) override {
        // Заменяем все символы табуляции на обычный пробел
        context.text = regex_replace(context.text, regex("\\t+"), " ");
    }
};

// Правило 1: Множественные пробелы
class MultipleSpaceInterpreter : public AbstractExpression {
public:
    void interpret(Context& context) override {
        // Заменяем 2 и более пробела на один
        context.text = regex_replace(context.text, regex(" {2,}"), " ");
    }
};

// Правило 2: Использование дефиса вместо тире
class DashInterpreter : public AbstractExpression {
public:
    void interpret(Context& context) override {
        // Окруженный пробелами дефис меняем на длинное тире
        context.text = regex_replace(context.text, regex(" - "), " — ");
    }
};

// Правило 3: Использование "" вместо «»
class QuoteInterpreter : public AbstractExpression {
public:
    void interpret(Context& context) override {
        // Ищем текст между "", захватываем его в группу $1 и оборачиваем в «»
        context.text = regex_replace(context.text, regex("\"([^\"]*)\""), "«$1»");
    }
};

// Правило 5: Лишние пробелы у скобок и знаков препинания
class PunctuationInterpreter : public AbstractExpression {
public:
    void interpret(Context& context) override {
        // Пробелы после открывающей скобки
        context.text = regex_replace(context.text, regex("\\(\\s+"), "(");
        // Пробелы перед закрывающей скобкой
        context.text = regex_replace(context.text, regex("\\s+\\)"), ")");
        // Пробелы перед запятой
        context.text = regex_replace(context.text, regex("\\s+,"), ",");
        // Пробелы перед точкой
        context.text = regex_replace(context.text, regex("\\s+\\."), ".");
    }
};

// Правило 6: Множественные переводы строки
class NewlineInterpreter : public AbstractExpression {
public:
    void interpret(Context& context) override {
        // Заменяем 2 и более \n на один \n
        context.text = regex_replace(context.text, regex("\\n{2,}"), "\n");
    }
};

// ==========================================
// 4. CLIENT (Клиент / Текстовый редактор)
// Собирает правила в абстрактное синтаксическое дерево 
// (в нашем случае - цепочку) и запускает интерпретацию
// ==========================================
class TextEditor {
private:
    vector<AbstractExpression*> syntaxTree;
public:
    TextEditor() {
        // Порядок важен! Сначала убираем табы, потом лишние пробелы, потом правим пунктуацию.
        syntaxTree.push_back(new TabInterpreter());
        syntaxTree.push_back(new MultipleSpaceInterpreter());
        syntaxTree.push_back(new DashInterpreter());
        syntaxTree.push_back(new QuoteInterpreter());
        syntaxTree.push_back(new PunctuationInterpreter());
        syntaxTree.push_back(new NewlineInterpreter());
    }

    string formatText(string inputText) {
        Context context(inputText);
        
        // Проходим по всем правилам грамматики
        for (auto expr : syntaxTree) {
            expr->interpret(context);
        }
        
        return context.text;
    }

    ~TextEditor() {
        for (auto expr : syntaxTree) {
            delete expr;
        }
    }
};

// ==========================================
// ТОЧКА ВХОДА
// ==========================================
int main() {
    setlocale(LC_ALL, "Russian");

    // Исходный текст со всеми возможными ошибками из задания
    string rawText = 
        "Это текст   с    множественными пробелами.\n\n\n"
        "Здесь есть \t\t табуляторы.\n"
        "Слово - это серебро , а молчание - золото .\n"
        "Он сказал: \" Привет , мир ! \"\n"
        "Функция (  аргумент  ) .";

    cout << "========== ИСХОДНЫЙ ТЕКСТ ==========\n";
    cout << rawText << "\n\n";

    TextEditor editor;
    string cleanText = editor.formatText(rawText);

    cout << "========== ОТФОРМАТИРОВАННЫЙ ТЕКСТ ==========\n";
    cout << cleanText << "\n";

    return 0;
}