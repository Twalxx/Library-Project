#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cctype>
#include <algorithm>
#include <conio.h>
using namespace std;
#define size 100
struct Book
{
	int Code = 0;
	string name;
	string category;
	string Author;
	int edition = 0;
	bool available;
	string dueDate;
	float totalRatings = 0.0;
};

struct student
{
	int id;
	string name;
	string password = "FCIS@123";
	Book BorrowedBooks[size];
	int borrowedCount;
	float rating = 0.0;
};

struct Admin
{
	const string username = "admin";
	const string password = "admin@123";
	bool loggedIn = false;
};
//global variables
student students[size];
Book books[size];
bool loggedIn = false;
student stud;
student* loggedInStudent;
int studentCount=7;
int bookCount;
Admin admin;


//
// 
// 
// functions 
void studentSignUp(student stud[], int Size);
bool studentlogin(student stud[], int Size);
bool StudentLogout(student& s);
bool EditStudentInfo(student stud[], int Size);
void viewbook();
bool ReturnBook(student stud[], Book book[], int Size);
void borrowBook(student* loggedInStudent);
void DisplayBorrowedBooks(student stud);
void ChangePassword(student& s);
void RateBook(Book books[], int totalBooks);
//
// 
//Admin functions 
bool AdminLogin(Admin& admin);
void AddBook(Book books[]);
void editbook(Book book[]);
int searchBook(Book books[]);
void viewallstudent();
void AdminLogout(Admin admin);
//processing functions
string getMaskedPassword();
void saveBooksToFile(Book books[], int& bookCount);
void loadStudentsFromFile(student students[], int studentcount);
void saveStudentsToFile(student students[], int studentcount);
void loadBooksFromFile(Book books[], int& bookCount);
string generatePassword(int length = 5);
void StudentMenu(student* loggedInStudent);
void AdminMenu();

int main()
{
	int choice, Schoice;
	bool menu = true;
	Admin admin;
	loadBooksFromFile(books, bookCount);
	loadStudentsFromFile(students, studentCount);


	do
	{
		cout << "\t \t \t \t=============== WELCOME TO LIBRARY SYSTEM ==============" << endl;
		cout << "1. Sign up / Login as a Student." << endl;
		cout << "2. Login as an Admin. " << endl;
		cout << "3. Exit." << endl;
		cout << "Enter choice (1-3) :";
		cin >> choice;
		switch (choice)
		{
		case 1:
			system("cls");
			cout << "\t \t \t \t=============== WELCOME TO STUDENT MENU ===============" << endl;
			cout << " 1.sign up." << endl;
			cout << " 2.Login / Already have an Account." << endl;
			cout << " Enter choice (1-3) :";
			cin >> Schoice;
			if (Schoice == 1)
			{
				system("cls");
				studentSignUp(students, size);
				StudentMenu(loggedInStudent);

			}
			else if (Schoice == 2)
			{
				system("cls");
				if (studentlogin(students, size))
				{
					StudentMenu(loggedInStudent);

				}
				else
				{
					cout << "\nLogin failed. Press Enter to continue...";
					cin.get();
					return 0;
				}
			}
			break;
		case 2:
		{
			if (AdminLogin(admin))
			{
				AdminMenu();
			}
			else
			{
				cout << "\nToo many failed attempts. Press Enter to return to main menu...";
				cin.get();
			}

			break;
		}
		case 3:
			cout << "\nThank you for using the system. Goodbye!\n";

		default:
			cout << "Invalid choice. Try again." << endl;
			break;
		}

	} while (true);
	return 0;
}

// 
// 
void studentSignUp(student stud[], int Size)
{
	int id = 0;
	string name, password;
	system("cls");
	cout << "\t\t\t\t ================ Sign up =============== " << endl;
	cout << "Enter student ID : ";
	cin.ignore();
	cin >> id;
	cout << "Enter Student Name : ";
	cin.ignore();
	getline(cin, name);
	password = generatePassword(8);
	cout << "Your auto-generated password is: " << password << endl;
	cout << "You can change it later from the menu." << endl;

	students[studentCount].id = id;
	students[studentCount].name = name;
	students[studentCount].password = password;
	saveStudentsToFile(students, studentCount);
	studentCount++;
}

