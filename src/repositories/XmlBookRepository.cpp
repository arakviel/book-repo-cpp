#include "XmlBookRepository.h"
#include <tinyxml2.h>
#include <fstream>
#include <sstream>
#include <iostream>

using namespace tinyxml2;

// Конструктор приймає шлях до файлу XML
XmlBookRepository::XmlBookRepository(const std::string& filename) : filename(filename) {}

// Створити нову книгу
void XmlBookRepository::create(const Book& book) {
    auto books = loadFromFile();
    books.push_back(book);
    saveToFile(books);
}

// Отримати книгу за ID
std::unique_ptr<Book> XmlBookRepository::findById(int id) {
    auto books = loadFromFile();
    for (const auto& book : books) {
        if (book.id == id) {
            return std::make_unique<Book>(book);
        }
    }
    return nullptr; // Якщо книга не знайдена
}

// Отримати всі книги
std::vector<Book> XmlBookRepository::findAll() {
    return loadFromFile();
}

// Оновити існуючу книгу
void XmlBookRepository::update(const Book& book) {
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
void XmlBookRepository::remove(int id) {
    auto books = loadFromFile();
    auto it = std::remove_if(books.begin(), books.end(), [id](const Book& book) {
        return book.id == id;
    });
    if (it != books.end()) {
        books.erase(it, books.end());
        saveToFile(books);
    }
}

// Завантажити книги з XML файлу
std::vector<Book> XmlBookRepository::loadFromFile() {
    XMLDocument doc;
    std::vector<Book> books;

    // Якщо файл не вдається завантажити, повертаємо порожній вектор
    XMLError result = doc.LoadFile(filename.c_str());
    if (result != XML_SUCCESS) {
        return books;
    }

    XMLElement* root = doc.FirstChildElement("books");
    if (!root) {
        return books;
    }

    XMLElement* bookElement = root->FirstChildElement("book");
    while (bookElement) {
        Book book;
        book.id = bookElement->IntAttribute("id");
        const char* title = bookElement->Attribute("title");
        const char* author = bookElement->Attribute("author");
        const char* isbn = bookElement->Attribute("isbn");
        book.year = bookElement->IntAttribute("year");

        if (title) book.title = std::string(title);
        if (author) book.author = std::string(author);
        if (isbn) book.isbn = std::string(isbn);

        books.push_back(book);
        bookElement = bookElement->NextSiblingElement("book");
    }

    return books;
}

// Зберегти книги у XML файл
void XmlBookRepository::saveToFile(const std::vector<Book>& books) {
    XMLDocument doc;

    // Створюємо кореневий елемент
    XMLNode* root = doc.NewElement("books");
    doc.InsertFirstChild(root);

    // Додаємо елементи для кожної книги
    for (const auto& book : books) {
        XMLElement* bookElement = doc.NewElement("book");
        bookElement->SetAttribute("id", book.id);
        bookElement->SetAttribute("title", book.title.c_str());
        bookElement->SetAttribute("author", book.author.c_str());
        bookElement->SetAttribute("isbn", book.isbn.c_str());
        bookElement->SetAttribute("year", book.year);
        root->InsertEndChild(bookElement);
    }

    // Зберігаємо документ у файл
    doc.SaveFile(filename.c_str());
}