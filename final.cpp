#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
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
const int LOAN_PERIOD_DAYS = 14;

// ===================== FUNCTION PROTOTYPES =====================
void showMainMenu();
void processChoice(int choice, Book*& books, int& bookCount, Borrower*& borrowers, int& borrowerCount);
void addBook(Book*& books, int& bookCount);
void displayBooks(Book* books, int bookCount);
int findBookIndexById(Book* books, int bookCount, int id);
void searchBookByTitle(Book* books, int bookCount);
void addBorrower(Borrower*& borrowers, int& borrowerCount);
void displayBorrowers(Borrower* borrowers, int borrowerCount);
int findBorrowerIndexById(Borrower* borrowers, int borrowerCount, int id);
void borrowBook(Book* books, int bookCount, Borrower* borrowers, int borrowerCount);
Date createDueDate(Date issueDate, int daysAllowed);
Date getCurrentDate();
void returnBook(Book* books, int bookCount);
bool isOverdue(Date dueDate, Date currentDate);
void resizeBooksArray(Book*& books, int oldSize, int newSize);
void resizeBorrowersArray(Borrower*& borrowers, int oldSize, int newSize);
void releaseMemory(Book*& books, int& bookCount, Borrower*& borrowers, int& borrowerCount);
void saveBooksToFile(Book* books, int bookCount);
void loadBooksFromFile(Book*& books, int& bookCount);
void saveBorrowersToFile(Borrower* borrowers, int borrowerCount);
void loadBorrowersFromFile(Borrower*& borrowers, int& borrowerCount);
void displayActiveLoans(Book* books, int bookCount);
void showSummary(Book* books, int bookCount, Borrower* borrowers, int borrowerCount);

template <typename T>
void swapValues(T& a, T& b) {
	T temp = a;
	a = b;
	b = temp;
}

template <typename T>
int linearSearchId(T* arr, int size, int targetId);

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

// ===================== STUDENT 1 - MENU =====================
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

