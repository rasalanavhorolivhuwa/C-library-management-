#include <iostream>
#include <fstream>
#include <string>
#include <ctime> // Added for getCurrentDate() using system clock
using namespace std;
// ===================== STRUCTURES =====================
struct Date {
int day;
int month;
int year;
};
struct Borrower {
int borrowerId;
string fullName;
string phone;
};
struct LoanInfo {
Borrower borrower;
Date issueDate;
Date dueDate;
bool returned;
};
struct Book {
int bookId;
string title;
string author;
int yearPublished;
bool available;
LoanInfo* loan;
};
// ===================== CONSTANTS =====================
// Define loan period so all modules use the same value
const int LOAN_PERIOD_DAYS = 14;
// ===================== FILE FORMAT SPECIFICATION =====================
// Prescribed text-file formats so all students write/read consistently.
//
// books.txt — one book per line, pipe-delimited:
// bookId|title|author|yearPublished|available
// e.g. 1|The Great Gatsby|F. Scott Fitzgerald|1925|1
// If the book is currently on loan, the next line holds the loan record:
// LOAN|borrowerId|borrowerName|borrowerPhone|issueDay|issueMonth|issueYear|dueDay|dueMonth|// A line containing "NOLOAN" means no active loan.
//
// borrowers.txt — one borrower per line, pipe-delimited:
// borrowerId|fullName|phone
// e.g. 101|Jane Doe|0712345678
// ===================== FUNCTION PROTOTYPES =====================
// Student 1 - Menu
void showMainMenu();
void processChoice(int choice, Book*& books, int& bookCount, Borrower*& borrowers, int& borrowerCount);
// Student 2 - Book Module
void addBook(Book*& books, int& bookCount);
void displayBooks(Book* books, int bookCount);
int findBookIndexById(Book* books, int bookCount, int id);
void searchBookByTitle(Book* books, int bookCount);
// Student 3 - Borrower Module
void addBorrower(Borrower*& borrowers, int& borrowerCount);
void displayBorrowers(Borrower* borrowers, int borrowerCount);
int findBorrowerIndexById(Borrower* borrowers, int borrowerCount, int id);
// Student 4 - Loan Module
void borrowBook(Book* books, int bookCount, Borrower* borrowers, int borrowerCount);
Date createDueDate(Date issueDate, int daysAllowed);
Date getCurrentDate(); // Prototype for current-date helper
// Student 5 - Return Module
void returnBook(Book* books, int bookCount);
bool isOverdue(Date dueDate, Date currentDate);
// Student 6 - Dynamic Memory Module
void resizeBooksArray(Book*& books, int oldSize, int newSize);
void resizeBorrowersArray(Borrower*& borrowers, int oldSize, int newSize);
void releaseMemory(Book*& books, int& bookCount, Borrower*& borrowers, int& borrowerCount);
// Student 7 - File Module
void saveBooksToFile(Book* books, int bookCount);
void loadBooksFromFile(Book*& books, int& bookCount);
void saveBorrowersToFile(Borrower* borrowers, int borrowerCount);
void loadBorrowersFromFile(Borrower*& borrowers, int& borrowerCount);
// Student 8 - Reports Module
void displayActiveLoans(Book* books, int bookCount);
void showSummary(Book* books, int bookCount, Borrower* borrowers, int borrowerCount);
// Student 9 - Template Module
template <typename T>
void swapValues(T& a, T& b) {
T temp = a;
a = b;
a = temp; // BUG intentionally included for students to fix
}
// Hint — a plain template cannot access .bookId vs .borrowerId
// without specialisation. You MUST either:
// Option A) Give both structs a common field named 'id' and access arr[i].id, OR
// Option B) Create two separate specialisations:
// template<> int linearSearchId<Book>(...) and
// template<> int linearSearchId<Borrower>(...)
// Option A is the simpler approach at this level.
template <typename T>
int linearSearchId(T* arr, int size, int targetId);
// Student 10 - Integration and Testing
void runTests();
// ===================== MAIN =====================
int main() {
Book* books = nullptr;
Borrower* borrowers = nullptr;
int bookCount = 0;
int borrowerCount = 0;
loadBooksFromFile(books, bookCount);
loadBorrowersFromFile(borrowers, borrowerCount);
int choice;
do {
showMainMenu();
cin >> choice;
processChoice(choice, books, bookCount, borrowers, borrowerCount);
} while (choice != 0);
saveBooksToFile(books, bookCount);
saveBorrowersToFile(borrowers, borrowerCount);
releaseMemory(books, bookCount, borrowers, borrowerCount);
return 0;
}
// ===================== MENU =====================
void showMainMenu() {
cout << "\n===== COMMUNITY LIBRARY SYSTEM =====\n";
cout << "1. Add Book\n";
cout << "2. Add Borrower\n";
cout << "3. Borrow Book\n";
cout << "4. Return Book\n";
cout << "5. Search Book by Title\n";
cout << "6. Display All Books\n";
cout << "7. Display All Borrowers\n";
cout << "8. Display Active Loans\n";
cout << "9. Show Summary\n";
cout << "0. Exit\n";
cout << "Enter choice: ";
}
void processChoice(int choice, Book*& books, int& bookCount, Borrower*& borrowers, int& borrowerCount) 
{
switch (choice)
{
case 1: addBook(books, bookCount); break;
case 2: addBorrower(borrowers, borrowerCount); break;
case 3: borrowBook(books, bookCount, borrowers, borrowerCount); break;
case 4: returnBook(books, bookCount); break;
case 5: searchBookByTitle(books, bookCount); break;
case 6: displayBooks(books, bookCount); break;
case 7: displayBorrowers(borrowers, borrowerCount); break;
case 8: displayActiveLoans(books, bookCount); break;
case 9: showSummary(books, bookCount, borrowers, borrowerCount); break;
case 0: cout << "Exiting...\n"; break;
default: cout << "Invalid choice.\n";
}
}
// ===================== STUDENT TASKS =====================
void addBook(Book*& books, int& bookCount) {
// TODO:
// 1. Resize the books array to hold one more book
// 2. Prompt user for book details
// 3. Set available = true
// 4. Set loan pointer = nullptr
}
void displayBooks(Book* books, int bookCount) {
// TODO: display all book records neatly
}
template <typename T>
int linearSearchId(T* arr, int size, int targetId) {
// TODO:
// Search using arr[i].bookId or arr[i].borrowerId depending on type
// You may need to redesign this template if necessary
// (See hint above the prototype for two design options)
return -1;
}
// ===================== STUDENT 3 - BORROWER MODULE =====================
void addBorrower(Borrower*& borrowers, int& borrowerCount) {
// Resize the borrowers array to hold one more borrower
resizeBorrowersArray(borrowers, borrowerCount, borrowerCount + 1);
// Prompt user for borrower details
cout << "\n--- Add New Borrower ---\n";
cout << "Enter Borrower ID: ";
cin >> borrowers[borrowerCount].borrowerId;
cin.ignore(); // Clear newline from input buffer
cout << "Enter Full Name: ";
getline(cin, borrowers[borrowerCount].fullName);
cout << "Enter Phone Number: ";
getline(cin, borrowers[borrowerCount].phone);
// Increment borrower count
borrowerCount++;
cout << "Borrower added successfully!\n";
}
void displayBorrowers(Borrower* borrowers, int borrowerCount) {
if (borrowerCount == 0) {
cout << "No borrowers in the system.\n";
return;
}
cout << "\n--- All Borrowers ---\n";
cout << "ID\t| Full Name\t\t| Phone\n";
cout << "----\t|---------------------------|----------------\n";
for (int i = 0; i < borrowerCount; i++) {
cout << borrowers[i].borrowerId << "\t| "
<< borrowers[i].fullName << "\t| "
<< borrowers[i].phone << "\n";
}
}
int findBorrowerIndexById(Borrower* borrowers, int borrowerCount, int id) {
for (int i = 0; i < borrowerCount; i++) {
if (borrowers[i].borrowerId == id) {
return i;
}
}
return -1; // Borrower not found
}
// ===================== STUDENT 2 - BOOK MODULE (PARTIAL) =====================
void searchBookByTitle(Book* books, int bookCount) {
// TODO
}
// ===================== STUDENT 4 - LOAN MODULE (PARTIAL) =====================
Date createDueDate(Date issueDate, int daysAllowed) {
Date due = issueDate;
// TODO: simple date adjustment rule
// Use the constant LOAN_PERIOD_DAYS (= 14) when calling this function.
// For this version, add daysAllowed directly to due.day.
// Example simplified rule (no month/year rollover required for Version 1):
// due.day = issueDate.day + daysAllowed;
return due;
}
// getCurrentDate() — uses <ctime> to get today's date from the system clock.
// Student 4 must call this to populate issueDate when borrowing a book.
Date getCurrentDate() {
time_t now = time(nullptr);
tm* localTime = localtime(&now);
Date today;
today.day = localTime->tm_mday;
today.month = localTime->tm_mon + 1; // tm_mon is 0-based
today.year = localTime->tm_year + 1900;
return today;
}
void borrowBook(Book* books, int bookCount, Borrower* borrowers, int borrowerCount) {
// TODO:
// 1. Ask for book ID
// 2. Ask for borrower ID
// 3. Verify both exist
// 4. Verify book is available
// 5. Dynamically allocate LoanInfo
// 6. Fill borrower, issue date (use getCurrentDate()), due date (use createDueDate with // 7. Mark book unavailable
}
// ===================== STUDENT 5 - RETURN MODULE =====================
void returnBook(Book* books, int bookCount) {
// TODO:
// 1. Find book by ID
// 2. Check if loan exists
// 3. Mark returned
// 4. Delete dynamically allocated loan memory
// 5. Mark book available
}
bool isOverdue(Date dueDate, Date currentDate) {
// TODO
// Pseudocode hint:
// if currentDate.year > dueDate.year → return true
// if currentDate.year < dueDate.year → return false
// if currentDate.month > dueDate.month → return true
// if currentDate.month < dueDate.month → return false
// return currentDate.day > dueDate.day
return false;
}
// ===================== STUDENT 6 - DYNAMIC MEMORY MODULE =====================
void resizeBooksArray(Book*& books, int oldSize, int newSize) {
// TODO:
// 1. Allocate new dynamic array
// 2. Copy old data
// 3. Initialize new positions
// 4. Delete old array
// 5. Update pointer
}
void resizeBorrowersArray(Borrower*& borrowers, int oldSize, int newSize) {
// Allocate new dynamic array of size newSize
Borrower* newArray = new Borrower[newSize];
// Copy old data if oldSize > 0
if (oldSize > 0 && borrowers != nullptr) {
for (int i = 0; i < oldSize; i++) {
newArray[i] = borrowers[i];
}
// Delete old array
delete[] borrowers;
}
// Update pointer
borrowers = newArray;
}
// ===================== STUDENT 7 - FILE MODULE =====================
void saveBooksToFile(Book* books, int bookCount) {
// TODO
// Write to "books.txt" using the pipe-delimited format defined at the top of this file.
// Use ofstream. Open with ios::out to overwrite on each save.
// For each book, write the book line first, then either the LOAN line or NOLOAN.
}
void loadBooksFromFile(Book*& books, int& bookCount) {
// TODO
// Read from "books.txt" using the pipe-delimited format defined at the top of this file.
// Use ifstream. If the file does not exist, return without error (bookCount stays 0).
// For each book line, read the following line to check for LOAN or NOLOAN.
// Use getline with a '|' delimiter to parse pipe-separated fields.
}
void saveBorrowersToFile(Borrower* borrowers, int borrowerCount) {
// TODO
// Write to "borrowers.txt" using the pipe-delimited format defined at the top of this file.
}
void loadBorrowersFromFile(Borrower*& borrowers, int& borrowerCount) {
// TODO
// Read from "borrowers.txt" using the pipe-delimited format defined at the top of this file.
// If the file does not exist, return without error (borrowerCount stays 0).
}
// ===================== STUDENT 8 - REPORTS MODULE =====================
void displayActiveLoans(Book* books, int bookCount) {
// TODO
}
void showSummary(Book* books, int bookCount, Borrower* borrowers, int borrowerCount) {
// TODO:
// Show total books, total borrowers, borrowed books, available books
}
// ===================== STUDENT 9 - TEMPLATE MODULE =====================
void releaseMemory(Book*& books, int& bookCount, Borrower*& borrowers, int& borrowerCount) {
// TODO:
// WARNING: You MUST delete each book's loan pointer BEFORE deleting the books array.
// Deleting the books array first makes the loan pointers unreachable — this causes a memory // Correct order:
// Step 1: Loop through books[0..bookCount-1]; if books[i].loan != nullptr, delete books[// Step 2: delete[] books; books = nullptr;
// Step 3: delete[] borrowers; borrowers = nullptr;
// Step 4: bookCount = 0; borrowerCount = 0;
}
// ===================== STUDENT 10 - TESTING AND INTEGRATION =====================
void runTests() {
// TODO:
// Add simple manual test cases
// Call swapValues here so the intentional bug is triggered at runtime,
// not just spotted by reading the code. Example test:
//
// int x = 5, y = 10;
// cout << "Before swap: x=" << x << " y=" << y << "\n";
// swapValues(x, y);
// cout << "After swap: x=" << x << " y=" << y << "\n";
// // Expected: x=10 y=5 — if the bug is present, you will see x=5 y=5 instead.
}
