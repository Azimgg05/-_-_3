#pragma once
#include "Sequence.h"
#include "ListSequence.h"
#include "Exceptions.h"
#include "UniquePtr.h"
#include "Algorithms.h"

template <class T>
class Stack {
private:
    Sequence<T>* elements;

    // Приватный конструктор
    explicit Stack(Sequence<T>* existingSequence);

public:
    // Правило трех
    Stack();
    Stack(const Stack<T>& other);
    Stack<T>& operator=(const Stack<T>& other);
    ~Stack();

    // Базовые операции стека
    void Push(const T& item);
    T Pop();
    T Peek() const;
    int GetSize() const;
    bool IsEmpty() const;

    // М-3: Перегрузка операторов
    bool operator==(const Stack<T>& other) const;
    bool operator!=(const Stack<T>& other) const;

    // Алгоритмы высшего порядка
    template <typename R>
    Stack<R>* Map(R (*mapper)(const T&)) const;

    Stack<T>* Where(bool (*predicate)(const T&)) const;

    template <typename R>
    R Reduce(R (*reducer)(const R&, const T&), const R& initial) const;

    Stack<T>* Concat(const Stack<T>& other) const;
    Stack<T>* GetSubsequence(int startIndex, int endIndex) const;
    int FindSubsequence(const Stack<T>& subStack) const;
};

#include "Stack.tpp"