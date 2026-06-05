#include "notes.hpp"

#include <ctime>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

/**
 * @brief Путь к файлу с заметками.
 *
 * Задаётся пользователем при запуске программы.
 */
std::string Path;

/**
 * @brief Символ-разделитель полей заметки в файле.
 */
char sep = '`';

/**
 * @brief Флаг первого вывода меню.
 */
bool first = false;

/**
 * @brief Выводит главное меню программы.
 *
 * При первом вызове также выводит приветствие.
 */
void printMenu() {
    if (!first) {
        std::cout << "\033[36m\nЗдравствуйте! Это менеджер заметок.\033[0m\n";
        first = true;
    }
    std::cout << "\n1 - Добавить новую заметку\n2 - Редактировать заметку\n3 - Удалить заметку\n"
                 "4 - Показать все заметки\n5 - Поиск заметки\n6 - Выйти из программы\n\nВыберите пункт меню: ";
}

/**
 * @brief Генерирует новый ID заметки.
 *
 * Считывает последний ID из файла заметок и возвращает следующий.
 *
 * @return Новый ID заметки.
 * @throws std::runtime_error Если файл заметок не удалось открыть.
 */
int NewNoteId() {
    std::ifstream file(Path);

    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл заметок: " + Path);
    }

    std::string line;
    int last_id = 0;
    while (std::getline(file, line)) {
        int pos = line.find(sep);
        last_id = std::stoi(line.substr(0, pos));
    }
    return last_id + 1;
}

/**
 * @brief Шифрует или расшифровывает текст.
 *
 * Использует XOR-шифрование. Повторный вызов с тем же ключом
 * возвращает исходный текст.
 *
 * @param text Текст для обработки.
 * @param key Ключ шифрования.
 * @return Обработанный текст.
 */
std::string crypt(std::string text, std::string key) {
    std::string result = text;
    for (size_t i = 0; i < text.length(); ++i) {
        char encrypted = text[i] ^ key[i % key.length()];
        result[i] = encrypted;
    }
    return result;
}

/**
 * @brief Вычисляет хеш пароля.
 *
 * Используется для хранения пароля не в открытом виде.
 *
 * @param password Исходный пароль.
 * @return Хеш пароля в виде строки.
 */
std::string hash(std::string password) {
    unsigned long hash = 5381;
    for (char c : password) {
        hash = ((hash << 5) + hash) + c;
    }
    return std::to_string(hash);
}

/**
 * @brief Возвращает текущую дату и время.
 *
 * @return Строка с датой и временем в формате YYYY-MM-DD HH:MM:SS.
 */
std::string getTime() {
    std::time_t sec = std::time(nullptr);
    std::tm* date = std::localtime(&sec);
    char buffer[99];
    std::strftime(buffer, 99, "%Y-%m-%d %H:%M:%S", date);
    return std::string(buffer);
}

/**
 * @brief Выводит одну заметку на экран.
 *
 * Разбирает строку из файла на поля заметки. Если заметка защищена
 * паролем, запрашивает пароль перед выводом.
 *
 * @param line Строка с данными заметки из файла.
 * @throws std::runtime_error Если введён неверный пароль.
 */
void printNote(std::string line) {
    int pos1 = line.find(sep);
    int pos2 = line.find(sep, pos1 + 1);
    int pos3 = line.find(sep, pos2 + 1);
    int pos4 = line.find(sep, pos3 + 1);
    int pos5 = line.find(sep, pos4 + 1);
    int pos6 = line.find(sep, pos5 + 1);

    std::string id = line.substr(0, pos1);
    std::string title = line.substr(pos1 + 1, pos2 - pos1 - 1);
    std::string text = line.substr(pos2 + 1, pos3 - pos2 - 1);
    std::string tags = line.substr(pos3 + 1, pos4 - pos3 - 1);
    std::string time = line.substr(pos4 + 1, pos5 - pos4 - 1);
    std::string last_time = line.substr(pos5 + 1, pos6 - pos5 - 1);
    std::string password = line.substr(pos6 + 1);

    if (!password.empty()) {
        std::string input_password;
        std::cout << "\nВведите пароль для просмотра заметки c ID = " << id << ": ";
        std::getline(std::cin, input_password);
        std::cout << "\033[1A\033[2K";
        std::cout << "\033[1A\033[2K";
        std::cout << std::flush;

        if (hash(input_password) != password) {
            throw std::runtime_error("Неверный пароль. Пожалуйста, попробуйте еще раз.");
        }

        text = crypt(text, input_password);
    }

    std::cout << "\n------------------------------------------------\n";
    std::cout << "ID: " << id << "\nЗаголовок: " << title << "\nТекст: " << text << "\nТеги: " << tags
              << "\nВремя создания: " << time << "\nВремя последнего изменения: " << last_time;
}

