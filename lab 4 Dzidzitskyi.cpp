#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>

using namespace std;

class SportsGame {
protected:
    string name;
    int players;
    int duration;

public:
    SportsGame(string n, int p, int d) : name(n), players(p), duration(d) {
        cout << "[+] Конструктор (Спортивна гра): " << name << "\n";
    }

    virtual ~SportsGame() {
        cout << "[-] Деструктор (Спортивна гра): " << name << "\n";
    }

    void addExtraTime(int minutes) {
        if (minutes > 0) duration += minutes;
    }

    virtual void print(ostream& os) const {
        os << "Гра: " << name
            << " | Гравців: " << players
            << " | Тривалість: " << duration << " хв";
    }
};

class Football : public SportsGame {
    string tournament;
    string score;

public:
    Football(string n, int p, int d, string t, string s)
        : SportsGame(n, p, d), tournament(t), score(s) {
        cout << "[+] Конструктор (Футбол): " << tournament << "\n";
    }

    ~Football() override {
        cout << "[-] Деструктор (Футбол): " << tournament << "\n";
    }

    void print(ostream& os) const override {
        SportsGame::print(os);
        os << " | Турнір: " << tournament << " | Рахунок: " << score << "\n";
    }
};

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    Football match1("Футбол", 22, 90, "Ліга Чемпіонів", "2:1");
    Football match2("Міні-футбол", 10, 40, "Кубок України", "4:3");

    match1.addExtraTime(5);
    match2.addExtraTime(3);

    ofstream outFile("football_info.txt");
    if (!outFile.is_open()) {
        cerr << "Помилка відкриття файлу!\n";
        return 1;
    }

    match1.print(outFile);
    match2.print(outFile);
    outFile.close();

    cout << "\nДані записано у файл football_info.txt:\n";
    match1.print(cout);
    match2.print(cout);
    cout << "\n";

    return 0;
}