// 
// 
// logout as a student 
bool StudentLogout(student& s)
{
	system("cls");
	char ans;
	switch (loggedIn)
	{
	case true:
		cout << "Are you sure you want to log out? (y or n): " << endl;
		cin >> ans;
		if (ans == 'y' || ans == 'Y')
		{
			loadStudentsFromFile(students, studentCount);
			stud.id = 0;
			stud.name = "";
			for (int i = 0; i < size; i++)
			{
				stud.BorrowedBooks[i] = { 0 , "" , "" , "" , 0 , false };
			}
			loggedIn = false;

			cout << "Logged out successfully." << endl;
			return true;
		}
		else
		{
			cout << "Logout cancelled." << endl;
			break;
			return false;
		}

	case false:
	{
		cout << "You are already logged out." << endl;
		break;
	}
	return true;
	}


};
void CancelBorrowing(student& currentStudent)
{
	if (currentStudent.borrowedCount == 0)
	{
		cout << "You haven't borrowed any books.\n";
		return;
	}

	cout << "\n=========== CANCEL BORROWING ===========\n";
	cout << "Borrowed books:\n";

	for (int i = 0; i < currentStudent.borrowedCount; i++)
	{
		cout << "  [" << i + 1 << "] " << currentStudent.BorrowedBooks[i].name
			<< " (Code: " << currentStudent.BorrowedBooks[i].Code << ")\n";
	}

	int code;
	cout << "\nEnter book code to cancel borrowing: ";
	cin >> code;

	bool found = false;

	for (int i = 0; i < currentStudent.borrowedCount; i++) {
		if (currentStudent.BorrowedBooks[i].Code == code) {
			cout << "Borrowing cancelled for \"" << currentStudent.BorrowedBooks[i].name << "\".\n";

			for (int j = i; j < currentStudent.borrowedCount - 1; j++) {
				currentStudent.BorrowedBooks[j] = currentStudent.BorrowedBooks[j + 1];
			}
			currentStudent.borrowedCount--;
			found = true;

			for (int k = 0; k < bookCount; k++) {
				if (books[k].Code == code) {
					books[k].available = true;
					break;
				}
			}
			break;
		}
	}

	if (!found) {
		cout << "No matching borrowed book found with that code.\n";
	}

	saveBooksToFile(books, bookCount);
	cout << "\nPress Enter to exit...";
	cin.ignore();
	cin.get();
}

// log in as a student 
bool studentlogin(student stud[], int Size)
{

	const int MAX_ATTEMPTS = 3;
	int attempts = 0;
	string studentname, pass;
	int studentid;
	loggedIn = false;

	while (attempts < MAX_ATTEMPTS)
	{
		cout << "\t\t\t\t ================ Login =============== " << endl;
		cout << "Enter name: ";
		getline(cin, studentname);
		cout << "Enter ID: ";
		cin >> studentid;
		cout << "Enter password: ";
		pass = getMaskedPassword();
		for (int i = 0; i < Size; i++) {
			if (studentname == stud[i].name &&
				studentid == stud[i].id &&
				pass == stud[i].password) 
			{
				cout << "\nLogin successful!" << endl;
				return true;
			}
		}
		attempts++;
		cout << "\nLogin failed!";
		if (attempts < MAX_ATTEMPTS)
		{

			cout << " Try again." << endl;

		}
	}
	return false;
}
// 
// edit information as a student 
bool EditStudentInfo(student stud[], int Size)
{
	system("cls");
	cout << "\t\t\t\t ================ Edit Information =============== " << endl;
	int CurrentId, newId;
	string Currentname, NewName;
	bool update = false;

	cout << "Enter current ID: ";
	cin >> CurrentId;

	for (int i = 0; i < size; i++)
	{
		if (stud[i].id == CurrentId)
		{
			cin.ignore();
			cout << "Enter current Name: ";
			getline(cin, Currentname);

			if (stud[i].name == Currentname)
			{
				cout << "Enter New ID: ";
				cin >> newId;
				cin.ignore();
				cout << "Enter New Name: ";
				getline(cin, NewName);
				stud[i].id = newId;
				stud[i].name = NewName;
				cout << "Information updated successfully!" << endl;

				saveStudentsToFile(stud, size);
				return true;
			}
			else
			{
				cout << "Name doesn't match ID!" << endl;
				return false;
			}
		}
	}
	cout << "Student with ID " << CurrentId << " not found!" << endl;
	return false;
};
//
// Return book

