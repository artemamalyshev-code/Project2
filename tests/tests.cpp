#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <string>

#include "../doctest/doctest.h"
#include "../notes.hpp"

TEST_CASE("hash: одинаковые пароли дают одинаковый хеш") {
    CHECK(hash("password123") == hash("password123"));
}

TEST_CASE("hash: разные пароли дают разные хеши") {
    CHECK(hash("password123") != hash("anotherPassword"));
}

TEST_CASE("crypt: текст шифруется и расшифровывается тем же ключом") {
    std::string text = "Hello notes manager";
    std::string key = "secret";

    std::string encrypted = crypt(text, key);
    std::string decrypted = crypt(encrypted, key);

    CHECK(decrypted == text);
}

TEST_CASE("crypt: зашифрованный текст отличается от исходного") {
    std::string text = "Hello notes manager";
    std::string key = "secret";

    std::string encrypted = crypt(text, key);

    CHECK(encrypted != text);
}

TEST_CASE("NewNoteId: для пустого файла возвращает 1") {
    Path = "emptynotes.txt";

    {
        std::ofstream file(Path);
        REQUIRE(file.is_open());
    }

    CHECK(NewNoteId() == 1);

    std::remove(Path.c_str());
}

TEST_CASE("NewNoteId: для файла с заметками возвращает следующий ID") {
    Path = "noteswithdata.txt";

    {
        std::ofstream file(Path);
        REQUIRE(file.is_open());

        file << "1`title1`text1`#tag`2026-01-01 10:00:00`2026-01-01 10:00:00`\n";
        file << "2`title2`text2`#tag`2026-01-01 10:00:00`2026-01-01 10:00:00`\n";
        file << "3`title3`text3`#tag`2026-01-01 10:00:00`2026-01-01 10:00:00`\n";
    }

    CHECK(NewNoteId() == 4);

    std::remove(Path.c_str());
}

TEST_CASE("NewNoteId: несуществующий файл вызывает исключение") {
    Path = "sfdsdf.txt";

    std::remove(Path.c_str());

    CHECK_THROWS_AS(NewNoteId(), std::runtime_error);
}