// Задача 3. Упрощённый алгоритм Рабина-Карпа.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include<string>

int p = 53;
int n = 1000;

int find_substring_light_rabin_karp(const std::string& main_str, const std::string& sub_str);
long long real_string_hash(const std::string& Line);

int main()
{
    std::string Line;
    std::string under_Line;
    
    std::cout << "Enter the line in which the search will be performed:";
    std::cin >> Line;
    
    do
    {
        std::cout << "Enter the substring you want to find:";
        std::cin >> under_Line;

        int index = find_substring_light_rabin_karp(Line, under_Line);
        if (index != -1) {
            std::cout << "Substring  '" << under_Line << "' found by index " << index << std::endl;
        }
        else {
            std::cout << "Substring  '" << under_Line << "' not found." << std::endl;
        }
    } while (under_Line != "exit");

    return EXIT_SUCCESS;
}

// Основная функция поиска подстроки методом Рабина-Карпа
int find_substring_light_rabin_karp(const std::string& Line, const std::string& under_Line) {
    if (under_Line.empty()) return 0;       // Пустая подстрока считается найденной сразу
    if (Line.size() < under_Line.size()) return -1; // Подстрока длиннее строки

    int len_main = Line.length();
    int len_sub = under_Line.length();

    // Расчёт хеша подстроки
    long long target_hash = real_string_hash(under_Line);
    

    // Начальный расчёт хеша для первого окна главной строки
    long long current_hash = real_string_hash(Line.substr(0, len_sub));
    
    // std::cout << target_hash << "   " << current_hash << std::endl;
        
    // Проверка начальных позиций
    if (current_hash == target_hash && Line.substr(0, len_sub) == under_Line) {
        return 0;
    }

    // Предрассчитанная максимальная степень prime^(len_sub - 1)
    long long max_power = 1;
    for (int i = 0; i < len_sub - 1; ++i) {
        max_power = (max_power * p) % n;
    }

    // Ищем дальше окно за окном
    for (int i = 1; i <= len_main - len_sub; ++i) {
        // Пересчитываем хеш для текущего окна
        current_hash = real_string_hash(Line.substr(i, len_sub));
  
     //   std::cout << target_hash << "   " << current_hash << "  " << Line.substr(i, len_sub) << std::endl;
        // Совпадение хешей - дополнительная проверка на точность
        if (current_hash == target_hash &&
            Line.substr(i, len_sub) == under_Line) {
            return i;
        }
    }

    return -1; // Не нашли подстроку
}

long long real_string_hash(const std::string& Line)
{
 
    long long hash_value = 0;
    long long pow_p = 1;
    for (char c : Line) {
        hash_value = (hash_value + ((static_cast<long long>(c) - '0') * pow_p)) % n;
        pow_p = (pow_p * static_cast<long long>(p)) % n;
    }
    return hash_value;
}


// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