bool ReturnBook(student stud[], Book books[], int Size)
{
	int code;
	cout << "\t\t\t\t ================ Return Book =============== " << endl;
	cout << "Enter the code of the book you want to return: ";
	cin >> code;
	bool found = false;

	for (int i = 0; i < size; i++)
	{
		for (int j = 0; j < size; j++) {
			if (stud[i].BorrowedBooks[j].Code == code && stud[i].BorrowedBooks[j].Code != 0) {

				stud[i].BorrowedBooks[j] = { 0, "", "", "", 0, false };


				for (int k = 0; k < size; k++) {
					if (books[k].Code == code) {
						books[k].available = true;
						break;
					}
				}
				saveBooksToFile(books, bookCount);
				cout << "Book returned successfully!" << endl;
				return true;
			}
		}
	}

	cout << "You haven't borrowed this book." << endl;
	return false;
}
//
// view book for student 

void viewbook()
{

	for (int j = 0; j < bookCount; j++)
	{
		cout << "Code     : " << books[j].Code << endl;
		cout << "Name     : " << books[j].name << endl;
		cout << "Category : " << books[j].category << endl;
		cout << "Author   : " << books[j].Author << endl;
		cout << "Edition  : " << books[j].edition << endl;
		cout << "Rating   : " << books[j].totalRatings << endl;
		cout << "Available: " << (books[j].available ? "No" : "Yes") << endl;
		cout << "--------------------------\n";
	}
}

bool caseInsensitiveCharCompare(char c1, char c2)
{
	return tolower(c1) == tolower(c2);
}

void borrowBook(student* loggedInStudent)
{
	system("cls");

	cout << "\t\t\t\t======== BORROW A BOOK ========\n";
	if (loggedInStudent->borrowedCount >= 5) {
		cout << "\nYou have reached your maximum borrowing limit (5 books).\n";
		cout << "Press Enter to continue...";
		cin.ignore();
		cin.get();
		return;
	}

	string searchInput;
	cout << "Enter book name or ID to borrow: ";
	if (cin.peek() == '\n') cin.ignore();
	getline(cin, searchInput);
	bool bookFound = false;
	int foundIndex = -1;
	for (int i = 0; i < bookCount; i++)
	{
		bool titleMatch = search(books[i].name.begin(), books[i].name.end(),
			searchInput.begin(), searchInput.end(),
			caseInsensitiveCharCompare) != books[i].name.end();
		bool idMatch = (to_string(books[i].Code) == searchInput);

		if (titleMatch || idMatch)
		{
			bookFound = true;
			foundIndex = i;
			break;
		}
	}

	if (!bookFound)
	{
		cout << "\nBook not found!\n";
		cout << "Press Enter to continue...";
		cin.get();
		return;
	}
	Book& targetBook = books[foundIndex];

	if (!targetBook.available)
	{
		cout << "\n" << targetBook.name << " is already borrowed.\n";
		cout << "Press Enter to continue...";
		cin.get();
		return;
	}
	cout << "\nBOOK FOUND:\n";
	cout << "Title: " << targetBook.name << "\n";
	cout << "Author: " << targetBook.Author << "\n";
	cout << "Available: Yes\n\n";
	cout << "Confirm borrow? (y/n): ";
	char confirm;
	cin >> confirm;
	cin.ignore();

	if (tolower(confirm) == 'y')
	{
		loggedInStudent->BorrowedBooks[loggedInStudent->borrowedCount] = targetBook;
		loggedInStudent->borrowedCount++;
		targetBook.available = false;
		saveStudentsToFile(students, studentCount);
		saveBooksToFile(books, bookCount);

		cout << "\nBook borrowed successfully!\n";
	}
	else
	{
		cout << "\nBorrow cancelled.\n";
	}

	cout << "Press Enter to continue...";
	cin.get();
}


