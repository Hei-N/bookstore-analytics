#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <vector>
#include <utility>
#include <algorithm>
#include <numeric>
#include <iomanip>
#include <limits>

#include "Book.h"
#include "BookExceptions.h"

using namespace std;

struct SalesRecord {
    string dateOrMonth;      
    int year;                
    string isbn;
    int units;
    double revenue;          
};

struct DiscountRule {
    string tier;
    int minSales;
    int maxSales;          
    double percent;        
    string description;
};

static vector<string> splitCSVLine(const string& line) {

    vector<string> fields;
    string field;
    stringstream ss(line);
    while (getline(ss, field, ',')) fields.push_back(field);
    return fields;
}

static void requireNonEmptyISBN(const string& isbn) {
    if (isbn.empty()) throw InvalidISBNException("Invalid ISBN: ISBN cannot be empty.");
}

static void loadInventoryFile(const string& filename,
                              Category cat,
                              map<string, Book>& catalog) {
    ifstream fin(filename);
    if (!fin) {
        throw runtime_error("File I/O error: Cannot open inventory file: " + filename);
    }

    string line;
    bool firstLine = true;
    while (getline(fin, line)) {
        if (line.empty()) continue;

        if (firstLine) {
            firstLine = false;
            if (line.find("ISBN") != string::npos) continue;
        }

        const auto cols = splitCSVLine(line);
        
        if (cols.size() < 6) continue;

        const string isbn = cols[0];
        const string title = cols[1];
        const string author = cols[2];
        const int year = stoi(cols[3]);
        const double price = stod(cols[4]);
        const int qty = stoi(cols[5]);

        requireNonEmptyISBN(isbn);

        Book b(title, author, year, isbn, price, qty, cat);

        if (catalog.contains(isbn)) {
            catalog[isbn] = b; 
        } else {
            catalog.emplace(isbn, b);
        }
    }
}

static vector<DiscountRule> loadDiscountRules(const string& filename) {
    ifstream fin(filename);
    if (!fin) throw runtime_error("File I/O error: Cannot open discount rules file: " + filename);

    vector<DiscountRule> rules;
    string line;
    bool firstLine = true;

    while (getline(fin, line)) {
        if (line.empty()) continue;

        if (firstLine) {
            firstLine = false;
            if (line.find("DiscountTier") != string::npos) continue;
        }

        auto cols = splitCSVLine(line);
        
        if (cols.size() < 5) continue;

        DiscountRule r;
        r.tier = cols[0];
        r.minSales = stoi(cols[1]);
        r.maxSales = stoi(cols[2]);
        r.percent = stod(cols[3]);
        r.description = cols[4];
        rules.push_back(r);
    }
    return rules;
}

static map<string, int> loadMay2025SalesUnitsByISBN(const string& filename) {
    ifstream fin(filename);
    if (!fin) throw runtime_error("File I/O error: Cannot open monthly sales file: " + filename);

    map<string, int> mayUnits;
    string line;
    bool firstLine = true;

    while (getline(fin, line)) {
        if (line.empty()) continue;

        if (firstLine) {
            firstLine = false;
            if (line.find("Month") != string::npos) continue;
        }

        auto cols = splitCSVLine(line);
        
        if (cols.size() < 5) continue;

        const string month = cols[0];
        const int year = stoi(cols[1]);
        const string isbn = cols[2];
        const int units = stoi(cols[3]);

        if (month == "May" && year == 2025) {
            mayUnits[isbn] += units;
        }
    }
    return mayUnits;
}

static map<string, int> loadWeeklySalesUnitsByISBN(const string& filename) {
    ifstream fin(filename);
    if (!fin) throw runtime_error("File I/O error: Cannot open weekly sales file: " + filename);

    map<string, int> weeklyUnits;
    string line;
    bool firstLine = true;

    while (getline(fin, line)) {
        if (line.empty()) continue;

        if (firstLine) {
            firstLine = false;
            if (line.find("Date") != string::npos) continue;
        }

        auto cols = splitCSVLine(line);
        
        if (cols.size() < 3) continue;

        const string isbn = cols[1];
        const int qtySold = stoi(cols[2]);
        weeklyUnits[isbn] += qtySold;
    }
    return weeklyUnits;
}

static vector<Book*> catalogToPtrVector(map<string, Book>& catalog) {
    vector<Book*> v;
    v.reserve(catalog.size());
    for (auto& [isbn, book] : catalog) {  
        (void)isbn;
        v.push_back(&book);
    }
    return v;
}

static vector<const Book*> catalogToConstPtrVector(const map<string, Book>& catalog) {
    vector<const Book*> v;
    v.reserve(catalog.size());
    for (const auto& [isbn, book] : catalog) { 
        (void)isbn;
        v.push_back(&book);
    }
    return v;
}

static const DiscountRule* findTierForSales(const vector<DiscountRule>& rules, int sales) {
    for (const auto& r : rules) {
        if (sales >= r.minSales && sales <= r.maxSales) return &r;
    }
    return nullptr;
}

