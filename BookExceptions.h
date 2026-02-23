#ifndef BOOK_EXCEPTIONS_H
#define BOOK_EXCEPTIONS_H

#include <stdexcept>
#include <string>

class BookNotFoundException : public std::runtime_error {
public:
    explicit BookNotFoundException(const std::string& msg)
        : std::runtime_error(msg) {}
};

class InvalidISBNException : public std::invalid_argument {
public:
    explicit InvalidISBNException(const std::string& msg)
        : std::invalid_argument(msg) {}
};

class InsufficientStockException : public std::runtime_error {
public:
    explicit InsufficientStockException(const std::string& msg)
        : std::runtime_error(msg) {}
};

#endif