void DisplayBorrowedBooks(const student& stud)
{
	system("cls");
	cout << "\t\t\t\t ================ Borrowed Books =============== " << endl;
	cout << "STUDENT DETAILS:\n";
	cout << "-------------------------------------\n";
	cout << "ID: " << stud.id << "\n";
	cout << "Name: " << stud.name << "\n";
	cout << "Books Borrowed: " << stud.borrowedCount << "/" << studentCount << "\n";


	cout << "Rating: ";
	printf("%.1f", stud.rating);
	cout << "/5.0\n";

	cout << "-------------------------------------\n\n";

	if (stud.borrowedCount == 0)
	{
		cout << "No books currently borrowed.\n";
	}
	else
	{
		cout << "CURRENTLY BORROWED BOOKS:\n";
		cout << "-------------------------------------\n";

		for (int i = 0; i < stud.borrowedCount; i++)
		{
			const Book& book = stud.BorrowedBooks[i];
			cout << "  " << i + 1 << ". " << book.name << "\n";
			cout << "     Author: " << book.Author << "\n";
			cout << "     Category: " << book.category << "\n";
			cout << "     Edition: " << book.edition << "\n";
			cout << "     Status: " << (book.available ? "Available" : "Checked Out") << "\n";

			if (i < stud.borrowedCount - 1) {
				cout << "     -------------------------\n";
			}
		}
	}

	cout << "\n====================================\n";
	cout << "Press Enter to return to menu...";
	cin.ignore();
	cin.get();

}

void RateBook(Book books[], int totalBooks)
{
	system("cls");
	cout << "\t\t\t\t ================ Rate Book =============== " << endl;
	cout << "\t\t\t\t =========== Available Books ====== " << endl;
	for (int i = 0; i < totalBooks; i++)
	{
		cout << "[" << i + 1 << "] " << books[i].name
			<< " by " << books[i].Author
			<< " (Current Rating: " << books[i].totalRatings << "/5)\n";
	}
	int bookIndex = -1;
	string searchTerm;
	cout << "\nEnter book name or code to rate: ";
	cin >> searchTerm;
	for (int i = 0; i < totalBooks; i++)
	{
		string lowerBookName = books[i].name;
		transform(lowerBookName.begin(), lowerBookName.end(), lowerBookName.begin(), ::tolower);
		string lowerSearch = searchTerm;
		transform(lowerSearch.begin(), lowerSearch.end(), lowerSearch.begin(), ::tolower);

		if (lowerBookName.find(lowerSearch) != string::npos ||
			to_string(books[i].Code) == searchTerm) {
			bookIndex = i;
			break;
		}
	}
	if (bookIndex == -1)
	{
		cout << "\nBook not found!\n";
		cout << "Press Enter to continue.";
		cin.get();
		return;
	}
	float rating;
	while (true)
	{
		cout << "\nEnter your rating (1-5) for \"" << books[bookIndex].name << "\": ";
		cin >> rating;
		if (rating < 1 || rating > 5)
		{
			cout << "Rating must be between 1 and 5. Try again.\n";
		}
		else
		{
			break;
		}
	}

	books[bookIndex].totalRatings = (books[bookIndex].totalRatings + rating) / 2;

	cout << "\nThank you for rating \"" << books[bookIndex].name << "\" with " << rating << " stars!\n";
	saveBooksToFile(books, totalBooks);
}



string generatePassword(int length)
{
	const string uppercase = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	const string lowercase = "abcdefghijklmnopqrstuvwxyz";
	const string digits = "0123456789";
	const string symbols = "!@#$%^&*";

	string allChars = uppercase + lowercase + digits + symbols;
	string password;

	srand(time(0));

	for (int i = 0; i < length; i++)
	{
		password += allChars[rand() % allChars.length()];
	}
	return password;
}

void ChangePassword(student& s)
{
	system("cls");
	int choice;
	cout << "\t\t\t\t ================ Change password =============== " << endl;
	cout << "1. Change Password Manually" << endl;
	cout << "2. Generate a New Random Password" << endl;
	cout << "Enter choice: ";
	cin >> choice;
	cin.ignore();

	if (choice == 1)
	{
		string currentPass, newPass;
		cout << "Enter current password: ";
		currentPass = getMaskedPassword();

		if (currentPass != s.password) {
			cout << "Incorrect password!" << endl;
			cout << "Press Enter to continue...";
			cin.ignore();
			return;
		}

		cout << "Enter new password: ";
		newPass = getMaskedPassword();

		cout << "Confirm new password: ";
		string confirmPass = getMaskedPassword();

		if (newPass != confirmPass) {
			cout << "Passwords don't match!" << endl;
			return;
		}

		s.password = newPass;
		cout << "Password changed successfully!" << endl;
	}
	else if (choice == 2) {
		string newPass = generatePassword(8);
		s.password = newPass;
		cout << "Your new password is: " << newPass << endl;
		cout << "Please remember it!" << endl;
	}
	else {
		cout << "Invalid choice!" << endl;
	}

	saveStudentsToFile(students, studentCount);
	cout << "Press Enter to continue...";
	cin.ignore();

}
//Admin function
bool AdminLogin(Admin& Admin)
{
	system("cls");
	cout << "\t\t\t\t ================ Admin Login =============== " << endl;
	const int maxAttempts = 3;
	int attempts = 0;
	string password, username;
	while (attempts < maxAttempts)
	{
		cout << "Enter username : ";
		cin >> username;
		cout << "Enter password : ";
		password = getMaskedPassword();
		if (Admin.username == username && Admin.password == password)
		{
			cout << "\n Welcome back, " << Admin.username << "!\n";
			return true;

		}
		attempts++;
		if (attempts < maxAttempts)
		{
			cout << "\nIncorrect password, Please try again.\n";
		}
	}
	cout << "\nToo many failed attempts. Access denied.\n";
	return false;
}


