#include "Lab3_Algorithms.h"
#include <cstdio>
#include <cstring>
#include <windows.h>


void SetConsoleColor(const char* colorName) {
    // Получаем HANDLE (дескриптор) стандартного окна вывода
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    int colorCode = 7; // 7 - стандартный серый цвет консоли

    // Подбираем системный код цвета
    if (strcmp(colorName, "Красный") == 0)      colorCode = 12;
    else if (strcmp(colorName, "Зеленый") == 0) colorCode = 10;
    else if (strcmp(colorName, "Синий") == 0)   colorCode = 9;
    else if (strcmp(colorName, "Желтый") == 0)  colorCode = 14;
    else if (strcmp(colorName, "Белый") == 0)   colorCode = 15;

    // Применяем цвет
    SetConsoleTextAttribute(hConsole, colorCode);
}

void ResetConsoleColor() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 7); // Возвращаем серый
}

// ==========================================
// Визуализация и Ханойская башня
// ==========================================

// Печать стержня (принимает стек ПО ЗНАЧЕНИЮ, чтобы не сломать оригинал)
// Печать стержня (теперь со звездочками!)
void PrintPeg(Stack<Ring> peg, const char* pegName) {
    printf("%s:\n", pegName);

    // Максимальный размер диска для идеального выравнивания пирамидки по центру.
    // Так как у нас в меню ограничение до 5, берем 5.
    int MAX_PAD = 5;

    // Если стержень пустой, просто рисуем голый штырь
    if (peg.IsEmpty()) {
        for (int i = 0; i < MAX_PAD; i++) printf(" ");
        printf("|\n");
    }

    // Достаем и рисуем кольца
    while (!peg.IsEmpty()) {
        Ring r = peg.Pop();

        int starsCount = r.size * 2 - 1; // Формула нечетных чисел: 1, 3, 5, 7...
        int spacesCount = MAX_PAD - r.size + 1; // Отступ для центровки

        // 1. Печатаем пробелы слева
        for (int i = 0; i < spacesCount; i++) {
            printf(" ");
        }

        // 2. Включаем нужный цвет кольца
        SetConsoleColor(r.color);

        // 3. Рисуем сами звездочки
        for (int i = 0; i < starsCount; i++) {
            printf("*");
        }

        // 4. Сбрасываем цвет
        ResetConsoleColor();
        printf("\n");
    }

    // Рисуем красивое "основание" стержня
    printf("===========\n");
}
void MoveDisk(Stack<Ring>& from, Stack<Ring>& to, const char* fromName, const char* toName) {
    if (from.IsEmpty()) return;

    Ring disk = from.Pop();
    to.Push(disk);

    // Выводим заголовок хода ярко-белым
    SetConsoleColor("Белый");
    printf("\n=== Перемещение: %s -> %s ===\n", fromName, toName);
    ResetConsoleColor();

    // Рисуем состояние стержней
    PrintPeg(from, fromName);
    PrintPeg(to, toName);
    printf("======================================\n");

    // АНИМАЦИЯ: задержка 800 миллисекунд
    Sleep(800);
}

void SolveHanoi(int n, Stack<Ring>& source, Stack<Ring>& target, Stack<Ring>& auxiliary,
                const char* sourceName, const char* targetName, const char* auxName) {
    if (n == 0) return;

    SolveHanoi(n - 1, source, auxiliary, target, sourceName, auxName, targetName);
    MoveDisk(source, target, sourceName, targetName);
    SolveHanoi(n - 1, auxiliary, target, source, auxName, targetName, sourceName);
}


// Остальные функции

ArraySequence<int>* GenerateRange(int L, int H) {
    ArraySequence<int>* result = new ArraySequence<int>();
    if (L > H) return result;
    for (int i = L; i <= H; ++i) {
        result->Append(i);
    }
    return result;
}

bool IsPrime(const int& num) {
    if (num <= 1) return false;
    for (int i = 2; i * i <= num; ++i) {
        if (num % i == 0) return false;
    }
    return true;
}

ArraySequence<int>* GenerateFibonacci(int count) {
    ArraySequence<int>* result = new ArraySequence<int>();
    if (count <= 0) return result;
    result->Append(1);
    if (count == 1) return result;
    result->Append(1);
    for (int i = 2; i < count; ++i) {
        result->Append(result->Get(i - 1) + result->Get(i - 2));
    }
    return result;
}

// А-3.3: Разложение числа на простые множители
ArraySequence<int>* PrimeFactors(int num) {
    ArraySequence<int>* factors = new ArraySequence<int>();
    if (num <= 1) return factors;

    for (int i = 2; i <= num / i; ++i) {
        while (num % i == 0) {
            factors->Append(i);
            num /= i;
        }
    }
    if (num > 1) {
        factors->Append(num);
    }
    return factors;
}

// А-2.1: Рекуррентные последовательности  (Факториал)
ArraySequence<int>* GenerateFactorials(int count) {
    ArraySequence<int>* result = new ArraySequence<int>();
    if (count <= 0) return result;

    result->Append(1); // 1! = 1

    for (int i = 1; i < count; ++i) {
        // Каждый следующий элемент равен предыдущему, умноженному на текущий шаг
        int nextVal = result->Get(i - 1) * (i + 1);
        result->Append(nextVal);
    }
    return result;
}