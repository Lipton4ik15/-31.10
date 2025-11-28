#include <iostream>

int* createArray(int size) {
    if (size <= 0) {
        return nullptr;
    }
    return new int[size];
}

void fillArray(int* arr, int size, int defaultValue) {
    if (!arr) return;
    for (int i = 0; i < size; ++i) {
        arr[i] = defaultValue;
    }
}

void printArray(const int* arr, int size) {
    if (!arr || size <= 0) {
        std::cout << "Массив пуст или не существует\n";
        return;
    }
    std::cout << "Массив: ";
    for (int i = 0; i < size; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << "\n";
}

int insertElement(int*& arr, int currentSize, int index, int value) {
    if (index < 0 || index > currentSize) {
        std::cerr << "Ошибка: индекс вне допустимого диапазона [0, " << currentSize << "]\n";
        return -1;
    }

    int* newArr = new int[currentSize + 1];

    for (int i = 0; i < index; ++i) {
        newArr[i] = arr[i];
    }

    newArr[index] = value;

    for (int i = index; i < currentSize; ++i) {
        newArr[i + 1] = arr[i];
    }

    delete[] arr;
    arr = newArr;
    return currentSize + 1;
}

int removeElement(int*& arr, int currentSize, int index) {
    if (index < 0 || index >= currentSize) {
        std::cerr << "Ошибка: индекс вне допустимого диапазона [0, " << (currentSize - 1) << "]\n";
        return -1;
    }

    if (currentSize == 1) {
        delete[] arr;
        arr = nullptr;
        return 0;
    }

    int* newArr = new int[currentSize - 1];

    for (int i = 0; i < index; ++i) {
        newArr[i] = arr[i];
    }

    for (int i = index + 1; i < currentSize; ++i) {
        newArr[i - 1] = arr[i];
    }

    delete[] arr;
    arr = newArr;
    return currentSize - 1;
}

void destroyArray(int*& arr) {
    delete[] arr;
    arr = nullptr;
}

int main() {
    setlocale(LC_ALL, "Russian");

    int size = 5;
    int* array = createArray(size);

    if (!array) {
        std::cerr << "Не удалось создать массив\n";
        return 1;
    }

    fillArray(array, size, 10);
    printArray(array, size);

    int choice, index, value;

    while (true) {
        std::cout << "\nВыберите действие:\n";
        std::cout << "1. Вставить элемент\n";
        std::cout << "2. Удалить элемент\n";
        std::cout << "3. Вывести массив\n";
        std::cout << "4. Выход\n";
        std::cout << "Ваш выбор: ";
        std::cin >> choice;

        if (choice == 1) {
            std::cout << "Введите индекс для вставки: ";
            std::cin >> index;
            std::cout << "Введите значение: ";
            std::cin >> value;
            size = insertElement(array, size, index, value);
            if (size != -1) {
                std::cout << "Элемент вставлен.\n";
            }
        }
        else if (choice == 2) {
            std::cout << "Введите индекс для удаления: ";
            std::cin >> index;
            size = removeElement(array, size, index);
            if (size != -1) {
                std::cout << "Элемент удалён.\n";
            }
        }
        else if (choice == 3) {
            printArray(array, size);
        }
        else if (choice == 4) {
            destroyArray(array);
            std::cout << "Программа завершена.\n";
            return 0;
        }
        else {
            std::cout << "Неверный выбор. Попробуйте снова.\n";
        }
    }

    return 0;
}
