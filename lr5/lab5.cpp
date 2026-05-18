#include <iostream>
#include <string>
#include <vector>
#include <regex>

using namespace std;

class Context {
public:
    string text;
    Context(const string& t) : text(t) {}
};

// ABSTRACT EXPRESSION 
class AbstractExpression {
public:
    virtual void interpret(Context& context) = 0;
    virtual ~AbstractExpression() {}
};

// TERMINAL EXPRESSIONS 

// правило 4: про табуляторы
class TabInterpreter : public AbstractExpression {
public:
    void interpret(Context& context) override {
        context.text = regex_replace(context.text, regex("\\t+"), " ");
    }
};

// Правило 1: пробелы
class MultipleSpaceInterpreter : public AbstractExpression {
public:
    void interpret(Context& context) override {
        context.text = regex_replace(context.text, regex(" {2,}"), " ");
    }
};

// Правило 2: дефис вместо тире
class DashInterpreter : public AbstractExpression {
public:
    void interpret(Context& context) override {
        context.text = regex_replace(context.text, regex(" - "), " — ");
    }
};

// Правило 3: "" вместо «»
class QuoteInterpreter : public AbstractExpression {
public:
    void interpret(Context& context) override {
        context.text = regex_replace(context.text, regex("\"([^\"]*)\""), "«$1»");
    }
};

// Правило 5: пробелы у скобок и знаков препинания
class PunctuationInterpreter : public AbstractExpression {
public:
    void interpret(Context& context) override {
        context.text = regex_replace(context.text, regex("\\(\\s+"), "(");
        context.text = regex_replace(context.text, regex("\\s+\\)"), ")");
        context.text = regex_replace(context.text, regex("\\s+,"), ",");
        context.text = regex_replace(context.text, regex("\\s+\\."), ".");
    }
};

// Правило 6: переводы строки
class NewlineInterpreter : public AbstractExpression {
public:
    void interpret(Context& context) override {
        context.text = regex_replace(context.text, regex("\\n{2,}"), "\n");
    }
};


class TextEditor {
private:
    vector<AbstractExpression*> syntaxTree;
public:
    TextEditor() {
        syntaxTree.push_back(new TabInterpreter());
        syntaxTree.push_back(new MultipleSpaceInterpreter());
        syntaxTree.push_back(new DashInterpreter());
        syntaxTree.push_back(new QuoteInterpreter());
        syntaxTree.push_back(new PunctuationInterpreter());
        syntaxTree.push_back(new NewlineInterpreter());
    }

    string formatText(string inputText) {
        Context context(inputText);
        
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


int main() {
    setlocale(LC_ALL, "Russian");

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