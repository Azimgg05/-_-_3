// ==========================================
// Конструкторы, деструктор и оператор присваивания
// ==========================================

template <class T>
Stack<T>::Stack(Sequence<T>* existingSequence)
    : elements(existingSequence) {
}

template <class T>
Stack<T>::Stack()
    : elements(new ListSequence<T>()) {
}

template <class T>
Stack<T>::Stack(const Stack<T>& other)
    : elements(new ListSequence<T>(*static_cast<ListSequence<T>*>(other.elements))) {
}

template <class T>
Stack<T>& Stack<T>::operator=(const Stack<T>& other) {
    if (this != &other) {
        delete elements;
        elements = new ListSequence<T>(*static_cast<ListSequence<T>*>(other.elements));
    }
    return *this;
}

template <class T>
Stack<T>::~Stack() {
    delete elements;
}

// ==========================================
// Базовые операции LIFO
// ==========================================

template <class T>
void Stack<T>::Push(const T& item) {
    elements->Prepend(item);
}

template <class T>
T Stack<T>::Pop() {
    if (elements->GetLength() == 0) {
        throw IndexOutOfRange("Стек пуст, невозможно выполнить Pop");
    }

    T topItem = elements->GetFirst();

    if (elements->GetLength() == 1) {
        delete elements;
        elements = new ListSequence<T>();
    } else {
        Sequence<T>* newElements = elements->GetSubsequence(1, elements->GetLength() - 1);
        delete elements;
        elements = newElements;
    }

    return topItem;
}

template <class T>
T Stack<T>::Peek() const {
    if (elements->GetLength() == 0) {
        throw IndexOutOfRange("Стек пуст, невозможно выполнить Peek");
    }
    return elements->GetFirst();
}

template <class T>
int Stack<T>::GetSize() const {
    return elements->GetLength();
}

template <class T>
bool Stack<T>::IsEmpty() const {
    return elements->GetLength() == 0;
}

// ==========================================
// Перегрузка операторов (М-3)
// ==========================================

template <class T>
bool Stack<T>::operator==(const Stack<T>& other) const {
    if (this->GetSize() != other.GetSize()) return false;
    UniquePtr<Iterator<T>> it1(this->elements->GetIterator());
    UniquePtr<Iterator<T>> it2(other.elements->GetIterator());
    while (it1->HasNext() && it2->HasNext()) {
        if (it1->Next() != it2->Next()) return false;
    }
    return true;
}

template <class T>
bool Stack<T>::operator!=(const Stack<T>& other) const {
    return !(*this == other);
}

// ==========================================
// Алгоритмы высшего порядка
// ==========================================

// двойной template Первый для класса, второй для функции Map.
template <class T>
template <typename R>
Stack<R>* Stack<T>::Map(R (*mapper)(const T&)) const {
    return new Stack<R>(::Map<T, R>(this->elements, mapper));
}

template <class T>
Stack<T>* Stack<T>::Where(bool (*predicate)(const T&)) const {
    return new Stack<T>(::Where<T>(this->elements, predicate));
}

template <class T>
template <typename R>
R Stack<T>::Reduce(R (*reducer)(const R&, const T&), const R& initial) const {
    return ::Reduce<T, R>(this->elements, reducer, initial);
}

template <class T>
Stack<T>* Stack<T>::Concat(const Stack<T>& other) const {
    return new Stack<T>(this->elements->Concat(other.elements));
}

template <class T>
Stack<T>* Stack<T>::GetSubsequence(int startIndex, int endIndex) const {
    return new Stack<T>(this->elements->GetSubsequence(startIndex, endIndex));
}

template <class T>
int Stack<T>::FindSubsequence(const Stack<T>& subStack) const {
    if (subStack.GetSize() == 0) return 0;
    if (this->GetSize() < subStack.GetSize()) return -1;

    for (int i = 0; i <= this->GetSize() - subStack.GetSize(); ++i) {
        bool match = true;
        for (int j = 0; j < subStack.GetSize(); ++j) {
            if (this->elements->Get(i + j) != subStack.elements->Get(j)) {
                match = false;
                break;
            }
        }
        if (match) {
            return i;
        }
    }
    return -1;
}