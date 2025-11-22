#pragma once
#include "../models/Book.h"
#include <vector>
#include <memory>

// Інтерфейс репозиторію для роботи з книгами
// Визначає основні операції CRUD (Create, Read, Update, Delete)
class IBookRepository {
public:
    virtual ~IBookRepository() = default;

    // Створити нову книгу
    virtual void create(const Book& book) = 0;

    // Отримати книгу за ID
    virtual std::unique_ptr<Book> findById(int id) = 0;

    // Отримати всі книги
    virtual std::vector<Book> findAll() = 0;

    // Оновити існуючу книгу
    virtual void update(const Book& book) = 0;

    // Видалити книгу за ID
    virtual void remove(int id) = 0;
};