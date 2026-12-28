#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <string>
#ifdef _WIN32
#include <Windows.h>
#endif

const int N = 256;

char shift_char(char c, int k) {
    if (c >= 'a' && c <= 'z') return 'a' + (c - 'a' + k % 26 + 26) % 26;
    if (c >= 'A' && c <= 'Z') return 'A' + (c - 'A' + k % 26 + 26) % 26;
    return c;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    // ---- Ч1: длина C-строки вручную ----
    char s[N];
    std::cout << "Ч1. Введите строку: ";
    std::cin.getline(s, N);

    int len = 0;
    while (s[len] != '\0') len++;

    std::cout << "Вручную: " << len << ", strlen: " << strlen(s) << std::endl;

    // ---- Ч2: конкатенация и сравнение C-строк ----
    char a[N], b[N];
    std::cout << "Ч2. Первая строка: ";
    std::cin.getline(a, N);
    std::cout << "Вторая строка: ";
    std::cin.getline(b, N);

    char cat[N * 2];
    int i = 0;
    while (a[i] != '\0') { cat[i] = a[i]; i++; }
    int j = 0;
    while (b[j] != '\0') { cat[i + j] = b[j]; j++; }
    cat[i + j] = '\0';

    char libcat[N * 2];
    strcpy(libcat, a);
    strcat(libcat, b);

    int cmp = 0, k = 0;
    while (true) {
        unsigned char c1 = a[k], c2 = b[k];
        if (c1 != c2) { cmp = (c1 < c2) ? -1 : 1; break; }
        if (c1 == '\0') { cmp = 0; break; }
        k++;
    }

    std::cout << "Вручную: \"" << cat << "\", через strcat: \"" << libcat << "\"" << std::endl;
    std::cout << "Сравнение вручную: " << cmp << ", strcmp: " << strcmp(a, b) << std::endl;

    // ---- Ч3: то же на std::string ----
    std::string sa, sb;
    std::cout << "Ч3. Первая строка: ";
    std::getline(std::cin, sa);
    std::cout << "Вторая строка: ";
    std::getline(std::cin, sb);

    std::cout << "Длины: " << sa.length() << " и " << sb.length() << std::endl;
    std::cout << "Конкатенация: \"" << sa + sb << "\"" << std::endl;
    std::cout << "Равны? " << (sa == sb ? "да" : "нет")
              << ", compare: " << sa.compare(sb) << std::endl;

    // ---- Ч4: число <-> строка ----
    std::cout << "Ч4. to_string(42) = \"" << std::to_string(42) << "\"" << std::endl;

    try {
        std::cout << "stoi(\"123\") = " << std::stoi("123") << std::endl;
        std::cout << "stod(\"3.14\") = " << std::stod("3.14") << std::endl;
    } catch (...) {}

    std::string bad[] = {"привет", "12abc", "999999999999999999999", ""};
    for (auto &x : bad) {
        std::cout << "stoi(\"" << x << "\"): ";
        try {
            std::size_t pos = 0;
            int v = std::stoi(x, &pos);
            if (pos != x.length()) std::cout << "лишние символы" << std::endl;
            else std::cout << "ok, " << v << std::endl;
        } catch (const std::invalid_argument&) {
            std::cout << "не число" << std::endl;
        } catch (const std::out_of_range&) {
            std::cout << "слишком большое" << std::endl;
        }
    }

    // ---- Ч5: шифр Цезаря (вариант 15) ----
    char text[N];
    std::cout << "Ч5. Введите строку для шифрования: ";
    std::cin.getline(text, N);

    int shift = 3;
    std::cout << "Сдвиг (по умолчанию 3): ";
    std::string sh;
    std::getline(std::cin, sh);
    try {
        if (!sh.empty()) shift = std::stoi(sh);
    } catch (...) {
        std::cout << "Не число, беру 3" << std::endl;
        shift = 3;
    }

    char enc_c[N], dec_c[N];
    for (int i = 0; text[i] != '\0'; i++) enc_c[i] = shift_char(text[i], shift);
    enc_c[strlen(text)] = '\0';
    for (int i = 0; enc_c[i] != '\0'; i++) dec_c[i] = shift_char(enc_c[i], -shift);
    dec_c[strlen(enc_c)] = '\0';

    std::string enc_s, dec_s;
    for (char c : std::string(text)) enc_s += shift_char(c, shift);
    for (char c : enc_s) dec_s += shift_char(c, -shift);

    std::cout << "C-строка:  зашифровано \"" << enc_c << "\", расшифровано \"" << dec_c << "\"" << std::endl;
    std::cout << "std::string: зашифровано \"" << enc_s << "\", расшифровано \"" << dec_s << "\"" << std::endl;
    std::cout << "Совпадает? " << (strcmp(enc_c, enc_s.c_str()) == 0 ? "да" : "нет") << std::endl;

    return 0;
}