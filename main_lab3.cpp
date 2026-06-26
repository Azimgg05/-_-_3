#include <stdio.h>
#include <locale.h>
#include <windows.h>

// Заголовки из ЛР-2
#include "ArraySequence.h"
#include "Algorithms.h"
#include "Tests.h"
#include "UniquePtr.h"
#include "Exceptions.h"

// Заголовки из ЛР-3
#include "Stack.h"
#include "Lab3_Algorithms.h"
#include "Lab3_Tests.h"

int GetIntInput() {
    int value;
    while (scanf("%d", &value) != 1) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
        printf("Ошибка ввода! Введите целое число: ");
    }
    return value;
}

// Вывод стека
void PrintStack(Stack<int>& s, const char* name) {
    Stack<int> temp;
    printf("%s [ВЕРШИНА -> ", name);

    while (!s.IsEmpty()) {
        int val = s.Pop();
        printf("%d ", val);
        temp.Push(val);
    }
    printf("<- ДНО]\n");

    while (!temp.IsEmpty()) {
        s.Push(temp.Pop());
    }
}

// Функции-правила алгоритмов Map, Where и Reduce

int MultiplyByTen(const int& val) {
    return val * 10;
}

bool IsEvenValue(const int& val) {
    return val % 2 == 0;
}

int SumElements(const int& acc, const int& val) {
    return acc + val;
}

void DemonstrateStack() {
    Stack<int> userStack;
    int action = -1;

    printf("\n--- ИНТЕРАКТИВНЫЙ РЕЖИМ: СТЕК (С-3 И ДОПОЛНИТЕЛЬНЫЕ ОПЕРАЦИИ) ---\n");

    while (action != 0) {
        printf("\n------------------------------------------------\n");
        printf("Текущий размер стека: %d\n", userStack.GetSize());
        printf("1. Push (Добавить элемент на вершину)\n");
        printf("2. Pop (Извлечь элемент с вершины)\n");
        printf("3. Peek (Посмотреть вершину без извлечения)\n");
        printf("4. Распечатать весь стек\n");
        printf("5. Проверить перегрузку операторов == и != (М-3)\n");
        printf("6. [MAP] Умножить все элементы стека на 10\n");
        printf("7. [WHERE] Отфильтровать (оставить только четные)\n");
        printf("8. [REDUCE] Найти сумму всех элементов стека\n");
        printf("9. [CONCAT] Приклеить другой тестовый стек снизу\n");
        printf("10. [SLICE] Получить подстек (GetSubsequence)\n");
        printf("11. [FIND] Найти подстек (FindSubsequence)\n");
        printf("0. Вернуться в главное меню\n");
        printf("------------------------------------------------\n");
        printf("Выберите действие: ");

        action = GetIntInput();

        try {
            switch (action) {
                case 1: {
                    printf("Введите целое число: ");
                    int val = GetIntInput();
                    userStack.Push(val);
                    printf("-> Число %d добавлено в стек.\n", val);
                    break;
                }
                case 2: {
                    printf("-> Извлечено число: %d\n", userStack.Pop());
                    break;
                }
                case 3: {
                    printf("-> На вершине стека находится: %d\n", userStack.Peek());
                    break;
                }
                case 4: {
                    PrintStack(userStack, "Пользовательский стек");
                    break;
                }
                case 5: {
                    printf("\n--- Демонстрация М-3 (Перегрузка == и !=) ---\n");
                    Stack<int> copyStack(userStack);
                    printf("Создана точная копия вашего стека.\n");
                    printf("Ваш Стек == Копия? : %s\n", (userStack == copyStack ? "ДА" : "НЕТ"));
                    printf("Добавляем число 999 в копию...\n");
                    copyStack.Push(999);
                    printf("Ваш Стек == Копия? : %s\n", (userStack == copyStack ? "ДА" : "НЕТ"));
                    break;
                }
                case 6: {
                    printf("\n--- Применяем алгоритм MAP (x10) ---\n");
                    UniquePtr<Stack<int>> mapped(userStack.Map(MultiplyByTen));
                    PrintStack(*mapped, "Результат Map");
                    break;
                }
                case 7: {
                    printf("\n--- Применяем алгоритм WHERE (только четные) ---\n");
                    UniquePtr<Stack<int>> filtered(userStack.Where(IsEvenValue));
                    PrintStack(*filtered, "Результат Where");
                    break;
                }
                case 8: {
                    printf("\n--- Применяем алгоритм REDUCE (сумма) ---\n");
                    int sum = userStack.Reduce(SumElements, 0);
                    printf("Сумма всех элементов в стеке: %d\n", sum);
                    break;
                }
                case 9: {
                    printf("\n--- Применяем алгоритм CONCAT ---\n");
                    Stack<int> extraStack;
                    extraStack.Push(88);
                    extraStack.Push(99);
                    printf("Создан дополнительный стек для приклейки:\n");
                    PrintStack(extraStack, "Доп. Стек");
                    UniquePtr<Stack<int>> concated(userStack.Concat(extraStack));
                    PrintStack(*concated, "Объединенный Стек");
                    break;
                }
                case 10: {
                    printf("\n--- Извлечение подстека ---\n");
                    printf("Введите начальный индекс (0 - это вершина): ");
                    int startIdx = GetIntInput();
                    printf("Введите конечный индекс: ");
                    int endIdx = GetIntInput();
                    UniquePtr<Stack<int>> sub(userStack.GetSubsequence(startIdx, endIdx));
                    PrintStack(*sub, "Извлеченный Подстек");
                    break;
                }
                case 11: {
                    printf("\n--- Поиск подстека ---\n");
                    Stack<int> searchStack;
                    printf("Сколько чисел будет в искомом подстеке? ");
                    int count = GetIntInput();
                    printf("Вводите элементы от ВЕРШИНЫ ко ДНУ (по одному):\n");
                    for (int i = 0; i < count; ++i) {
                        printf("Элемент %d: ", i + 1);
                        searchStack.Push(GetIntInput());
                    }
                    Stack<int> correctSearchStack;
                    while (!searchStack.IsEmpty()) {
                        correctSearchStack.Push(searchStack.Pop());
                    }

                    int index = userStack.FindSubsequence(correctSearchStack);
                    if (index != -1) {
                        printf("\n[УСПЕХ] Подстек найден! Он начинается с индекса %d (от вершины стека).\n", index);
                    } else {
                        printf("\n[НЕ НАЙДЕНО] Такого подстека внутри вашего стека нет.\n");
                    }
                    break;
                }
                case 0:
                    printf("Выход в главное меню.\n");
                    break;
                default:
                    printf("Некорректный выбор. Попробуйте снова.\n");
                    break;
            }
        } catch (const Exception& e) {
            printf("\n[!] ОШИБКА АЛГОРИТМА/СТЕКА: %s\n", e.GetMessage());
        }
    }
}

