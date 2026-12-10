#include <iostream>
#include <clocale>

using namespace std;

class List {
private:
    int* data;
    int size;
    int capacity;

    void resize() {
        capacity *= 2;
        int* newData = new int[capacity];
        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
    }

public:
    List(int cap = 10) : size(0), capacity(cap > 0 ? cap : 10) {
        data = new int[capacity];
    }

    ~List() {
        delete[] data;
    }

    void add(int value) {
        if (size == capacity) resize();
        data[size++] = value;
    }

    int removeLast() {
        if (size == 0) {
            cout << "Помилка: список порожній!\n";
            return 0;
        }
        return data[--size];
    }

    void set(int index, int value) {
        if (index >= 0 && index < size) {
            data[index] = value;
        }
    }

    int get(int index) const {
        if (index >= 0 && index < size) {
            return data[index];
        }
        cout << "Помилка: індекс поза межами!\n";
        return 0;
    }

    int getSize() const { return size; }

    void show() const {
        if (size == 0) {
            cout << "[порожній]\n";
            return;
        }
        for (int i = 0; i < size; i++) {
            cout << data[i] << " ";
        }
        cout << "\n";
    }
};


class Stack {
private:
    List list;

public:
    Stack(int cap = 10) : list(cap) {}
    ~Stack() {}
    
    void push(int value) {
        list.add(value);
    }

    int pop() {
        if (list.getSize() == 0) {
            cout << "Помилка: стек порожній!\n";
            return 0;
        }
        return list.removeLast();
    }

    void set(int value) {
        if (list.getSize() > 0) {
            list.set(list.getSize() - 1, value);
        }
        else {
            push(value);
        }
    }

    int get() const {
        if (list.getSize() == 0) {
            cout << "Помилка: стек порожній!\n";
            return 0;
        }
        return list.get(list.getSize() - 1);
    }

    bool isEmpty() const {
        return list.getSize() == 0;
    }

    void show() const {
        if (isEmpty()) {
            cout << "Стек порожній.\n";
            return;
        }
        cout << "Вміст стека (зверху вниз): ";
        for (int i = list.getSize() - 1; i >= 0; i--) {
            cout << list.get(i) << " ";
        }
        cout << "\n";
    }
};

int main() {
    setlocale(LC_ALL, "");

    Stack s1;
    int n, val;
    cout << "Введіть кількість елементів для стека 1: ";
    cin >> n;
    cout << "Введіть " << n << " цілих чисел: ";
    for (int i = 0; i < n; i++) {
        cin >> val;
        s1.push(val);
    }

    s1.show();
    cout << "Верхній елемент (get): " << s1.get() << "\n";
    cout << "Зчитано зі стека (pop): " << s1.pop() << "\n";
    s1.show();

    cout << "\n--- Тест на другому комплекті даних ---\n";
    Stack s2(3);
    s2.push(10);
    s2.push(20);
    s2.push(30);
    s2.push(40); 
    s2.show();

    s2.set(99);
    cout << "Після set(99): ";
    s2.show();

    cout << "Послідовне читання зі стека: ";
    while (!s2.isEmpty()) {
        cout << s2.pop() << " ";
    }
    cout << "\n";
    s2.show();

    return 0;
}
