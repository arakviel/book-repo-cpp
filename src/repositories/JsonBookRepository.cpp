#include "JsonBookRepository.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>

// Конструктор приймає шлях до файлу JSON
JsonBookRepository::JsonBookRepository(const std::string& filename) : filename(filename) {}

// Створити нову книгу
void JsonBookRepository::create(const Book& book) {
    auto books = loadFromFile();
    books.push_back(book);
    saveToFile(books);
}

// Отримати книгу за ID
std::unique_ptr<Book> JsonBookRepository::findById(int id) {
    auto books = loadFromFile();
    for (const auto& book : books) {
        if (book.id == id) {
            return std::make_unique<Book>(book);
        }
    }
    return nullptr; // Якщо книга не знайдена
}

// Отримати всі книги
std::vector<Book> JsonBookRepository::findAll() {
    return loadFromFile();
}

// Оновити існуючу книгу
void JsonBookRepository::update(const Book& book) {
    auto books = loadFromFile();
    for (auto& existingBook : books) {
        if (existingBook.id == book.id) {
            existingBook = book;
            saveToFile(books);
            return;
        }
    }
}

// Видалити книгу за ID
void JsonBookRepository::remove(int id) {
    auto books = loadFromFile();
    auto it = std::remove_if(books.begin(), books.end(), [id](const Book& book) {
        return book.id == id;
    });
    if (it != books.end()) {
        books.erase(it, books.end());
        saveToFile(books);
    }
}

// Завантажити книги з JSON файлу
std::vector<Book> JsonBookRepository::loadFromFile() {
    std::ifstream file(filename);
    std::vector<Book> books;

    // Якщо файл не існує, повертаємо порожній вектор
    if (!file.is_open()) {
        return books;
    }

    nlohmann::json j;
    file >> j;
    file.close();

    // Перетворюємо JSON у вектор об'єктів Book
    if (j.is_array()) {
        for (const auto& item : j) {
            Book book;
            book.id = item["id"];
            book.title = item["title"];
            book.author = item["author"];
            book.isbn = item["isbn"];
            book.year = item["year"];
            books.push_back(book);
        }
    }

    return books;
}

// Зберегти книги у JSON файл
void JsonBookRepository::saveToFile(const std::vector<Book>& books) {
    nlohmann::json j = nlohmann::json::array();

    // Перетворюємо вектор об'єктів Book у JSON
    for (const auto& book : books) {
        nlohmann::json bookJson;
        bookJson["id"] = book.id;
        bookJson["title"] = book.title;
        bookJson["author"] = book.author;
        bookJson["isbn"] = book.isbn;
        bookJson["year"] = book.year;
        j.push_back(bookJson);
    }

    std::ofstream file(filename);
    file << j.dump(4); // Форматуємо JSON з відступами для зручності читання
    file.close();
}