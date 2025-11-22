cmake_minimum_required(VERSION 3.20)

project(BookStore LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Вказуємо vcpkg як менеджер пакетів
if(DEFINED ENV{VCPKG_ROOT} AND NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
endif()

# Підключаємо необхідні бібліотеки
find_package(nlohmann_json CONFIG REQUIRED)
find_package(tinyxml2 CONFIG REQUIRED)

# Додаємо виконуваний файл
add_executable(bookstore
    src/main.cpp
    src/models/Book.cpp
    src/repositories/IBookRepository.cpp
    src/repositories/JsonBookRepository.cpp
    src/repositories/XmlBookRepository.cpp
)

# Посилання на бібліотеки
target_link_libraries(bookstore PRIVATE nlohmann_json::nlohmann_json tinyxml2::tinyxml2)

# Додаємо директорії з заголовками
target_include_directories(bookstore PRIVATE src)