/**
 * @brief Добавляет новую заметку.
 *
 * Запрашивает у пользователя заголовок, текст, теги и пароль,
 * затем сохраняет заметку в файл.
 *
 * @throws std::runtime_error Если файл заметок не удалось открыть для записи.
 */
void addNewNote() {
    int id = NewNoteId();
    std::string title, text, tags, password;

    std::cout << "Введите заголовок заметки: ";
    std::getline(std::cin, title);
    std::cout << "Введите текст заметки: ";
    std::getline(std::cin, text);
    std::cout << "Введите теги (в формате #тег1 #тег2 ...): ";
    std::getline(std::cin, tags);
    std::cout << "Введите пароль для заметки (оставьте поле пустым, если не хотите устанавливать пароль): ";
    std::getline(std::cin, password);

    if (!password.empty()) {
        text = crypt(text, password);
        password = hash(password);
    }

    std::ofstream file(Path, std::ios::app);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл заметок для записи: " + Path);
    }

    file << id << sep << title << sep << text << sep << tags << sep << getTime() << sep << getTime() << sep << password
         << "\n";

    std::cout << "\n\033[32mЗаметка успешно добавлена!\033[0m\n";
}

/**
 * @brief Редактирует существующую заметку.
 *
 * Ищет заметку по ID и позволяет изменить заголовок, текст,
 * теги или пароль.
 *
 * @throws std::runtime_error Если заметка не найдена.
 * @throws std::runtime_error Если введён неверный пароль.
 * @throws std::runtime_error Если выбран неверный пункт меню.
 */
void editNote() {
    std::cout << "Введите ID заметки, которую хотите отредактировать: ";
    std::string id, choice;
    std::getline(std::cin, id);

    std::ifstream file(Path);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл заметок: " + Path);
    }

    std::string line, title, text, tags, time, last_time, password;
    bool found = false;

    while (std::getline(file, line)) {
        int pos = line.find(sep);

        if (line.substr(0, pos) == id) {
            int pos1 = line.find(sep, pos + 1);
            int pos2 = line.find(sep, pos1 + 1);
            int pos3 = line.find(sep, pos2 + 1);
            int pos4 = line.find(sep, pos3 + 1);
            int pos5 = line.find(sep, pos4 + 1);

            title = line.substr(pos + 1, pos1 - pos - 1);
            text = line.substr(pos1 + 1, pos2 - pos1 - 1);
            tags = line.substr(pos2 + 1, pos3 - pos2 - 1);
            time = line.substr(pos3 + 1, pos4 - pos3 - 1);
            last_time = line.substr(pos4 + 1, pos5 - pos4 - 1);
            password = line.substr(pos5 + 1);
            found = true;
            break;
        }
    }

    if (!found) {
        throw std::runtime_error("Заметка с ID = " + id + " не найдена.");
    }

    std::string input_password, new_password, encryption_password;
    if (!password.empty()) {
        std::cout << "Введите пароль для редактирования заметки: ";
        std::getline(std::cin, input_password);

        if (hash(input_password) != password) {
            throw std::runtime_error("Неверный пароль. Пожалуйста, попробуйте еще раз.");
        }

        text = crypt(text, input_password);
    }

    std::cout << "\n1 - Редактировать заголовок\n2 - Редактировать текст\n3 - Редактировать теги\n4 - Изменить "
                 "пароль\n\nВыберите пункт меню: ";
    std::getline(std::cin, choice);

    if (choice.length() != 1) {
        throw std::runtime_error("Выбран неверный пункт меню.");
    }

    switch (choice[0]) {
        case '1':
            std::cout << "\nТекущий заголовок: " << title << "\nВведите новый заголовок: ";
            std::getline(std::cin, title);
            std::cout << "\nЗаголовок успешно изменён!\n";
            break;
        case '2':
            std::cout << "\nТекущий текст заметки: " << text << "\nВведите новый текст: ";
            std::getline(std::cin, text);
            std::cout << "\nТекст успешно изменён!\n";
            break;
        case '3':
            std::cout << "\nТекущие теги: " << tags << "\nВведите новые теги: ";
            std::getline(std::cin, tags);
            std::cout << "\nТеги успешно изменены!\n";
            break;
        case '4':
            std::cout << "\nТекущий пароль: " << input_password
                      << "\nВведите новый пароль (если хотите убрать пароль, оставьте поле пустым): ";
            std::getline(std::cin, password);
            new_password = password;

            if (password.empty()) {
                password = "";
            } else {
                password = hash(password);
            }

            std::cout << "\nПароль успешно изменён!\n";
            break;
        default:
            throw std::runtime_error("Выбран неверный пункт меню.");
    }

    if (!new_password.empty()) {
        encryption_password = new_password;
    } else {
        encryption_password = input_password;
    }

    if (!password.empty()) {
        text = crypt(text, encryption_password);
    }

    file.close();
    file.open(Path);

    std::vector<std::string> lines;
    while (std::getline(file, line)) {
        if (line.substr(0, line.find(sep)) == id) {
            line = id + sep + title + sep + text + sep + tags + sep + time + sep + getTime() + sep + password;
        }
        lines.push_back(line);
    }

    file.close();

    std::ofstream new_file(Path);
    if (!new_file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл заметок для записи: " + Path);
    }

    for (std::string new_line : lines) {
        new_file << new_line << "\n";
    }
}

