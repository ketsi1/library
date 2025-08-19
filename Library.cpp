#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>
#include <algorithm>
#include <cctype>

using namespace std;

enum Genre {
    FICTION,
    NON_FICTION,
    MYSTERY,
    SCIENCE_FICTION,
    ROMANCE,
    FANTASY,
    OTHER
};

string genreToString(Genre genre) {
    switch (genre) {
        case FICTION:          return "Fiction";
        case NON_FICTION:      return "Non-Fiction";
        case MYSTERY:          return "Mystery";
        case SCIENCE_FICTION:  return "Science Fiction";
        case ROMANCE:          return "Romance";
        case FANTASY:          return "Fantasy";
        case OTHER:            return "Other";
        default:               return "Unknown";
    }
}

struct Book {
    int id{};
    string title;
    string author;
    int year{};
    Genre genre{OTHER};
};

// ---------- small helpers ----------
static inline string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c){ return static_cast<char>(tolower(c)); });
    return s;
}
static inline bool icontains(const string& hay, const string& needle) {
    if (needle.empty()) return true;
    string h = toLower(hay), n = toLower(needle);
    return h.find(n) != string::npos;
}
static inline void flushLine() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// ---------- file i/o helpers ----------
const char* DB_FILE = "books.txt";

bool ensureFileExists(const string& filename) {
    ifstream in(filename);
    if (in.good()) return true;
    ofstream out(filename); // create empty file
    return out.good();
}

// Format: id|title|author|year|genreInt
bool writeLine(ofstream& out, const Book& b) {
    if (!out.is_open()) return false;
    out << b.id << "|" << b.title << "|" << b.author << "|"
        << b.year << "|" << static_cast<int>(b.genre) << "\n";
    return true;
}

bool parseLine(const string& line, Book& b) {
    istringstream iss(line);
    string idStr, title, author, yearStr, genreStr;
    if (!(getline(iss, idStr, '|') &&
          getline(iss, title, '|') &&
          getline(iss, author, '|') &&
          getline(iss, yearStr, '|') &&
          getline(iss, genreStr, '|'))) {
        return false;
    }
    try {
        b.id   = stoi(idStr);
        b.year = stoi(yearStr);
        int g  = stoi(genreStr);
        b.genre = (g >= 0 && g <= 6) ? static_cast<Genre>(g) : OTHER;
        b.title  = title;
        b.author = author;
    } catch (...) {
        return false;
    }
    return true;
}

bool idExists(int id) {
    ifstream in(DB_FILE);
    if (!in.is_open()) return false;
    string line;
    Book b;
    while (getline(in, line)) {
        if (parseLine(line, b) && b.id == id) return true;
    }
    return false;
}

// ---------- CRUD ----------
void storeBookData(const Book& newBook) {
    ofstream file(DB_FILE, ios::app);
    if (!file.is_open()) {
        cerr << "Unable to open file for writing.\n";
        return;
    }
    if (writeLine(file, newBook)) {
        cout << "Book added successfully.\n";
    } else {
        cerr << "Failed to write book data.\n";
    }
}

void addBook() {
    if (!ensureFileExists(DB_FILE)) {
        cerr << "Cannot create/open database file.\n";
        return;
    }

    Book b;
    cout << "Enter book ID: ";
    if (!(cin >> b.id)) { cin.clear(); flushLine(); cerr << "Invalid ID.\n"; return; }
    flushLine();

    if (idExists(b.id)) {
        cout << "A book with ID " << b.id << " already exists.\n";
        return;
    }

    cout << "Enter book title: ";
    getline(cin, b.title);

    cout << "Enter author: ";
    getline(cin, b.author);

    cout << "Enter publication year: ";
    if (!(cin >> b.year)) { cin.clear(); flushLine(); cerr << "Invalid year.\n"; return; }

    cout << "Select genre:\n"
         << "0. Fiction\n1. Non-Fiction\n2. Mystery\n3. Science Fiction\n"
         << "4. Romance\n5. Fantasy\n6. Other\n"
         << "Enter choice: ";
    int choice;
    if (!(cin >> choice)) { cin.clear(); flushLine(); choice = 6; }
    flushLine();
    if (choice < 0 || choice > 6) choice = 6;
    b.genre = static_cast<Genre>(choice);

    storeBookData(b);
}

void displayBooks(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error opening file.\n";
        return;
    }

    cout << "\nList of books:\n";
    string line;
    Book b;
    bool any = false;
    while (getline(file, line)) {
        if (!parseLine(line, b)) continue;
        any = true;
        cout << "ID: " << b.id
             << ", Title: " << b.title
             << ", Author: " << b.author
             << ", Year: " << b.year
             << ", Genre: " << genreToString(b.genre)
             << "\n";
    }
    if (!any) cout << "(no books found)\n";
}

void searchByTitle(const string& filename) {
    cout << "Enter the title (or part) to search for: ";
    string query; flushLine(); getline(cin, query);

    ifstream file(filename);
    if (!file.is_open()) { cerr << "Error opening file.\n"; return; }

    string line;
    Book b;
    bool found = false;
    while (getline(file, line)) {
        if (!parseLine(line, b)) continue;
        if (icontains(b.title, query)) {
            cout << "ID: " << b.id << ", Title: " << b.title
                 << ", Author: " << b.author << ", Year: " << b.year
                 << ", Genre: " << genreToString(b.genre) << "\n";
            found = true;
        }
    }
    if (!found) cout << "No book matched title query '" << query << "'.\n";
}

