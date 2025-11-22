#pragma once
#include <string>

// Сутність Book - представляє книгу з основними властивостями
class Book {
public:
    int id;
    std::string title;
    std::string author;
    std::string isbn;
    int year;

    // Конструктор за замовчуванням
    Book() : id(0), year(0) {}

    // Конструктор з параметрами
    Book(int id, const std::string& title, const std::string& author, 
         const std::string& isbn, int year) 
        : id(id), title(title), author(author), isbn(isbn), year(year) {}
};