#pragma once
#include "IBookRepository.h"
#include <string>
#include <vector>

// Реалізація репозиторію для зберігання даних у форматі XML
class XmlBookRepository : public IBookRepository {
private:
    std::string filename; // Назва файлу для зберігання даних

public:
    // Конструктор приймає шлях до файлу XML
    explicit XmlBookRepository(const std::string& filename);

    // Створити нову книгу
    void create(const Book& book) override;

    // Отримати книгу за ID
    std::unique_ptr<Book> findById(int id) override;

    // Отримати всі книги
    std::vector<Book> findAll() override;

    // Оновити існуючу книгу
    void update(const Book& book) override;

    // Видалити книгу за ID
    void remove(int id) override;

private:
    // Завантажити книги з XML файлу
    std::vector<Book> loadFromFile();

    // Зберегти книги у XML файл
    void saveToFile(const std::vector<Book>& books);
};