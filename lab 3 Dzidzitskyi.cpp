#include <iostream>
#include <string>
#include <stdexcept>
#include <initializer_list>
#include <algorithm>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

using namespace std;

class Word {
public:
    string ua, en;
    Word(string u = "", string e = "") : ua(u), en(e) {}

    bool operator<(const Word& o) const { return ua < o.ua; }
    bool operator>=(const Word& o) const { return ua >= o.ua; }
    bool operator==(const Word& o) const { return ua == o.ua && en == o.en; }
};

class Dictionary {
    Word* words = nullptr;
    int size = 0;

    void checkPtr() const {
        if (!words) throw runtime_error("Помилка: звернення до неініціалізованого вказівника!");
    }

public:
    Dictionary() = default;

    Dictionary(initializer_list<Word> list) : size(static_cast<int>(list.size())) {
        if (size > 0) {
            words = new Word[size];
            copy(list.begin(), list.end(), words);
        }
    }

    Dictionary(const Dictionary& o) : size(o.size) {
        if (o.words && size > 0) {
            words = new Word[size];
            copy(o.words, o.words + size, words);
        }
    }

    Dictionary& operator=(const Dictionary& o) {
        if (this != &o) {
            delete[] words;
            size = o.size;
            words = (o.words && size > 0) ? new Word[size] : nullptr;
            if (words) copy(o.words, o.words + size, words);
        }
        return *this;
    }

    ~Dictionary() { delete[] words; }

    Dictionary operator+(const Word& w) const {
        Dictionary res;
        res.size = size + 1;
        res.words = new Word[res.size];
        if (words) copy(words, words + size, res.words);
        res.words[size] = w;
        return res;
    }

    Dictionary operator-(const Word& w) const {
        checkPtr();
        int idx = -1;
        for (int i = 0; i < size; ++i)
            if (words[i] == w) { idx = i; break; }
        if (idx == -1) return *this;

        Dictionary res;
        res.size = size - 1;
        if (res.size > 0) {
            res.words = new Word[res.size];
            for (int i = 0, j = 0; i < size; ++i)
                if (i != idx) res.words[j++] = words[i];
        }
        return res;
    }

    void sort() {
        checkPtr();
        for (int i = 0; i < size - 1; ++i)
            for (int j = 0; j < size - i - 1; ++j)
                if (words[j + 1] < words[j]) swap(words[j], words[j + 1]);
    }

    void sort(bool byEnglish) {
        checkPtr();
        if (!byEnglish) { sort(); return; }
        for (int i = 0; i < size - 1; ++i)
            for (int j = 0; j < size - i - 1; ++j)
                if (words[j].en > words[j + 1].en) swap(words[j], words[j + 1]);
    }

    void find(const string& key) const {
        checkPtr();
        for (int i = 0; i < size; ++i)
            if (words[i].ua == key || words[i].en == key) {
                cout << "Знайдено: " << words[i].ua << " - " << words[i].en << '\n';
                return;
            }
        cout << "Слово \"" << key << "\" не знайдено.\n";
    }

    void print() const {
        checkPtr();
        for (int i = 0; i < size; ++i)
            cout << "  " << words[i].ua << " - " << words[i].en << '\n';
    }
};

int main() {
#ifdef _WIN32
    
    UINT cp = (sizeof("а") == 3) ? CP_UTF8 : 1251;
    SetConsoleOutputCP(cp);
    SetConsoleCP(cp);
#endif

    Dictionary emptyDict;
    try {
        emptyDict.print();
    }
    catch (const exception& e) {
        cout << e.what() << "\n\n";
    }

    Dictionary d1 = { {"сонце", "sun"}, {"авто", "car"}, {"книга", "book"} };
    d1 = d1 + Word("вода", "water");
    d1 = d1 - Word("авто", "car");

    cout << "Словник 1 (за українським алфавітом):\n";
    d1.sort();
    d1.print();

    cout << "Словник 1 (за англійським алфавітом):\n";
    d1.sort(true);
    d1.print();

    d1.find("sun");

    Word a("вода", "water"), b("книга", "book");
    cout << "вода < книга: " << (a < b ? "так" : "ні")
        << ", вода >= книга: " << (a >= b ? "так" : "ні") << "\n\n";

    Dictionary d2 = { {"школа", "school"}, {"море", "sea"}, {"будинок", "house"} };
    d2 = d2 + Word("дорога", "road");
    cout << "Словник 2 (за англійським алфавітом):\n";
    d2.sort(true);
    d2.print();
    d2.find("море");

    return 0;
}