void searchByAuthor(const string& filename) {
    cout << "Enter the author (or part) to search for: ";
    string query; flushLine(); getline(cin, query);

    ifstream file(filename);
    if (!file.is_open()) { cerr << "Error opening file.\n"; return; }

    string line;
    Book b;
    bool found = false;
    while (getline(file, line)) {
        if (!parseLine(line, b)) continue;
        if (icontains(b.author, query)) {
            cout << "ID: " << b.id << ", Title: " << b.title
                 << ", Author: " << b.author << ", Year: " << b.year
                 << ", Genre: " << genreToString(b.genre) << "\n";
            found = true;
        }
    }
    if (!found) cout << "No book matched author query '" << query << "'.\n";
}

void deleteBook(const string& filename, int id) {
    ifstream inFile(filename);
    if (!inFile.is_open()) { cerr << "Error opening file.\n"; return; }

    ofstream tempFile("temp.txt");
    if (!tempFile.is_open()) { cerr << "Error creating temp file.\n"; return; }

    string line;
    Book b;
    bool found = false;
    while (getline(inFile, line)) {
        if (!parseLine(line, b)) { /* malformed -> keep it */ tempFile << line << "\n"; continue; }
        if (b.id == id) {
            found = true; // skip writing -> deletion
            continue;
        }
        tempFile << line << "\n";
    }

    inFile.close();
    tempFile.close();

    if (found) {
        if (remove(filename.c_str()) != 0 || rename("temp.txt", filename.c_str()) != 0) {
            cerr << "File replace error; database may be inconsistent.\n";
        } else {
            cout << "Book deleted successfully.\n";
        }
    } else {
        cout << "Book with ID " << id << " not found.\n";
        remove("temp.txt");
    }
}

void updateBook(const string& filename) {
    cout << "Enter the ID of the book to update: ";
    int id;
    if (!(cin >> id)) { cin.clear(); flushLine(); cerr << "Invalid ID.\n"; return; }
    flushLine();

    ifstream inFile(filename);
    if (!inFile.is_open()) { cerr << "Error opening file.\n"; return; }
    ofstream tempFile("temp.txt");
    if (!tempFile.is_open()) { cerr << "Error creating temp file.\n"; return; }

    string line;
    Book b;
    bool found = false;

    while (getline(inFile, line)) {
        if (!parseLine(line, b)) { tempFile << line << "\n"; continue; }

        if (b.id == id) {
            found = true;
            cout << "Editing -> ID: " << b.id << ", Title: " << b.title
                 << ", Author: " << b.author << ", Year: " << b.year
                 << ", Genre: " << genreToString(b.genre) << "\n";

            cout << "New title (leave empty to keep): ";
            string newTitle; getline(cin, newTitle);
            if (!newTitle.empty()) b.title = newTitle;

            cout << "New author (leave empty to keep): ";
            string newAuthor; getline(cin, newAuthor);
            if (!newAuthor.empty()) b.author = newAuthor;

            cout << "New year (0 to keep): ";
            int newYear;
            if (!(cin >> newYear)) { cin.clear(); flushLine(); newYear = 0; }
            else flushLine();
            if (newYear > 0) b.year = newYear;

            cout << "New genre (0..6, -1 to keep): ";
            int g;
            if (!(cin >> g)) { cin.clear(); flushLine(); g = -1; }
            else flushLine();
            if (g >= 0 && g <= 6) b.genre = static_cast<Genre>(g);

            writeLine(tempFile, b);
        } else {
            tempFile << line << "\n";
        }
    }

    inFile.close();
    tempFile.close();

    if (found) {
        if (remove(filename.c_str()) != 0 || rename("temp.txt", filename.c_str()) != 0) {
            cerr << "File replace error; database may be inconsistent.\n";
        } else {
            cout << "Book updated successfully.\n";
        }
    } else {
        cout << "Book with ID " << id << " not found.\n";
        remove("temp.txt");
    }
}

// ---------- Main ----------
int main() {
    if (!ensureFileExists(DB_FILE)) {
        cerr << "Could not create/open " << DB_FILE << ".\n";
        return 1;
    }

    int choice;
    do {
        cout << "\n===== Book Management System =====\n"
             << "1. Add a new book\n"
             << "2. Display all books\n"
             << "3. Search by author (partial, case-insensitive)\n"
             << "4. Search by title (partial, case-insensitive)\n"
             << "5. Update book by ID\n"
             << "6. Delete book by ID\n"
             << "7. Exit\n"
             << "Enter your choice: ";
        if (!(cin >> choice)) { cin.clear(); flushLine(); choice = -1; }
        flushLine();

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(DB_FILE); break;
            case 3: searchByAuthor(DB_FILE); break;
            case 4: searchByTitle(DB_FILE); break;
            case 5: updateBook(DB_FILE); break;
            case 6: {
                cout << "Enter book ID to delete: ";
                int id;
                if (!(cin >> id)) { cin.clear(); flushLine(); cerr << "Invalid ID.\n"; break; }
                flushLine();
                deleteBook(DB_FILE, id);
                break;
            }
            case 7: cout << "Exiting program. Goodbye!\n"; break;
            default: cout << "Invalid choice, try again.\n"; break;
        }
    } while (choice != 7);

    return 0;
}
