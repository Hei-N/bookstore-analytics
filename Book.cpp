#include "Book.h"

Book::Book()
    : title(""),
      author(""),
      publicationYear(0),
      isbn(""),
      price(0.0),
      originalPrice(-1.0), 
      quantityInStock(0),
      category(Category::NONFICTION) {}

// Full constructor
Book::Book(const std::string& title,
           const std::string& author,
           int publicationYear,
           const std::string& isbn,
           double price,
           int quantityInStock,
           Category category)
    : title(title),
      author(author),
      publicationYear(publicationYear),
      isbn(isbn),
      price(price),
      originalPrice(price),
      quantityInStock(quantityInStock),
      category(category) {}

// Getters
const std::string& Book::getTitle() const { return title; }
const std::string& Book::getAuthor() const { return author; }
int Book::getPublicationYear() const { return publicationYear; }
const std::string& Book::getISBN() const { return isbn; }
double Book::getPrice() const { return price; }
double Book::getOriginalPrice() const { return originalPrice; }
int Book::getQuantityInStock() const { return quantityInStock; }
Category Book::getCategory() const { return category; }

// Mutators
void Book::setQuantityInStock(int newQty) { quantityInStock = newQty; }
void Book::setPrice(double newPrice) { price = newPrice; }

// Discount helpers
void Book::rememberOriginalPrice() {
    if (originalPrice < 0.0) {
        originalPrice = price;
    }
}

void Book::applyDiscountPercent(double pct) {
    rememberOriginalPrice();
    const double factor = (100.0 - pct) / 100.0;
    price = originalPrice * factor;
}

// Print
void Book::print() const {
    auto catToStr = [](Category c) -> std::string {
        switch (c) {
            case Category::CLASSIC_FICTION: return "Classic Fiction";
            case Category::CONTEMPORARY_FICTION: return "Contemporary Fiction";
            case Category::NONFICTION: return "Nonfiction";
        }
        return "Unknown";
    };

    std::cout << std::left
              << "Title: " << title << "\n"
              << "Author: " << author << "\n"
              << "Year: " << publicationYear << "\n"
              << "ISBN: " << isbn << "\n"
              << "Category: " << catToStr(category) << "\n"
              << "Price: $" << std::fixed << std::setprecision(2) << price
              << " (Original: $" << std::fixed << std::setprecision(2) << originalPrice << ")\n"
              << "Stock: " << quantityInStock << "\n";
}
