# Семинар 6: Очередь отложенных вызовов (PendingQueue)

## Предметная область: IT-компания

Проект демонстрирует реализацию очереди отложенных вызовов функций и методов с использованием вариадических шаблонов. Очередь интегрирована с ранее разработанными компонентами: полиморфной иерархией сотрудников (Developer, Manager, Tester) и шаблонной коллекцией MyContainer<T> на основе отсортированного связного списка.

---

## Цель работы

Реализовать очередь отложенных вызовов функций и методов классов из предметной области IT-компания с использованием вариадических шаблонов, обеспечивающую возможность добавления в очередь вызовов с произвольным количеством и типами аргументов, а также последующее выполнение этих вызовов в порядке очереди.

---

## Задачи работы

1. Создать абстрактный базовый класс IPending с виртуальным методом run() и виртуальным деструктором

2. Реализовать шаблонный класс Pending, наследующий IPending, для хранения отложенного вызова и его аргументов произвольных типов

3. Использовать std::tuple для хранения аргументов

4. Применить std::apply для распаковки кортежа и вызова функции

5. Реализовать класс PendingQueue, управляющий очередью отложенных вызовов с методами:
   - enqueue — добавление отложенного вызова
   - run_one — выполнение одного вызова
   - run_all — выполнение всех вызовов

6. Продемонстрировать отложенный вызов:
   - Свободных функций
   - Лямбда-выражений
   - Методов классов (в том числе методов Employee и его наследников)

7. Интегрировать очередь отложенных вызовов с ранее разработанной предметной областью

---

## Структура проекта
```bash
sem6_pcs/
├── IWorkable.h # Абстрактный интерфейс работника
├── Employee.h # Базовый абстрактный класс сотрудника
├── Developer.h # Класс разработчика
├── Manager.h # Класс менеджера
├── Tester.h # Класс тестировщика
├── MyContainer.h # Шаблонная коллекция (отсортированный список)
├── PendingQueue.h # Очередь отложенных вызовов
├── main.cpp # Демонстрация работы
├── CMakeLists.txt # Файл сборки
└── README.md # Документация
```

---

## Ключевые компоненты

### 1. Базовый класс IPending

```cpp
class IPending {
public:
    virtual void run() = 0;
    virtual ~IPending() = default;
};
```
### 2. Шаблонный класс Pending
```bash
template<typename Callable, typename... Args>
class Pending : public IPending {
private:
    Callable _callable;
    std::tuple<Args...> _args;

public:
    Pending(Callable callable, Args... args)
        : _callable(callable)
        , _args(std::make_tuple(args...)) {}

    virtual void run() override {
        std::apply(_callable, _args);
    }
};
```
### 3. Класс PendingQueue
```bash
class PendingQueue : private std::queue<std::unique_ptr<IPending>> {
public:
    ~PendingQueue() {
        printf("%ld pending items dropped\n", size());
    }

    template<typename Callable, typename... ArgTypes>
    void enqueue(Callable callable, ArgTypes... args) {
        using PendingType = Pending<Callable, ArgTypes...>;
        emplace(std::make_unique<PendingType>(callable, args...));
    }

    void run_one() {
        if (empty()) return;
        front()->run();
        pop();
    }

    void run_all() {
        while (!empty()) run_one();
    }
    
    size_t pending_count() const { return size(); }
};
```

# Сборка и запуск
```bash
cd PCH_sem6
rm -rf build
mkdir build && cd build
cmake ..
make
./it_company_queue
```