#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <iostream>
#include <iomanip>

enum class Category {
    CLASSIC_FICTION,
    CONTEMPORARY_FICTION,
    NONFICTION
};

class Book {
private:
    std::string title;
    std::string author;
    int publicationYear;              
    std::string isbn;                 
    double price;                     
    double originalPrice;             
    int quantityInStock;
    Category category;

public:
    
    Book();
    Book(const std::string& title,
         const std::string& author,
         int publicationYear,
         const std::string& isbn,
         double price,
         int quantityInStock,
         Category category);

    const std::string& getTitle() const;
    const std::string& getAuthor() const;
    int getPublicationYear() const;
    const std::string& getISBN() const;
    double getPrice() const;
    double getOriginalPrice() const;
    int getQuantityInStock() const;
    Category getCategory() const;

    void setQuantityInStock(int newQty);
    void setPrice(double newPrice);

    void rememberOriginalPrice();             
    void applyDiscountPercent(double pct);    

    void print() const;
};

#endif
