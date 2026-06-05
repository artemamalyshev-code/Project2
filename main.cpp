#include <iostream>
#include <stdexcept>
#include <string>

#include "notes.hpp"

/**
 * @brief Точка входа в программу.
 *
 * Запрашивает у пользователя путь к файлу заметок и запускает главное меню программы.
 * Все ошибки, возникающие во время работы меню, обрабатываются через
 * механизм исключений.
 *
 * @return Код завершения программы.
 */
int main() {
    std::cout << "Введите путь к файлу заметок (оставьте пустым для использования ../notes.txt): ";
    std::getline(std::cin, Path);

    if (Path.empty()) {
        Path = "../notes.txt";
    }

    while (true) {
        try {
            printMenu();

            std::string user_choice;
            std::getline(std::cin, user_choice);

            if (user_choice.length() != 1) {
                throw std::runtime_error("Выбран неверный пункт меню.");
            }

            switch (user_choice[0]) {
                case '1':
                    addNewNote();
                    break;
                case '2':
                    editNote();
                    break;
                case '3':
                    deleteNote();
                    break;
                case '4':
                    showAllNotes();
                    break;
                case '5':
                    searchNote();
                    break;
                case '6':
                    return 0;
                default:
                    throw std::runtime_error("Выбран неверный пункт меню.");
            }
        } catch (const std::exception& error) {
            std::cout << "\033[31mОшибка: " << error.what() << "\033[0m\n";
        }
    }

    return 0;
}