void processChoice(int choice, Book*& books, int& bookCount, Borrower*& borrowers, int& borrowerCount) {
	switch (choice) {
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

// ===================== STUDENT 2 - BOOK MODULE =====================
void addBook(Book*& books, int& bookCount) {
	resizeBooksArray(books, bookCount, bookCount + 1);
	cout << "\n--- Add New Book ---\n";
	cout << "Enter Book ID: ";
	cin >> books[bookCount].bookId;
	cin.ignore();
	cout << "Enter Title: ";
	getline(cin, books[bookCount].title);
	cout << "Enter Author: ";
	getline(cin, books[bookCount].author);
	cout << "Enter Year Published: ";
	cin >> books[bookCount].yearPublished;
	books[bookCount].available = true;
	books[bookCount].loan = nullptr;
	bookCount++;
	cout << "Book added successfully!\n";
}

void displayBooks(Book* books, int bookCount) {
	if (bookCount == 0) {
		cout << "No books in the system.\n";
		return;
	}
	cout << "\n--- All Books ---\n";
	cout << "ID\t| Title\t\t\t| Author\t\t| Year\t| Available\n";
	cout << "----\t|-------------------------------|-------------------------------|------|----------\n";
	for (int i = 0; i < bookCount; i++) {
		cout << books[i].bookId << "\t| "
			<< books[i].title << "\t| "
			<< books[i].author << "\t| "
			<< books[i].yearPublished << "\t| "
			<< (books[i].available ? "Yes" : "No") << "\n";
	}
}

int findBookIndexById(Book* books, int bookCount, int id) {
	for (int i = 0; i < bookCount; i++) {
		if (books[i].bookId == id) {
			return i;
		}
	}
	return -1;
}

void searchBookByTitle(Book* books, int bookCount) {
	if (bookCount == 0) {
		cout << "No books in the system.\n";
		return;
	}
	string searchTitle;
	cout << "Enter book title to search: ";
	cin.ignore();
	getline(cin, searchTitle);
	
	bool found = false;
	for (int i = 0; i < bookCount; i++) {
		if (books[i].title.find(searchTitle) != string::npos) {
			cout << "Found: ID=" << books[i].bookId << ", Title=" << books[i].title 
				 << ", Author=" << books[i].author << "\n";
			found = true;
		}
	}
	if (!found) {
		cout << "No books found with that title.\n";
	}
}

// ===================== STUDENT 3 - BORROWER MODULE =====================
void addBorrower(Borrower*& borrowers, int& borrowerCount) {
	resizeBorrowersArray(borrowers, borrowerCount, borrowerCount + 1);
	cout << "\n--- Add New Borrower ---\n";
	cout << "Enter Borrower ID: ";
	cin >> borrowers[borrowerCount].borrowerId;
	cin.ignore();
	cout << "Enter Full Name: ";
	getline(cin, borrowers[borrowerCount].fullName);
	cout << "Enter Phone Number: ";
	getline(cin, borrowers[borrowerCount].phone);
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
	return -1;
}

// ===================== STUDENT 4 - LOAN MODULE =====================
Date createDueDate(Date issueDate, int daysAllowed) {
	Date due = issueDate;
	due.day = issueDate.day + daysAllowed;
	return due;
}

Date getCurrentDate() {
	time_t now = time(nullptr);
	tm* localTime = localtime(&now);
	Date today;
	today.day = localTime->tm_mday;
	today.month = localTime->tm_mon + 1;
	today.year = localTime->tm_year + 1900;
	return today;
}

void borrowBook(Book* books, int bookCount, Borrower* borrowers, int borrowerCount) {
	int bookId, borrowerId;

	cout << "Enter Book ID: ";
	cin >> bookId;

	Book* selectedBook = nullptr;
	for (int i = 0; i < bookCount; i++) {
		if (books[i].bookId == bookId) {
			selectedBook = &books[i];
			break;
		}
	}

	if (selectedBook == nullptr) {
		cout << "Book not found!\n";
		return;
	}

	if (!selectedBook->available) {
		cout << "Book is already borrowed!\n";
		return;
	}

	cout << "Enter Borrower ID: ";
	cin >> borrowerId;

	Borrower* selectedBorrower = nullptr;
	for (int i = 0; i < borrowerCount; i++) {
		if (borrowers[i].borrowerId == borrowerId) {
			selectedBorrower = &borrowers[i];
			break;
		}
	}

	if (selectedBorrower == nullptr) {
		cout << "Borrower not found!\n";
		return;
	}

	selectedBook->loan = new LoanInfo;
	selectedBook->loan->borrower = *selectedBorrower;
	selectedBook->loan->issueDate = getCurrentDate();
	selectedBook->loan->dueDate = createDueDate(selectedBook->loan->issueDate, LOAN_PERIOD_DAYS);
	selectedBook->loan->returned = false;
	selectedBook->available = false;

	cout << "Book borrowed successfully!\n";
}

// ===================== STUDENT 5 - RETURN MODULE =====================
void returnBook(Book* books, int bookCount) {
	int id;
	cout << "Enter Book ID: ";
	cin >> id;

	for (int i = 0; i < bookCount; i++) {
		if (books[i].bookId == id) {
			if (books[i].available == true) {
				cout << "Book already returned\n";
				return;
			}

			books[i].available = true;
			delete books[i].loan;
			books[i].loan = nullptr;

			cout << "Book returned successfully\n";
			return;
		}
	}
	cout << "Book not found\n";
}

bool isOverdue(Date dueDate, Date currentDate) {
	if (currentDate.year > dueDate.year) {
		return true;
	}
	if (currentDate.year == dueDate.year && currentDate.month > dueDate.month) {
		return true;
	}
	if (currentDate.year == dueDate.year && currentDate.month == dueDate.month && currentDate.day > dueDate.day) {
		return true;
	}
	return false;
}

// ===================== STUDENT 6 - DYNAMIC MEMORY MODULE =====================
void resizeBooksArray(Book*& books, int oldSize, int newSize) {
	Book* temp = new Book[newSize];

	for (int i = 0; i < oldSize; i++) {
		temp[i] = books[i];
		if (books[i].loan != nullptr) {
			temp[i].loan = new LoanInfo;
			*(temp[i].loan) = *(books[i].loan);
		}
	}

	for (int i = oldSize; i < newSize; i++) {
		temp[i].loan = nullptr;
		temp[i].available = true;
	}

	for (int i = 0; i < oldSize; i++) {
		if (books[i].loan != nullptr) {
			delete books[i].loan;
		}
	}

	delete[] books;
	books = temp;
}

void resizeBorrowersArray(Borrower*& borrowers, int oldSize, int newSize) {
	Borrower* newArray = new Borrower[newSize];
	if (oldSize > 0 && borrowers != nullptr) {
		for (int i = 0; i < oldSize; i++) {
			newArray[i] = borrowers[i];
		}
		delete[] borrowers;
	}
	borrowers = newArray;
}

void releaseMemory(Book*& books, int& bookCount, Borrower*& borrowers, int& borrowerCount) {
	for (int i = 0; i < bookCount; i++) {
		if (books[i].loan != nullptr) {
			delete books[i].loan;
			books[i].loan = nullptr;
		}
	}

	delete[] books;
	delete[] borrowers;

	books = nullptr;
	borrowers = nullptr;
	bookCount = 0;
	borrowerCount = 0;
}

// ===================== STUDENT 7 - FILE MODULE =====================
string nextToken(string& rem) {
	size_t pos = rem.find('|');
	string tok;

	if (pos == string::npos) {
		tok = rem;
		rem = "";
	}
	else {
		tok = rem.substr(0, pos);
		rem = rem.substr(pos + 1);
	}
	return tok;
}

void saveBooksToFile(Book* books, int bookCount) {
	ofstream out("books.txt");
	if (!out) {
		cout << "Error opening books file!" << endl;
		return;
	}

	for (int i = 0; i < bookCount; i++) {
		out << books[i].bookId << "|" << books[i].title << "|"
			<< books[i].author << "|" << books[i].yearPublished
			<< "|" << books[i].available << "\n";

		if (books[i].loan) {
			LoanInfo* L = books[i].loan;
			out << "LOAN|" << L->borrower.borrowerId << "|"
				<< L->borrower.fullName << "|"
				<< L->borrower.phone << "|"
				<< L->issueDate.day << "|" << L->issueDate.month << "|" << L->issueDate.year << "|"
				<< L->dueDate.day << "|" << L->dueDate.month << "|" << L->dueDate.year << "\n";
		}
		else {
			out << "NOLOAN\n";
		}
	}
	out.close();
}

void loadBooksFromFile(Book*& books, int& bookCount) {
	ifstream in("books.txt");
	if (!in) return;

	string line;
	while (getline(in, line)) {
		if (line.empty()) continue;

		Book b;
		b.loan = nullptr;

		string rem = line;

		b.bookId = stoi(nextToken(rem));
		b.title = nextToken(rem);
		b.author = nextToken(rem);
		b.yearPublished = stoi(nextToken(rem));
		b.available = stoi(nextToken(rem));

		string loanLine;
		if (!getline(in, loanLine)) break;

		if (loanLine.substr(0, 4) == "LOAN") {
			b.loan = new LoanInfo;
			b.loan->returned = false;

			string lr = loanLine.substr(5);

			b.loan->borrower.borrowerId = stoi(nextToken(lr));
			b.loan->borrower.fullName = nextToken(lr);
			b.loan->borrower.phone = nextToken(lr);

			b.loan->issueDate.day = stoi(nextToken(lr));
			b.loan->issueDate.month = stoi(nextToken(lr));
			b.loan->issueDate.year = stoi(nextToken(lr));

			b.loan->dueDate.day = stoi(nextToken(lr));
			b.loan->dueDate.month = stoi(nextToken(lr));
			b.loan->dueDate.year = stoi(nextToken(lr));
		}

		resizeBooksArray(books, bookCount, bookCount + 1);
		books[bookCount++] = b;
	}
	in.close();
}

void saveBorrowersToFile(Borrower* borrowers, int borrowerCount) {
	ofstream out("borrowers.txt");
	if (!out) {
		cout << "Error opening borrowers file!" << endl;
		return;
	}

	for (int i = 0; i < borrowerCount; i++) {
		out << borrowers[i].borrowerId << "|"
			<< borrowers[i].fullName << "|"
			<< borrowers[i].phone << "\n";
	}
	out.close();
}

void loadBorrowersFromFile(Borrower*& borrowers, int& borrowerCount) {
	ifstream in("borrowers.txt");
	if (!in) return;

	string line;
	while (getline(in, line)) {
		if (line.empty()) continue;

		Borrower b;
		string rem = line;

		b.borrowerId = stoi(nextToken(rem));
		b.fullName = nextToken(rem);
		b.phone = nextToken(rem);

		resizeBorrowersArray(borrowers, borrowerCount, borrowerCount + 1);
		borrowers[borrowerCount++] = b;
	}
	in.close();
}

// ===================== STUDENT 8 - REPORTS MODULE =====================
void displayActiveLoans(Book* books, int bookCount) {
	cout << "\n--- Active Loans ---\n";
	bool found = false;
	for (int i = 0; i < bookCount; i++) {
		if (books[i].available == false && books[i].loan != nullptr) {
			cout << "Book ID: " << books[i].bookId << ", Title: " << books[i].title
				 << ", Borrower: " << books[i].loan->borrower.fullName << "\n";
			found = true;
		}
	}
	if (!found) {
		cout << "No active loans.\n";
	}
}

void showSummary(Book* books, int bookCount, Borrower* borrowers, int borrowerCount) {
	int available = 0;
	int borrowed = 0;

	for (int i = 0; i < bookCount; i++) {
		if (books[i].available == true) {
			available++;
		}
		else {
			borrowed++;
		}
	}

	cout << "\n===== LIBRARY SUMMARY =====\n";
	cout << "Total Books: " << bookCount << "\n";
	cout << "Available Books: " << available << "\n";
	cout << "Borrowed Books: " << borrowed << "\n";
	cout << "Total Borrowers: " << borrowerCount << "\n";

	cout << "\nAvailable Books:\n";
	for (int i = 0; i < bookCount; i++) {
		if (books[i].available == true) {
			cout << "- " << books[i].title << "\n";
		}
	}

	cout << "\nBorrowed Books:\n";
	for (int i = 0; i < bookCount; i++) {
		if (books[i].available == false) {
			cout << "- " << books[i].title << "\n";
		}
	}
}

// ===================== STUDENT 9 - TEMPLATE MODULE =====================
template <typename T>
int linearSearchId(T* arr, int size, int targetId) {
	return -1;
}

template <>
int linearSearchId<Book>(Book* arr, int size, int targetId) {
	for (int i = 0; i < size; i++) {
		if (arr[i].bookId == targetId) {
			return i;
		}
	}
	return -1;
}

template <>
int linearSearchId<Borrower>(Borrower* arr, int size, int targetId) {
	for (int i = 0; i < size; i++) {
		if (arr[i].borrowerId == targetId) {
			return i;
		}
	}
	return -1;
}

// ===================== STUDENT 10 - TESTING AND INTEGRATION =====================
void runTests() {
	int x = 5, y = 10;
	cout << "Before swap: x=" << x << " y=" << y << "\n";
	swapValues(x, y);
	cout << "After swap: x=" << x << " y=" << y << "\n";
}
