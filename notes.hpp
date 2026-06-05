#ifndef NOTES_HPP
#define NOTES_HPP

#include <string>

/**
 * @brief Символ-разделитель полей заметки в файле.
 */
extern char sep;

/**
 * @brief Флаг первого вывода меню.
 */
extern bool first;

/**
 * @brief Путь к файлу заметок.
 *
 * Задаётся пользователем при запуске программы.
 */
extern std::string Path;

/**
 * @brief Выводит главное меню программы.
 */
void printMenu();

/**
 * @brief Генерирует новый ID для заметки.
 *
 * Считывает последний ID из файла заметок и возвращает следующий.
 *
 * @return Новый ID заметки.
 * @throws std::runtime_error Если файл заметок не удалось открыть.
 */
int NewNoteId();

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
std::string crypt(std::string text, std::string key);

/**
 * @brief Вычисляет хеш пароля.
 *
 * @param password Исходный пароль.
 * @return Хеш пароля в виде строки.
 */
std::string hash(std::string password);

/**
 * @brief Возвращает текущую дату и время.
 *
 * @return Дата и время в формате YYYY-MM-DD HH:MM:SS.
 */
std::string getTime();

/**
 * @brief Выводит одну заметку на экран.
 *
 * Если заметка защищена паролем, запрашивает пароль перед выводом.
 *
 * @param line Строка с данными заметки из файла.
 * @throws std::runtime_error Если введён неверный пароль.
 */
void printNote(std::string line);

/**
 * @brief Добавляет новую заметку.
 *
 * Запрашивает у пользователя заголовок, текст, теги и пароль,
 * затем сохраняет заметку в файл.
 *
 * @throws std::runtime_error Если файл заметок не удалось открыть.
 */
void addNewNote();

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
void editNote();

/**
 * @brief Удаляет заметку.
 *
 * Ищет заметку по ID и удаляет её из файла.
 *
 * @throws std::runtime_error Если заметка не найдена.
 * @throws std::runtime_error Если введён неверный пароль.
 */
void deleteNote();

/**
 * @brief Показывает все заметки.
 *
 * Считывает файл заметок и выводит каждую найденную заметку.
 *
 * @throws std::runtime_error Если файл заметок не удалось открыть.
 */
void showAllNotes();

/**
 * @brief Ищет заметки по ключевому слову.
 *
 * Поиск выполняется по ID, тегам, заголовку и тексту заметки.
 *
 * @throws std::runtime_error Если заметки по ключевому слову не найдены.
 */
void searchNote();

#endif