/**
 * @brief Удаляет заметку.
 *
 * Ищет заметку по ID и удаляет её из файла. Для защищённой заметки
 * требуется ввод пароля.
 *
 * @throws std::runtime_error Если заметка не найдена.
 * @throws std::runtime_error Если введён неверный пароль.
 */
void deleteNote() {
    std::string id, line, password;
    std::cout << "Введите ID заметки, которую хотите удалить: ";
    std::getline(std::cin, id);

    std::ifstream file(Path);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл заметок: " + Path);
    }

    std::vector<std::string> lines;
    bool found = false;

    while (std::getline(file, line)) {
        if (line.substr(0, line.find(sep)) == id) {
            found = true;
            password = line.substr(line.find_last_of(sep) + 1);

            if (!password.empty()) {
                std::string input_password;
                std::cout << "Введите пароль для удаления заметки: ";
                std::getline(std::cin, input_password);

                if (hash(input_password) != password) {
                    throw std::runtime_error("Неверный пароль. Пожалуйста, попробуйте еще раз.");
                }
            }

            continue;
        }

        lines.push_back(line);
    }

    file.close();

    if (!found) {
        throw std::runtime_error("Заметка с ID = " + id + " не найдена.");
    }

    std::ofstream new_file(Path);
    if (!new_file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл заметок для записи: " + Path);
    }

    for (std::string new_line : lines) {
        new_file << new_line << "\n";
    }

    std::cout << "\n\033[32mЗаметка успешно удалена!\033[0m\n";
}

/**
 * @brief Показывает все заметки.
 *
 * Считывает файл заметок и выводит каждую найденную заметку.
 */
void showAllNotes() {
    std::ifstream file(Path);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл заметок: " + Path);
    }

    std::string line;
    bool found = false;

    while (std::getline(file, line)) {
        found = true;
        printNote(line);
    }

    if (!found) {
        std::cout << "Вы пока не создали ни одной заметки.\n";
    } else {
        std::cout << "\n------------------------------------------------\n";
    }
}

/**
 * @brief Ищет заметки по ключевому слову.
 *
 * Выполняет поиск по ID, тегам, заголовку и другим данным,
 * сохранённым в строке заметки.
 */
void searchNote() {
    std::string keyword, line;
    std::cout << "Введите ID/Тег/Заголовок/Ключевое слово для поиска заметки: ";
    std::getline(std::cin, keyword);

    std::ifstream file(Path);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл заметок: " + Path);
    }

    bool found = false;

    while (std::getline(file, line)) {
        int pos1 = line.find(sep);
        int pos2 = line.find(sep, pos1 + 1);
        int pos3 = line.find(sep, pos2 + 1);
        int pos4 = line.find(sep, pos3 + 1);

        if (line.substr(0, pos4 + 1).find(keyword) != std::string::npos) {
            if (!found) {
                std::cout << "\nНайденные заметки по ключевому слову " << keyword << ":\n";
            }

            found = true;
            printNote(line);
        }
    }

    if (!found) {
        throw std::runtime_error("Не удалось найти заметку по ключевому слову " + keyword + ".");
    } else {
        std::cout << "\n------------------------------------------------\n";
    }
}