#include <iostream>
#include <fstream>
#include <string>

using namespace std;

template <typename T>
bool replaceElement(T arr[], int n, T oldValue, T newValue) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == oldValue) {
            arr[i] = newValue;
            return true;
        }
    }
    return false;
}

template <typename T>
class File {
private:
    fstream file;

public:
    bool open(const string& filename, ios::openmode mode) {
        file.clear();
        file.open(filename, mode);
        return file.is_open();
    }

    bool write(const T& value) {
        return bool(file << value << '\n');
    }

    bool read(T& value) {
        return bool(file >> value);
    }

    void close() {
        file.close();
    }
};

template <typename T>
void printArray(const T arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

template <typename T>
void test(T arr[], int n, T oldValue, T newValue,
    const string& filename) {
    cout << "Before: ";
    printArray(arr, n);

    if (!replaceElement(arr, n, oldValue, newValue)) {
        cout << "Element not found!" << endl;
    }

    cout << "After:  ";
    printArray(arr, n);

    File<T> dataFile;

    if (!dataFile.open(filename, ios::out | ios::trunc)) {
        cout << "Error opening file for writing!" << endl;
        return;
    }

    for (int i = 0; i < n; i++) {
        if (!dataFile.write(arr[i])) {
            cout << "Writing error!" << endl;
            dataFile.close();
            return;
        }
    }

    dataFile.close();

    if (!dataFile.open(filename, ios::in)) {
        cout << "Error opening file for reading!" << endl;
        return;
    }

    cout << "From file: ";

    T value;
    while (dataFile.read(value)) {
        cout << value << " ";
    }

    dataFile.close();
    cout << endl;
}

int main() {
    int a[] = { 1, 2, 3, 4, 5 };
    double b[] = { 1.5, 2.5, 3.5, 4.5, 5.5 };

    cout << "=== INT ===" << endl;
    test(a, 5, 3, 10, "int_data.txt");

    cout << "\n=== DOUBLE ===" << endl;
    test(b, 5, 3.5, 9.5, "double_data.txt");

    return 0;
}
