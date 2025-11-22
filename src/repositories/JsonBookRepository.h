#pragma once
#include "IBookRepository.h"
#include <string>
#include <vector>

// Реалізація репозиторію для зберігання даних у форматі JSON
class JsonBookRepository : public IBookRepository {
private:
    std::string filename; // Назва файлу для зберігання даних

public:
    // Конструктор приймає шлях до файлу JSON
    explicit JsonBookRepository(const std::string& filename);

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
    // Завантажити книги з JSON файлу
    std::vector<Book> loadFromFile();

    // Зберегти книги у JSON файл
    void saveToFile(const std::vector<Book>& books);
};