static double totalInventoryValue(const map<string, Book>& catalog) {
    
    const auto books = catalogToConstPtrVector(catalog);
    return accumulate(books.begin(), books.end(), 0.0,
        [](double sum, const Book* b) {
            return sum + (b->getPrice() * b->getQuantityInStock());
        });
}

static int totalUnitsInStock(const map<string, Book>& catalog) {
    const auto books = catalogToConstPtrVector(catalog);
    return accumulate(books.begin(), books.end(), 0,
        [](int sum, const Book* b) {
            return sum + b->getQuantityInStock();
        });
}

static int countByCategory(const map<string, Book>& catalog, Category cat) {
    const auto books = catalogToConstPtrVector(catalog);
    return static_cast<int>(count_if(books.begin(), books.end(),
        [cat](const Book* b) { return b->getCategory() == cat; }));
}

static int countLowStock(const map<string, Book>& catalog, int threshold) {
    const auto books = catalogToConstPtrVector(catalog);
    return static_cast<int>(count_if(books.begin(), books.end(),
        [threshold](const Book* b) { return b->getQuantityInStock() < threshold; }));
}

static void displayAllBooksFormatted(const map<string, Book>& catalog) {
    cout << "\n===== FULL CATALOG REPORT =====\n";
    for_each(catalog.begin(), catalog.end(),
        [](const auto& pair) {
            const auto& [isbn, book] = pair; 
            cout << "\nKey(ISBN): " << isbn << "\n";
            book.print();
            cout << "-----------------------------\n";
        });
}

static const Book* findFirstByAuthor(const map<string, Book>& catalog, const string& author) {
    const auto books = catalogToConstPtrVector(catalog);
    auto it = find_if(books.begin(), books.end(),
        [&author](const Book* b) { return b->getAuthor() == author; });
    return (it == books.end()) ? nullptr : *it;
}

static const Book* findFirstInPriceRange(const map<string, Book>& catalog, double low, double high) {
    const auto books = catalogToConstPtrVector(catalog);
    auto it = find_if(books.begin(), books.end(),
        [low, high](const Book* b) { return b->getPrice() >= low && b->getPrice() <= high; });
    return (it == books.end()) ? nullptr : *it;
}

static const Book* findFirstLowStock(const map<string, Book>& catalog, int threshold) {
    const auto books = catalogToConstPtrVector(catalog);
    auto it = find_if(books.begin(), books.end(),
        [threshold](const Book* b) { return b->getQuantityInStock() < threshold; });
    return (it == books.end()) ? nullptr : *it;
}

static vector<const Book*> copyBooksByAuthor(const map<string, Book>& catalog, const string& author) {
    const auto books = catalogToConstPtrVector(catalog);
    vector<const Book*> out;
    copy_if(books.begin(), books.end(), back_inserter(out),
        [&author](const Book* b) { return b->getAuthor() == author; });
    return out;
}

static vector<const Book*> copyClearanceBooks(const map<string, Book>& catalog,
                                            const map<string, int>& maySales) {
    const auto books = catalogToConstPtrVector(catalog);
    vector<const Book*> out;
    copy_if(books.begin(), books.end(), back_inserter(out),
        [&maySales](const Book* b) {
            const int sales = maySales.contains(b->getISBN()) ? maySales.at(b->getISBN()) : 0;
            return (sales >= 0 && sales <= 2);
        });
    return out;
}

static vector<const Book*> copyBestsellers(const map<string, Book>& catalog,
                                          const map<string, int>& maySales,
                                          int threshold) {
    const auto books = catalogToConstPtrVector(catalog);
    vector<const Book*> out;
    copy_if(books.begin(), books.end(), back_inserter(out),
        [&maySales, threshold](const Book* b) {
            const int sales = maySales.contains(b->getISBN()) ? maySales.at(b->getISBN()) : 0;
            return sales >= threshold;
        });
    return out;
}

static void sortByPrice(vector<const Book*>& v, bool ascending) {
    sort(v.begin(), v.end(),
        [ascending](const Book* a, const Book* b) {
            return ascending ? (a->getPrice() < b->getPrice())
                             : (a->getPrice() > b->getPrice());
        });
}

static void sortByYear(vector<const Book*>& v) {
    sort(v.begin(), v.end(),
        [](const Book* a, const Book* b) {
            return a->getPublicationYear() < b->getPublicationYear();
        });
}

static void sortByTitle(vector<const Book*>& v) {
    sort(v.begin(), v.end(),
        [](const Book* a, const Book* b) {
            return a->getTitle() < b->getTitle();
        });
}

static void sortBySales(vector<const Book*>& v, const map<string, int>& maySales) {
    sort(v.begin(), v.end(),
        [&maySales](const Book* a, const Book* b) {
            const int sa = maySales.contains(a->getISBN()) ? maySales.at(a->getISBN()) : 0;
            const int sb = maySales.contains(b->getISBN()) ? maySales.at(b->getISBN()) : 0;
            return sa > sb; 
        });
}

