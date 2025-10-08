#include <iostream>
#include <string>
#include <fstream>
#include <vector>

using namespace std;

// Клас, що представляє книгу в бібліотеці
class Book {
public:
    string title;
    string author;
    int year;

    Book();
    Book(string t, string a, int y);

    void display();
    void display(bool detailed);
    void borrowBook();
    void returnBook();
    void saveToFile(const string& filename);
    void loadFromFile(const string& filename);

    Book getCopy();

private:
    int id;
    bool isAvailable;
    string category;
    string reservedBy;
    int borrowCount;
};


// Конструктори
Book::Book() : title("Unknown"), author("Unknown"), year(0), id(0), isAvailable(true), category("General"), reservedBy(""), borrowCount(0) {}
Book::Book(string t, string a, int y) : title(t), author(a), year(y), id(rand() % 1000), isAvailable(true), category("General"), reservedBy(""), borrowCount(0) {}

// Методи
void Book::display() {
    cout << "Title: " << title << ", Author: " << author << ", Year: " << year << std::endl;
}

void Book::display(bool detailed) {
    display();
    if (detailed) {
        cout << "ID: " << id << ", Category: " << category
            << ", Available: " << (isAvailable ? "Yes" : "No")
            << ", Reserved by: " << reservedBy
            << ", Borrow count: " << borrowCount << endl;
    }
}

void Book::borrowBook() {
    if (isAvailable) {
        isAvailable = false;
        borrowCount++;
        cout << "Book borrowed successfully!" << endl;
    }
    else {
        cout << "Book is not available!" << endl;
    }
}

void Book::returnBook() {
    isAvailable = true;
    cout << "Book returned successfully!" << endl;
}

void Book::saveToFile(const string& filename) {
    ofstream file(filename, ios::app);
    if (file.is_open()) {
        file << title << "," << author << "," << year << "," << id << "," << isAvailable << "," << category << "," << reservedBy << "," << borrowCount << endl;
        file.close();
    }
}

void Book::loadFromFile(const string& filename) {
    ifstream file(filename);
    if (file.is_open()) {
        file >> title >> author >> year;
        file.close();
    }
}

Book Book::getCopy() {
    return *this;
}


class Reader {
public:
    // Загальні поля
    string name;
    int age;
    string email;

    // Конструктори
    Reader();
    Reader(std::string n, int a, string e);

    // Методи
    void borrowBook(Book& book);        // Метод приймає об'єкт Book
    void returnBook(Book& book);
    void reserveBook(Book& book);
    void showBooks();                    // Показує всі книги, що позичив читач
    void saveToFile(const std::string& filename);
    void loadFromFile(const std::string& filename);

    // Метод, що повертає тип класу
    Reader getCopy();

private:
    int id;                              // унікальний номер читача
    std::vector<Book> borrowedBooks;     // книги, які позичив читач
    std::vector<Book> reservedBooks;     // зарезервовані книги
    bool blackList;                      // чи в чорному списку
    int totalBorrowed;                   // кількість всіх позичених книг
};

// Конструктори
Reader::Reader() : name("Unknown"), age(0), email("unknown@example.com"), id(rand() % 1000), blackList(false), totalBorrowed(0) {}
Reader::Reader(string n, int a, string e) : name(n), age(a), email(e), id(rand() % 1000), blackList(false), totalBorrowed(0) {}

// Методи
void Reader::borrowBook(Book& book) {
    if (!blackList) {
        book.borrowBook();
        borrowedBooks.push_back(book);
        totalBorrowed++;
    }
    else {
        std::cout << "Reader is in blacklist!" << std::endl;
    }
}

void Reader::returnBook(Book& book) {
    book.returnBook();
    for (size_t i = 0; i < borrowedBooks.size(); i++) {
        if (borrowedBooks[i].title == book.title) {
            borrowedBooks.erase(borrowedBooks.begin() + i);
            break;
        }
    }
}

void Reader::reserveBook(Book& book) {
    reservedBooks.push_back(book);
    std::cout << "Book reserved successfully!" << std::endl;
}

void Reader::showBooks() {
    std::cout << "Borrowed Books:" << std::endl;
    for (auto& b : borrowedBooks) {
        b.display();
    }
    std::cout << "Reserved Books:" << std::endl;
    for (auto& b : reservedBooks) {
        b.display();
    }
}

void Reader::saveToFile(const string& filename) {
    std::ofstream file(filename, std::ios::app);
    if (file.is_open()) {
        file << name << "," << age << "," << email << "," << id << "," << blackList << "," << totalBorrowed << std::endl;
        file.close();
    }
}

void Reader::loadFromFile(const string& filename) {
    std::ifstream file(filename);
    if (file.is_open()) {
        file >> name >> age >> email;
        file.close();
    }
}

Reader Reader::getCopy() {
    return *this;
}


int main()
{
    // 5 об'єктів у статичній пам’яті
    Book b1("Harry Potter", "J.K. Rowling", 1997);
    Book b2("1984", "George Orwell", 1949);
    Book b3("The Hobbit", "J.R.R. Tolkien", 1937);
    Book b4("Pride and Prejudice", "Jane Austen", 1813);
    Book b5("Dune", "Frank Herbert", 1965);

    Reader r1("Michaela", 20, "michaela@example.com");
    Reader r2("John", 22, "john@example.com");
    Reader r3("Alice", 19, "alice@example.com");
    Reader r4("Bob", 21, "bob@example.com");
    Reader r5("Eve", 23, "eve@example.com");

    // 5 об'єктів у динамічній пам’яті
    Book* b6 = new Book("Foundation", "Isaac Asimov", 1951);
    Reader* r6 = new Reader("Tom", 24, "tom@example.com");

    // Взаємодія: r1 позичає b1
    r1.borrowBook(b1);
    r1.showBooks();

    // r1 повертає b1
    r1.returnBook(b1);
    r1.showBooks();

    // Використання методу 
    Book bCopy = b2.getCopy();
    bCopy.display(true);

    // Використання покажчика на об'єкт
    r6->borrowBook(*b6);
    r6->showBooks();

    delete b6;
    delete r6;

    return 0;
}
