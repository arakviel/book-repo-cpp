#include "repositories/JsonBookRepository.h"
#include "repositories/XmlBookRepository.h"
#include "models/Book.h"
#include <iostream>
#include <memory>
#include <vector>

// Функція для демонстрації поліморфізму - працює з будь-яким репозиторієм
void demonstrateRepositoryOperations(IBookRepository& repo, const std::string& repoType) {
    std::cout << "\n--- Тестуємо " << repoType << " репозиторій ---" << std::endl;
    
    // Створюємо тестові книги
    Book book1(1, "Пригоди Гаррі Поттера", "Дж. К. Роулінг", "978-0439708180", 197);
    Book book2(2, "Володар перснів", "Дж. Р. Р. Толкін", "978-0544003415", 1954);
    Book book3(3, "1984", "Джордж Орвелл", "978-0451524935", 1949);

    // Додаємо книги
    repo.create(book1);
    repo.create(book2);
    repo.create(book3);
    
    std::cout << "Додано 3 книги до " << repoType << " репозиторію" << std::endl;

    // Отримуємо всі книги
    auto books = repo.findAll();
    std::cout << "Знайдено " << books.size() << " книг у " << repoType << " репозиторії:" << std::endl;
    for (const auto& book : books) {
        std::cout << "  ID: " << book.id << ", Назва: " << book.title << ", Автор: " << book.author << std::endl;
    }

    // Знаходимо книгу за ID
    auto foundBook = repo.findById(2);
    if (foundBook) {
        std::cout << "Знайдено книгу за ID 2: " << foundBook->title << std::endl;
    } else {
        std::cout << "Книгу з ID 2 не знайдено" << std::endl;
    }

    // Оновлюємо книгу
    Book updatedBook(2, "Володар перснів: Повернення короля", "Дж. Р. Р. Толкін", "978-0544003415", 1955);
    repo.update(updatedBook);
    std::cout << "Оновлено книгу з ID 2" << std::endl;

    // Перевіряємо оновлену книгу
    foundBook = repo.findById(2);
    if (foundBook) {
        std::cout << "Оновлена книга: " << foundBook->title << " (" << foundBook->year << ")" << std::endl;
    }

    // Видаляємо книгу
    repo.remove(3);
    std::cout << "Видалено книгу з ID 3" << std::endl;

    // Перевіряємо кількість книг після видалення
    books = repo.findAll();
    std::cout << "Після видалення залишилося " << books.size() << " книг у " << repoType << " репозиторії" << std::endl;
}

// Функція для демонстрації поліморфізму з використанням вказівників
void demonstratePolymorphism(std::vector<IBookRepository*>& repositories) {
    std::cout << "\n--- Демонстрація поліморфізму з використанням вектору вказівників ---" << std::endl;
    
    for (size_t i = 0; i < repositories.size(); ++i) {
        std::cout << "\nПрацюємо з репозиторієм #" << (i + 1) << std::endl;
        
        // Додаємо нову книгу через інтерфейс
        Book newBook(static_cast<int>(i + 10), "Поліморфна книга " + std::to_string(i + 1), 
                     "Автор " + std::to_string(i + 1), "ISBN" + std::to_string(i + 1), 2023 + static_cast<int>(i));
        repositories[i]->create(newBook);
        
        // Отримуємо всі книги
        auto allBooks = repositories[i]->findAll();
        std::cout << "Тепер у репозиторії " << allBooks.size() << " книг(и)" << std::endl;
    }
}

int main() {
    std::cout << "=== Демонстрація поліморфізму в репозиторіях книг ===" << std::endl;

    // Створюємо репозиторії для роботи з JSON та XML
    JsonBookRepository jsonRepo("books.json");
    XmlBookRepository xmlRepo("books.xml");

    // Демонструємо роботу з кожним репозиторієм через поліморфну функцію
    demonstrateRepositoryOperations(jsonRepo, "JSON");
    demonstrateRepositoryOperations(xmlRepo, "XML");

    // Демонстрація поліморфізму: використання вектору вказівників на інтерфейс
    std::cout << "\n--- Демонстрація використання інтерфейсу ---" << std::endl;
    
    // Можемо використовувати інтерфейс для роботи з будь-яким репозиторієм
    IBookRepository* repo = &jsonRepo; // або &xmlRepo
    std::cout << "Використовуємо інтерфейс для роботи з JSON репозиторієм" << std::endl;
    
    Book book4(4, "Дюна", "Френк Герберт", "978-0441172719", 1965);
    repo->create(book4);
    
    auto allBooks = repo->findAll();
    std::cout << "Тепер у репозиторії " << allBooks.size() << " книг(и)" << std::endl;

    // Демонстрація поліморфізму з вектором репозиторій
    /*std::vector<IBookRepository*> repositories = {&jsonRepo, &xmlRepo};
    demonstratePolymorphism(repositories);

    // Також можемо використовувати поліморфізм зі спільними вказівниками
    std::cout << "\n--- Демонстрація поліморфізму зі спільними вказівниками ---" << std::endl;
    
    std::vector<std::shared_ptr<IBookRepository>> sharedRepos;
    sharedRepos.push_back(std::make_shared<JsonBookRepository>("shared_books.json"));
    sharedRepos.push_back(std::make_shared<XmlBookRepository>("shared_books.xml"));
    
    for (size_t i = 0; i < sharedRepos.size(); ++i) {
        Book sharedBook(static_cast<int>(i + 20), "Спільна книга " + std::to_string(i + 1), 
                        "Спільний автор " + std::to_string(i + 1), 
                        "SHARED" + std::to_string(i + 1), 2020 + static_cast<int>(i));
        sharedRepos[i]->create(sharedBook);
        
        auto sharedBooks = sharedRepos[i]->findAll();
        std::cout << "У спільному репозиторії #" << (i + 1) << " тепер " << sharedBooks.size() << " книг(и)" << std::endl;
    }

    std::cout << "\n=== Демонстрацію поліморфізму завершено ===" << std::endl;*/
    
    return 0;
}