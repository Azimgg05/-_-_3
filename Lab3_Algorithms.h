#pragma once
#include "Stack.h"
#include "ArraySequence.h"

// Структура, описывающая кольцо с формой и цветом
struct Ring {
    int size;           // Размер
    const char* color;  // Цвет
    const char* shape;  // Форма

    // Перегрузка операторов k
    bool operator==(const Ring& other) const {
        return size == other.size;
    }
    bool operator!=(const Ring& other) const {
        return !(*this == other);
    }
};


// Ханойская башня
void MoveDisk(Stack<Ring>& from, Stack<Ring>& to, const char* fromName, const char* toName);
void SolveHanoi(int n, Stack<Ring>& source, Stack<Ring>& target, Stack<Ring>& auxiliary,
                const char* sourceName, const char* targetName, const char* auxName);

// Функция для печати одного стержня с цветами
void PrintPeg(Stack<Ring> peg, const char* pegName);

// Алгоритмы
ArraySequence<int>* GenerateRange(int L, int H);
bool IsPrime(const int& num);
ArraySequence<int>* GenerateFibonacci(int count);

// А-3.3: Разложение числа на простые множители
ArraySequence<int>* PrimeFactors(int num);

// А-2.1: Рекуррентные последовательности (Факториал)
ArraySequence<int>* GenerateFactorials(int count);