void AddBook(Book books[])
{
	system("cls");
	int code, edition;
	string name, category, author;
	cout << "\t\t\t\t ================ Add Book =============== " << endl;
	cout << " Enter Book Code (ID): ";
	cin >> code;
	for (int i = 0; i < bookCount; i++)
	{
		if (books[i].Code == code)
		{
			cout << "A book with this code already exists.\n";
			return;
		}
	}
	cin.ignore();
	cout << "Enter Book Name: ";
	getline(cin, name);
	cout << "Enter Category: ";
	getline(cin, category);
	cout << "Enter Author Name: ";
	getline(cin, author);
	cout << "Enter Edition Number: ";
	cin >> edition;
	books[bookCount].Code = code;
	books[bookCount].name = name;
	books[bookCount].category = category;
	books[bookCount].Author = author;
	books[bookCount].edition = edition;
	books[bookCount].available = true;
	bookCount++;
	saveBooksToFile(books, bookCount);
	cout << "Book added successfully!\n";
}


void editbook(Book book[])
{
	system("cls");
	cout << "\t\t\t\t ================ Edit Book =============== " << endl;
	int count = 0;
	ifstream in("Books.txt");
	if (!in)
	{
		cout << "book not found. ";
		return;
	}
	char comma;
	while (in >> books[count].Code >> comma
		&& getline(in, books[count].name, ',')
		&& getline(in, books[count].category, ',')
		&& getline(in, books[count].Author, ',')
		&& in >> books[count].edition >> comma
		&& in >> books[count].available >> comma
		&& in >> books[count].totalRatings)
	{
		in.ignore();
		count++;
	}

	in.close();
	bookCount = count;
	int search_code;
	cout << "Enter book code to edit :";
	cin >> search_code;
	bool found = false;
	for (int i = 0; i < count; i++)
	{
		if (books[i].Code == search_code)
		{
			found = true;

			cout << "Editing book: " << books[i].name << endl;

			cout << "Enter new name: ";
			cin.ignore();
			getline(cin, books[i].name);

			cout << "Enter new category: ";
			getline(cin, books[i].category);

			cout << "Enter new author : ";
			getline(cin, books[i].Author);

			cout << "Enter number of editions : ";
			cin >> books[i].edition;

			cout << "enter availabillty (1= yes , 0=no) : ";
			cin >> books[i].available;

			cout << "books updated! ";
			break;
		}
	}
	if (!found)
	{
		cout << "Book  not found. ";
	}
	saveBooksToFile(books, bookCount);

}
int searchBook(Book books[])
{
	system("cls");
	char ch;
	string searchInput;
	cout << "\t\t\t\t =============== Search for a Book ================ " << endl;
	cout << "Enter a book name : ";
	cin >> searchInput;
	transform(searchInput.begin(), searchInput.end(), searchInput.begin(), ::tolower);
	bool found = false;
	for (int n = 0; n < bookCount; n++) {
		string bookNameLower = books[n].name;
		transform(bookNameLower.begin(), bookNameLower.end(), bookNameLower.begin(), ::tolower);
		if (bookNameLower.find(searchInput) != string::npos) {
			cout << "\nBook Found: \"" << books[n].name << "\" by " << books[n].Author << endl;
			cout << "Do you want to borrow it? (Y/N): ";
			cin >> ch;
			cin.ignore();
			if (tolower(ch) == 'y')
			{
				borrowBook(students);
				return n;
			}
			else {
				cout << "\nSearch Ended." << endl;
				return -1;
			}
			found = true;
		}
	}

	if (!found) {
		cout << "Book not found!" << endl;
	}
	return -1;
}

