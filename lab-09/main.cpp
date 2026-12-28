#include <iostream>
#include <string>
#include <cstdlib>

/* ============================================================
   Ч1. Структура по варианту 7:
   Список читателей библиотеки (имя, число книг на руках).
   Операция: удалить тех, у кого 0 книг.
   ============================================================ */

struct Reader {
    std::string name = "Без имени";
    int books = 0;          // число книг на руках
    char category = 'A';    // поле для демонстрации паддинга (Ч2)

    // Конструктор с параметрами
    Reader(const std::string& new_name, int new_books)
        : name(new_name), books(new_books) {
        std::cout << "[Конструктор] Создан читатель: " << name
                  << " (книг: " << books << ")\n";
    }

    // Деструктор
    ~Reader() {
        std::cout << "[Деструктор] Уничтожен читатель: " << name << "\n";
    }
};

/* ============================================================
   Ч3. Битовые поля — маленькая структура из флагов по 1 биту
   ============================================================ */

struct Flags {
    unsigned char flag1 : 1;
    unsigned char flag2 : 1;
    unsigned char flag3 : 1;
    unsigned char flag4 : 1;
    unsigned char flag5 : 1;
    unsigned char flag6 : 1;
    unsigned char flag7 : 1;
    unsigned char flag8 : 1;
};

/* ============================================================
   Ч4. Односвязный список узлов структуры Reader
   ============================================================ */

struct Node {
    Reader data;
    Node* next;

    explicit Node(const Reader& r) : data(r), next(nullptr) {}
};

struct List {
    Node* head = nullptr;
    Node* tail = nullptr;

    List() = default;
    List(const List&) = delete;
    List& operator=(const List&) = delete;

    // Вставка в начало
    void add_begin(const Reader& r) {
        Node* node = new Node(r);
        if (head == nullptr) {
            head = tail = node;
        } else {
            node->next = head;
            head = node;
        }
    }

    // Вставка в конец
    void add_end(const Reader& r) {
        Node* node = new Node(r);
        if (head == nullptr) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }

    // Обход с выводом всех узлов
    void print() const {
        if (head == nullptr) {
            std::cout << "(список пуст)\n";
            return;
        }
        const Node* cur = head;
        while (cur != nullptr) {
            std::cout << "  " << cur->data.name
                      << " — книг на руках: " << cur->data.books << "\n";
            cur = cur->next;
        }
    }

    // Удаление узла по критерию: у читателя 0 книг
    void remove_zero_books() {
        Node* prev = nullptr;
        Node* cur = head;

        while (cur != nullptr) {
            if (cur->data.books == 0) {
                Node* to_delete = cur;
                Node* next_node = cur->next;   // сохраняем указатель на следующий

                if (prev == nullptr) {
                    head = next_node;
                } else {
                    prev->next = next_node;
                }

                if (to_delete == tail) {
                    tail = prev;
                }

                delete to_delete;
                cur = next_node;
                // prev не меняется
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
    }

    // Полная очистка списка
    void clear() {
        Node* cur = head;
        while (cur != nullptr) {
            Node* next_node = cur->next;
            delete cur;
            cur = next_node;
        }
        head = tail = nullptr;
    }

    ~List() {
        clear();
    }
};

/* ============================================================
   main
   ============================================================ */

int main() {
    system("chcp 65001 > nul");

    std::cout << "=== Ч2. sizeof и паддинг ===\n";

    Reader sample("Иван", 3);

    size_t struct_size = sizeof(Reader);
    size_t fields_sum = sizeof(sample.name) + sizeof(sample.books) + sizeof(sample.category);

    std::cout << "sizeof(Reader)        = " << struct_size << " байт\n";
    std::cout << "Сумма sizeof полей    = " << fields_sum << " байт\n";
    if (struct_size == fields_sum) {
        std::cout << "Размеры равны (паддинга нет).\n";
    } else {
        std::cout << "Размер структуры больше суммы полей на "
                  << (struct_size - fields_sum)
                  << " байт(а) — это паддинг.\n";
    }

    std::cout << "\n=== Ч3. Битовые поля ===\n";
    std::cout << "sizeof(Flags) = " << sizeof(Flags) << " байт\n";
    std::cout << "Если бы использовать 8 отдельных bool-полей: "
              << 8 * sizeof(bool) << " байт\n";

    std::cout << "\n=== Ч4–Ч5. Односвязный список (вариант 7) ===\n";

    {
        List readers;
        readers.add_begin(Reader("Анна", 2));
        readers.add_end(Reader("Борис", 0));
        readers.add_end(Reader("Виктор", 5));
        readers.add_end(Reader("Галина", 0));
        readers.add_begin(Reader("Дмитрий", 1));
        readers.add_end(Reader("Елена", 0));

        std::cout << "\nСписок читателей до удаления:\n";
        readers.print();

        std::cout << "\nУдаляем читателей с 0 книг...\n";
        readers.remove_zero_books();

        std::cout << "\nСписок читателей после удаления:\n";
        readers.print();

        std::cout << "\nОчистка списка (деструктор)...\n";
    }

    std::cout << "\nПрограмма завершена.\n";
    return 0;
}