// ХАНОЙСКАЯ БАШНЯ (А-13)

void DemonstrateHanoi() {
    printf("\n--- ХАНОЙСКАЯ БАШНЯ (А-13: С ФОРМОЙ И ЦВЕТОМ) ---\n");
    printf("Введите количество предметов (1-5 для наглядности): ");
    int n = GetIntInput();

    if (n < 1) {
        printf("Количество предметов должно быть положительным.\n");
        return;
    }

    printf("На каком стержне они находятся изначально? (1, 2 или 3): ");
    int startRod = GetIntInput();
    if (startRod < 1 || startRod > 3) startRod = 1;

    Stack<Ring> rods[3];

    const char* colors[] = {"Красный", "Синий", "Зеленый", "Желтый", "Белый"};
    const char* shapes[] = {"Круг", "Квадрат", "Треугольник", "Шестиугольник", "Звезда"};

    UniquePtr<ArraySequence<Ring>> itemsList(new ArraySequence<Ring>());
    for (int i = n; i >= 1; --i) {
        Ring newRing;
        newRing.size = i;
        newRing.color = colors[i % 5];
        newRing.shape = shapes[i % 5];
        itemsList->Append(newRing);
    }

    for (int i = 0; i < itemsList->GetLength(); ++i) {
        rods[startRod - 1].Push(itemsList->Get(i));
    }

    printf("\n[ ИСХОДНОЕ СОСТОЯНИЕ ]\n");
    for (int i = 0; i < 3; ++i) {
        char rodName[20];
        sprintf(rodName, "Стержень %d", i + 1);
        PrintPeg(rods[i], rodName); // Заменили на цветную PrintPeg из заголовка
    }

    printf("\nЗапуск алгоритма перекладывания...\n");

    // Определяем целевой и вспомогательный стержни
    int targetRod = (startRod == 3) ? 1 : 3;
    int auxRod = 6 - startRod - targetRod;

    // Генерируем строки с именами для красивого вывода
    char startName[30], targetName[30], auxName[30];
    sprintf(startName, "Стержень %d", startRod);
    sprintf(targetName, "Стержень %d", targetRod);
    sprintf(auxName, "Стержень %d", auxRod);

    // Запускаем обновленный алгоритм!
    SolveHanoi(n, rods[startRod - 1], rods[targetRod - 1], rods[auxRod - 1],
               startName, targetName, auxName);

    printf("\n[ КОНЕЧНОЕ СОСТОЯНИЕ ]\n");
    for (int i = 0; i < 3; ++i) {
        char rodName[20];
        sprintf(rodName, "Стержень %d", i + 1);
        PrintPeg(rods[i], rodName); // Заменили на цветную PrintPeg
    }
}