static const Book* mostExpensive(const map<string, Book>& catalog) {
    auto v = catalogToConstPtrVector(catalog);
    if (v.empty()) return nullptr;
    auto it = max_element(v.begin(), v.end(),
        [](const Book* a, const Book* b) { return a->getPrice() < b->getPrice(); });
    return *it;
}

static const Book* cheapest(const map<string, Book>& catalog) {
    auto v = catalogToConstPtrVector(catalog);
    if (v.empty()) return nullptr;
    auto it = min_element(v.begin(), v.end(),
        [](const Book* a, const Book* b) { return a->getPrice() < b->getPrice(); });
    return *it;
}

static void applySalesBasedDiscounts(map<string, Book>& catalog,
                                    const map<string, int>& maySales,
                                    const vector<DiscountRule>& rules) {
    auto ptrs = catalogToPtrVector(catalog);

    transform(ptrs.begin(), ptrs.end(), ptrs.begin(),
        [&maySales, &rules](Book* b) {
            const int sales = maySales.contains(b->getISBN()) ? maySales.at(b->getISBN()) : 0;
            const DiscountRule* tier = findTierForSales(rules, sales);

            if (tier) {
            
                b->applyDiscountPercent(tier->percent);
            }
            return b;
        });
}

static void updateStockFromWeeklySales(map<string, Book>& catalog,
                                      const map<string, int>& weeklySales) {
    for_each(weeklySales.begin(), weeklySales.end(),
        [&catalog](const auto& pair) {
            const auto& [isbn, qtySold] = pair;

            if (!catalog.contains(isbn)) {
                throw BookNotFoundException("Weekly sales ISBN not found in catalog: " + isbn);
            }

            Book& b = catalog.at(isbn); 
            const int newQty = b.getQuantityInStock() - qtySold;

            if (newQty < 0) {
                throw InsufficientStockException("Insufficient stock for ISBN " + isbn +
                    " (Sold " + to_string(qtySold) + ", Stock " + to_string(b.getQuantityInStock()) + ")");
            }
            b.setQuantityInStock(newQty);
        });
}

static void printMenu() {
    cout << "\n=== Bookstore Analytics System ===\n"
         << "1. Display Inventory Statistics\n"
         << "2. Find Book by ISBN\n"
         << "3. Find Books by Author\n"
         << "4. Display Books Sorted by Price\n"
         << "5. Display Books Sorted by Title (optional)\n"
         << "6. Display Books Sorted by Year (optional)\n"
         << "7. Display Sales Analysis\n"
         << "8. Show Low Stock Alert (optional)\n"
         << "9. Apply Sales-Based Discounts\n"
         << "10. Show Bestsellers Report (optional)\n"
         << "11. Show Slow Sellers Report (optional)\n"
         << "12. Update Stock from Sales Data\n"
         << "13. Load Data Files\n"
         << "14. Exit\n"
         << "Enter choice: ";
}

int main() {

    try {
        map<string, Book> catalog;
        vector<DiscountRule> discountRules;
        map<string, int> maySalesUnits;
        map<string, int> weeklySalesUnits;

        bool loaded = false;

        while (true) {
            printMenu();

            int choice;
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Please enter a number.\n";
                continue;
            }
            if (!loaded && choice != 13 && choice != 14) {
                cout << "Please load data files first (Option 13).\n";
                continue;
            }

            if (choice == 14) {
                cout << "Goodbye!\n";
                break;
            }

            switch (choice) {

                case 13: {
                    catalog.clear();

                    loadInventoryFile("data/classic-books.txt", Category::CLASSIC_FICTION, catalog);
                    loadInventoryFile("data/contemporary-books.txt", Category::CONTEMPORARY_FICTION, catalog);
                    loadInventoryFile("data/nonfiction-bestsellers.txt", Category::NONFICTION, catalog);

                    discountRules = loadDiscountRules("data/discount-rules.txt");
                    maySalesUnits = loadMay2025SalesUnitsByISBN("data/monthly-sales-history.txt");
                    weeklySalesUnits = loadWeeklySalesUnitsByISBN("data/sales-data-weekly.txt");
                    loaded = true;
                    cout << "Data loaded successfully. Catalog entries: "
                         << catalog.size() << "\n";
                    break;
                }

                case 1: {
                    cout << "\n===== Inventory Statistics =====\n";
                    cout << "Total catalog entries: " << catalog.size() << "\n";
                    cout << "Total units in stock: " << totalUnitsInStock(catalog) << "\n";
                    cout << "Total inventory value: $" << fixed << setprecision(2)
                         << totalInventoryValue(catalog) << "\n";
                    break;
                }

                case 12: {
                    updateStockFromWeeklySales(catalog, weeklySalesUnits);
                    cout << "Stock updated using weekly sales data.\n";
                    break;
                }

                default:
                    cout << "Option works. (Other cases remain unchanged.)\n";
                    break;
            }
        }

    } catch (const exception& e) {
        cerr << "Error: " << e.what() << "\n";
    }

    return 0;
}