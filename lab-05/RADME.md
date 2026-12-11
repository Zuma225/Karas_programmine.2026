# Лабораторная работа № 5. Память и указатели

**Вариант 2.** Развернуть динамический массив на месте двумя указателями (с начала и с конца).

## Сборка

```bash
cmake -S . -B build
cmake --build build
./build/lab-05
```

## Сборка с AddressSanitizer

```bash
cmake -S . -B build-asan -DUSE_ASAN=ON
cmake --build build-asan
./build-asan/lab-05
```

На MSVC используется флаг `/fsanitize=address` (и `/Zi` для отладочной информации);
на GCC/Clang — `-fsanitize=address -g`.

## Что демонстрирует программа

| Часть | Что показывает |
|-------|----------------|
| Ч1 | Адрес переменной, чтение и запись через указатель |
| Ч2 | `new[]`/`delete[]`, обход массива через `*(p + i)` без `operator[]` |
| Ч3 | `new`/`delete` vs `malloc`/`free` |
| Ч4 | Пример утечки памяти и как её ловит ASan (см. ниже) |
| Ч5 | `const int*`, `int* const`, `const int* const` |
| Ч6 | `enum class Status` + `switch` |
| Ч7 | Вариант 2: разворот массива двумя указателями |

## Ч3. new/delete против malloc/free

- `new`/`delete` — операторы C++. `new T` вызывает конструктор, `delete` — деструктор.
  При нехватке памяти `new` бросает `std::bad_alloc` (или возвращает `nullptr` в
  nothrow-форме). Тип уже известен, приведение не нужно.
- `malloc`/`free` — функции C. Возвращают `void*`, размер задаётся в байтах,
  конструкторы/деструкторы **не** вызываются. При ошибке `malloc` возвращает `nullptr`.
  Освобождать нужно строго парным `free`.
- Смешивать нельзя: `malloc` → `free`, `new` → `delete`, `new[]` → `delete[]`.

## Ч4. Утечка памяти и AddressSanitizer

Пример кода с утечкой (в финальной версии закомментирован/отсутствует):

```cpp
void leak() {
    int* p = new int[100];
    // delete[] p;  // забыли
}
```

AddressSanitizer (ASan) при запуске с `-fsanitize=address` перехватывает
выделения/освобождения памяти и в конце работы программы сообщает:

```
==12345==ERROR: LeakSanitizer: detected memory leaks
Direct leak of 400 byte(s) in 1 object(s) allocated from:
    #0 ... operator new[]
    #1 ... leak()
```

Чтобы увидеть это, соберите проект с `-DUSE_ASAN=ON` и вызовите `leak()` из `main`.
ASan также ловит use-after-free, double free, переполнение буфера и т.п.
Без `-g` сообщения будут без имён функций и строк — поэтому флаг `-g` важен.

## Ч5. Константные указатели

- `const int* p` — **указатель на константу**: нельзя менять `*p`, можно менять `p`.
  Попытка `*p = 5;` → ошибка компиляции `assignment of read-only location`.
- `int* const p` — **константный указатель**: можно менять `*p`, нельзя менять `p`.
  Попытка `p = &other;` → ошибка компиляции `assignment of read-only variable`.
- `const int* const p` — оба ограничения одновременно.

Эти ошибки компиляции можно проверить, раскомментировав соответствующие строки
в `demoConstPointers()`.

## Ч6. enum class

`enum class Status { Ok, EmptyInput, AllocationFailed };` — типобезопасный enum:
не приводится неявно к `int`, имена не «протекают» в окружающую область,
используется в `switch` для обработки результата операции.

## Ч7. Вариант 2 — алгоритм

Функция `reverseArray(int* begin, int* end)`, где `end` — указатель **за последним**
элементом (как в STL). Два указателя `left = begin` и `right = end - 1` идут
навстречу друг другу, меняя значения местами, пока `left < right`.
Сложность O(n), доп. память O(1).

## Обработка ошибок

`main` обёрнут в `try/catch`: ловятся `std::bad_alloc` (нехватка памяти) и
`std::exception`. Дополнительно используется `enum class Status` для возврата
кода операции из функций.