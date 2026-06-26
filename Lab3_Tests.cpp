#include "Lab3_Tests.h"
#include "Stack.h"
#include "Lab3_Algorithms.h"
#include "Exceptions.h"
#include "UniquePtr.h"
#include <stdio.h>

// Вспомогательная функция контроля утверждений (кастомный assert)
void AssertLab3(bool condition, const char* message) {
    if (!condition) {
        printf("[ FAIL ] %s\n", message);
        throw Exception(message); // Безопасно выбрасываем исключение
    }
}

// Вспомогательная функция для вывода успешного прохождения группы тестов
void PrintSuccessLab3(const char* testName) {
    printf("[ OK ] %s\n", testName);
}

// Реализация тестирования Стека
void TestStack() {
    Stack<int> s;
    AssertLab3(s.IsEmpty(), "Стек должен быть пустым при создании");
    AssertLab3(s.GetSize() == 0, "Размер пустого стека должен быть 0");

    s.Push(10);
    s.Push(20);
    AssertLab3(s.GetSize() == 2, "Размер стека должен стать 2");
    AssertLab3(s.Peek() == 20, "Peek должен вернуть верхний элемент (20) без удаления");
    AssertLab3(s.GetSize() == 2, "Размер стека после Peek не должен измениться");

    int popped = s.Pop();
    AssertLab3(popped == 20, "Pop должен извлечь и вернуть 20");
    AssertLab3(s.GetSize() == 1, "Размер после Pop должен стать 1");

    s.Pop(); // Извлекаем последний элемент (10)

    bool caught = false;
    try {
        s.Pop();
    } catch (const Exception&) {
        caught = true;
    }
    AssertLab3(caught, "Должно выбрасываться исключение при Pop из пустого стека");

    // Тест перегрузки операторов (М-3)
    Stack<int> s1, s2;
    s1.Push(1); s1.Push(2);
    s2.Push(1); s2.Push(2);
    AssertLab3(s1 == s2, "Одинаковые стеки должны быть равны (operator==)");

    s2.Push(3);
    AssertLab3(s1 != s2, "Стеки разного размера не должны быть равны (operator!=)");

    PrintSuccessLab3("Класс Stack (АТД Стек и М-3)");
}

// Реализация тестирования алгоритмов
void TestLab3Algorithms() {
    // Тест проверки на простое число (А-3.2)
    AssertLab3(!IsPrime(0) && !IsPrime(1), "0 и 1 не являются простыми");
    AssertLab3(IsPrime(2) && IsPrime(3) && IsPrime(5) && IsPrime(13), "Проверка корректных простых чисел");
    AssertLab3(!IsPrime(4) && !IsPrime(9) && !IsPrime(15), "Проверка составных чисел");

    // Тест генерации диапазона (А-3)
    UniquePtr<ArraySequence<int>> range(GenerateRange(5, 7));
    AssertLab3(range->GetLength() == 3 && range->Get(0) == 5 && range->Get(2) == 7, "Ошибка генерации диапазона (GenerateRange)");

    // Тест чисел Фибоначчи (А-2.2)
    UniquePtr<ArraySequence<int>> fibs(GenerateFibonacci(5));
    AssertLab3(fibs->GetLength() == 5 && fibs->Get(3) == 3 && fibs->Get(4) == 5, "Ошибка генерации чисел Фибоначчи");

    // Тест разложения на простые множители (А-3.3)
    UniquePtr<ArraySequence<int>> factors(PrimeFactors(12));
    AssertLab3(factors->GetLength() == 3 && factors->Get(0) == 2 && factors->Get(2) == 3,
               "Ошибка разложения числа на простые множители (PrimeFactors)");

    // Тест генерации последовательности факториалов (А-2.1)
    UniquePtr<ArraySequence<int>> facts(GenerateFactorials(3));
    AssertLab3(facts->GetLength() == 3 && facts->Get(1) == 2 && facts->Get(2) == 6,
               "Ошибка генерации последовательности факториалов (GenerateFactorials)");

    PrintSuccessLab3("Предметные алгоритмы (Range, IsPrime, Fibonacci, PrimeFactors, Factorials)");
}

// Главная управляющая функция
void RunLab3Tests() {
    printf("\n======================================================\n");
    printf("         ЗАПУСК МОДУЛЬНЫХ ТЕСТОВ ЛР-3                 \n");
    printf("======================================================\n");
    try {
        TestStack();
        TestLab3Algorithms();
        printf("\n=> Все тесты для ЛР-3 успешно пройдены!\n");
    } catch (const Exception& e) {
        printf("\n=> [КРИТИЧЕСКАЯ ОШИБКА] Тестирование прервано: %s\n", e.GetMessage());
    }
}