// allows admin to view student information

void viewallstudent()
{
	system("cls");
	cout << "\n---------- STUDENTS ----------\n";
	for (int a = 0; a < studentCount; a++)
	{
		cout << "ID       : " << students[a].id << endl;
		cout << "Name     : " << students[a].name << endl;
		cout << "Borrowed : " << students[a].borrowedCount << endl;

		if (students[a].borrowedCount > 0)
		{
			for (int j = 0; j < students[a].borrowedCount; j++)
			{
				cout << students[a].BorrowedBooks[j].Code;
				cout << students[a].BorrowedBooks[j].name;
				if (j < students[a].borrowedCount - 1)
				{
					cout << ", ";
				}
			}
		}
		else {
			cout << "No books borrowed";
		}
		cout << endl;
		cout << "--------------------------" << endl;
	}

}
bool deleteBook(Book Books[], int& BooksCount)
{
	system("cls");
	char choice;
	loadBooksFromFile(Books, bookCount);
	do {
		cout << "\n----- Available Books -----\n";
		for (int i = 0; i < bookCount; i++)
		{
			cout << '[' << i + 1 << "] " << Books[i].name
				<< " by " << Books[i].Author << '\n';
		}

		int ID;
		cout << "\nEnter the code of the book to delete (1-" << bookCount
			<< "), or 0 to cancel: ";
		cin >> ID;
		while (cin.fail() || ID < 0 || ID > bookCount) {
			cin.clear();
			cout << "Invalid input. Please enter a number between 0 and "
				<< bookCount << ": ";
			cin >> ID;
		}

		if (ID == 0) {
			return false;
		}

		int BookToDelete = ID - 1;
		string bookName = Books[BookToDelete].name;
		for (int i = BookToDelete; i < bookCount - 1; i++)
		{
			Books[i] = Books[i + 1];
		}
		bookCount--;

		cout << "Book '" << bookName << "' deleted successfully!\n";
		cout << "Delete another book? (Y/N): ";
		cin >> choice;

	} while (toupper(choice) == 'Y');

	saveBooksToFile(Books, bookCount);
	return true;
}

void AdminLogout(Admin admin)
{
	char confirm;
	system("cls");
	cout << "\n\t\t\t\t=========== ADMIN LOGOUT ==========\n";
	cout << "Are you sure you want to logout? (y/n): ";
	cin >> confirm;
	while (cin.get() != '\n') continue;

	if (tolower(confirm) == 'y')
	{
		cout << "\nLogging out";

		for (int i = 0; i < 3; i++)
		{
			cout << ".";
			cout.flush();


			for (int j = 0; j < 100000000; j++) {}
		}

		admin.loggedIn = false;
		cout << "\n\nYou have been successfully logged out.\n";
		cout << "Press Enter to return to main menu...";
		cin.get();
		system("cls");
	}
	else
	{
		cout << "\nLogout cancelled. Returning to admin menu...\n";
		for (int i = 0; i < 300000000; i++) {}
	}
}


//
//
void saveBooksToFile(Book books[], int& bookCount)
{
	ofstream outFile;
	outFile.open(("Books.txt"));
	for (int i = 0; i < bookCount; i++) {
		outFile << books[i].Code << ","
			<< books[i].name << ","
			<< books[i].category << ","
			<< books[i].Author << ","
			<< books[i].edition << ","
			<< books[i].available << ","
			<< books[i].totalRatings << "\n";
	}
	outFile.close();
}


void loadBooksFromFile(Book books[], int& bookCount)
{
	ifstream inFile;
	inFile.open(("Books.txt"));
	bookCount = 0;
	char comma;
	while (inFile >> books[bookCount].Code >> comma
		&& inFile >> ws && getline(inFile, books[bookCount].name, ',')
		&& getline(inFile, books[bookCount].category, ',')
		&& getline(inFile, books[bookCount].Author, ',')
		&& inFile >> books[bookCount].edition >> comma
		&& inFile >> books[bookCount].available >> comma
		&& inFile >> books[bookCount].totalRatings) {
		inFile.ignore();
		bookCount++;
	}
	inFile.close();
}