void DemonstrateRangeAndFilter() {
    printf("\n--- ГЕНЕРАЦИЯ И ФИЛЬТРАЦИЯ (А-3 И А-3.2) ---\n");
    printf("Введите начало диапазона (L): ");
    int L = GetIntInput();
    printf("Введите конец диапазона (H): ");
    int H = GetIntInput();

    UniquePtr<ArraySequence<int>> range(GenerateRange(L, H));

    printf("Исходная последовательность: ");
    for (int i = 0; i < range->GetLength(); ++i) {
        printf("%d ", range->Get(i));
    }

    printf("\nФильтрация простых чисел (Where + IsPrime)...\n");
    UniquePtr<Sequence<int>> primes(Where(range.Get(), IsPrime));

    printf("Результат: ");
    for (int i = 0; i < primes->GetLength(); ++i) {
        printf("%d ", primes->Get(i));
    }
    printf("\n");
}

void DemonstrateFibonacci() {
    printf("\n--- ЧИСЛА ФИБОНАЧЧИ (А-2.2) ---\n");
    printf("Сколько чисел сгенерировать? ");
    int count = GetIntInput();

    UniquePtr<ArraySequence<int>> fibs(GenerateFibonacci(count));

    printf("Результат: ");
    for (int i = 0; i < fibs->GetLength(); ++i) {
        printf("%d ", fibs->Get(i));
    }
    printf("\n");
}

// Демонстрация А-3.3
void DemonstratePrimeFactors() {
    printf("\n--- РАЗЛОЖЕНИЕ НА ПРОСТЫЕ МНОЖИТЕЛИ (А-3.3) ---\n");
    printf("Введите целое число для разложения: ");
    int num = GetIntInput();

    UniquePtr<ArraySequence<int>> factors(PrimeFactors(num));

    printf("Простые множители числа %d: ", num);
    if (factors->GetLength() == 0) {
        printf("нет (число <= 1)");
    } else {
        for (int i = 0; i < factors->GetLength(); ++i) {
            printf("%d ", factors->Get(i));
        }
    }
    printf("\n");
}

// Демонстрация А-2.1
void DemonstrateFactorials() {
    printf("\n--- ГЕНЕРАЦИЯ ПОСЛЕДОВАТЕЛЬНОСТИ ФАКТОРИАЛОВ (А-2.1) ---\n");
    printf("Сколько факториалов сгенерировать? ");
    int count = GetIntInput();

    UniquePtr<ArraySequence<int>> facts(GenerateFactorials(count));

    printf("Результат: ");
    for (int i = 0; i < facts->GetLength(); ++i) {
        printf("%d! = %d   ", i + 1, facts->Get(i));
    }
    printf("\n");
}

// Общее меню
int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    int choice = -1;

    while (choice != 0) {
        printf("\n============================================\n");
        printf("     ИНТЕГРИРОВАННОЕ МЕНЮ (ЛР-2 И ЛР-3)  \n");
        printf("============================================\n");
        printf("1. Стек: Тестирование функций (С-3, М-3)\n");
        printf("2. Алгоритм: Ханойская башня (А-13)\n");
        printf("3. Алгоритм: Простые числа в диапазоне (А-3)\n");
        printf("4. Алгоритм: Числа Фибоначчи (А-2.2)\n");
        printf("5. Алгоритм: Разложение на простые множители (А-3.3)\n");
        printf("6. Алгоритм: Генерация факториалов (А-2.1)\n");
        printf("7. Запустить тесты ЛР-3 (Стек и задачи)\n");
        printf("8. Запустить старые тесты ЛР-2 (Фундамент)\n");
        printf("0. Выход\n");
        printf("============================================\n");
        printf("Выберите пункт: ");

        choice = GetIntInput();

        try {
            switch (choice) {
                case 1: DemonstrateStack(); break;
                case 2: DemonstrateHanoi(); break;
                case 3: DemonstrateRangeAndFilter(); break;
                case 4: DemonstrateFibonacci(); break;
                case 5: DemonstratePrimeFactors(); break;
                case 6: DemonstrateFactorials(); break;
                case 7: RunLab3Tests(); break;
                case 8:
                    RunCoreTests();   // Из Tests.cpp (ЛР-2)
                    RunBonusTests();  // Из Tests.cpp (ЛР-2)
                    break;
                case 0: printf("Завершение работы.\n"); break;
                default: printf("Некорректный выбор.\n"); break;
            }
        } catch (const Exception& e) {
            printf("\n[!] Ошибка: %s\n", e.GetMessage());
        } catch (...) {
            printf("\n[!] Непредвиденная критическая ошибка.\n");
        }
    }

    return 0;
}