void saveStudentsToFile(student students[], int studentCount)
{
	ofstream outFile("students.txt", ios::app);
	outFile.open("students.txt");
	for (int i = 0; i < studentCount; i++)
	{
		outFile << students[i].id << ","
			<< students[i].name << ","
			<< students[i].password << ","
			<< students[i].borrowedCount;
		for (int j = 0; j < students[i].borrowedCount; j++)
		{
			outFile << students[i].BorrowedBooks[j].Code;
			if (j < students[i].borrowedCount - 1)
			{
				outFile << ",";
			}
		}
		outFile << "," << students[i].rating << "\n";
	}

	outFile.close();
}
void loadStudentsFromFile(student students[], int studentcount)
{
	ifstream inFile;
	inFile.open(("students.txt"));
	char comma;
	while (inFile >> students[studentCount].id >> comma
		&& getline(inFile, students[studentCount].name, ',')
		&& getline(inFile, students[studentCount].password, ','))
	{
		students[studentCount].borrowedCount;
		int bookCode;
		while (inFile >> bookCode) {
			students[studentCount].BorrowedBooks[students[studentCount].borrowedCount++].Code = bookCode;
			if (inFile.peek() == ',') inFile >> comma;
			else break;
		}

		studentCount++;
	}
	inFile.close();
}


string getMaskedPassword()
{
	string password;
	char ch;
	char choice;
	bool show = false;
	while (true)
	{
		ch = _getch();

		if (ch == 13) {
			break;
		}
		else if (ch == 8)
		{
			if (!password.empty()) {
				password.pop_back();
				cout << "\b \b";
			}
		}
		else {
			password += ch;
			cout << '*';
		}


		cout.flush();
	}
	cout << endl;
	cout << "Show password ? (y/n): ";
	cin >> choice;
	cin.ignore();
	if (choice == 'y' || choice == 'Y')
	{
		show = true;
		cout << password;
	}

	cout << endl;
	return password;
}
void StudentMenu(student* loggedInStudent)
{
	system("pause");
	int choice = 0;

	do {
		cout << "\t \t \t \t========== WELCOME TO STUDENT MENU ==========" << endl;
		cout << " 1.Edit Information." << endl;
		cout << " 2.Search Book" << endl;
		cout << " 3.view Books." << endl;
		cout << " 4.Return book." << endl;;
		cout << " 5.borrow a book." << endl;
		cout << " 6.Rate a book." << endl;
		cout << " 7.Change password." << endl;
		cout << " 8.Logout." << endl;
		cout << " 9.Return to main." << endl;
		cout << " 10.Exit system." << endl;
		cout << " Enter choice(1-12) :";
		cin >> choice;
		switch (choice)
		{
		case 1:
			EditStudentInfo(students, size);
			break;
		case 2:
			searchBook(books);
			break;
		case 3:
			viewbook();
			break;
		case 4:
			ReturnBook(students, books, size);
			break;
		case 5:
			borrowBook(students);
			break;
		case 6:
			RateBook(books, bookCount);
			break;
		case 7:
			ChangePassword(stud);
			break;
		case 8:
			StudentLogout(stud);
			break;
		case 9:
			system("cls");
			cout << " returning to main menu." << endl;
			cin.ignore();
			cin.get();
			break;
		case 10:
			cout << "Exiting system ........." << endl;
			exit(0);
			break;
		default:
			system("cls");
			cout << " Invaild choice try again!!";
			break;

		}
	} while (choice != 12);

};
void AdminMenu()
{
	int choice = 0;
	do
	{
		cout << "\t\t\t\t ========== Admin Menu ==========" << endl;
		cout << " 1.Edit Book." << endl;
		cout << " 2.Search Book." << endl;
		cout << " 3.Add book." << endl;
		cout << " 4.Delete Book." << endl;
		cout << " 5.View students." << endl;
		cout << " 6.Logout." << endl;
		cout << " 7.Return to main menu." << endl;
		cout << " 8.Exit system." << endl;
		cout << " Enter Choice :";
		cin >> choice;
		switch (choice)
		{
		case 1:
			editbook(books);
			break;
		case 2:
			searchBook(books);
			break;
		case 3:
			AddBook(books);
			break;
		case 4:
			deleteBook(books, bookCount);
			break;
		case 5:
			viewallstudent();
			break;
		case 6:
			AdminLogout(admin);
			return;
		case 7:
			system("cls");
			cout << " returning to main menu." << endl;
			return;
			break;
		case 8:
			cout << "Exiting system " << endl;
			exit(0);
			break;
		default:
			system("cls");
			cout << "Invaild choice try again!!";
			break;
		}

	} while (choice != 8);


};