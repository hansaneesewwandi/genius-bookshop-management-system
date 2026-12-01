#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

struct Book {
	string id;
	string title;
	string author;
	double price;
	int quantity;
};

//Username and Password 
const string validUsername = "admin";
const string validPassword = "12345";

//Function prototypes
void Titlebar(); 
bool login ();
void showMenu();
void availableBooks();
void addBook();
void updateBook();
void deleteBook();
void manageSales();
void viewCompanyDetails();

//Text File 
const string BOOK_FILE = "books.txt";
const string SALES_FILE = "sales.txt";

int main(){	
	login();
	int choice;
	
	do {
		showMenu();
		cout << "\n                                                                Enter your choice: ";
		cin >> choice;
		
		switch (choice) {
			case 1: availableBooks(); break; 
			case 2: addBook(); break;
			case 3: updateBook(); break;
			case 4: deleteBook(); break;
			case 5: manageSales(); break;
			case 6: viewCompanyDetails(); break;
			case 7:
				cout << "\n                                                                          Login Out Successful...\n";
				cout << "\n                                                                   Press [Enter] to retrun login page...";
				cin.ignore();
				cin.get();
				login();
				break;
			case 8: 
				cout << "\n                                                                                 Exiting...\n";
				return 0;
			default: 
				cout << "Invalid chioce. Try again.\n";
				cout << "\n Press [Enter] to try again...";
			cin.ignore();
			cin.get();
			system("cls");
		}
	} while (true);
	
	return 0;
}

//Tilte Bar
void Titlebar(){
	cout << "\n_______________________________________________________________________________________________________________________________________________________________________";
	cout << "_________________________________________________________________________________________________________________________________________________________________________";
	cout << "\n\n                                                                            GENIUS BOOK SHOP                                                                     \n\n";
	cout << "\n_______________________________________________________________________________________________________________________________________________________________________";
	cout << "_________________________________________________________________________________________________________________________________________________________________________\n";
}

//Login 
bool login() {
	string Username , Password;
	system ("cls");
	
	while (true) {
		Titlebar();
		cout << "\n                                                               Enter your Username and Password to proceed.\n";
		cout << "\n                                                                             === LOGIN ===\n";
		cout << "\n                                                                             Username: ";
		cin >> Username;
		cout << "\n                                                                             Password: ";
		cin >> Password;
		system ("cls");
		Titlebar();
		
		if (Username == validUsername && Password == validPassword) {
			cout << "\n\n                                                                  --- Login Successful. Welcom," << Username << "! ---\n";
			cout << "\n                                                                     Press [Enter] to open Main Menu...";
			cin.ignore ();
			cin.get();
			system ("cls");
			break;
		} else {
			cout << "\n\n                                                                       Invalid credentials. Try again. \n";
			cout << "\n                                                                       Press [Enter] to try again...";
			cin.ignore();
			cin.get();
			system ("cls");
		}
	}
	return true;
}

//Main Menu
void showMenu() {
	Titlebar();
	cout << "\n                                                                            === MAIN MENU ===        \n\n";
	cout << "                                                                   | 1. View Available Books Details |\n";
	cout << "                                                                   | 2. Add Book Details             |\n";
	cout << "                                                                   | 3. Update Book Details          |\n";
	cout << "                                                                   | 4. Delete Book Details          |\n";
	cout << "                                                                   | 5. Manage Book Details          |\n";
	cout << "                                                                   | 6. View Company Details         |\n";
	cout << "                                                                   | 7. Logout                       |\n";
	cout << "                                                                   | 8. Exit                         |\n";
}

//Available Books Details 
void availableBooks() {
	ifstream inFile(BOOK_FILE.c_str());
	string line;
	system("cls");
	Titlebar();
	
	cout << "\n                                                                         ===AVAILABLE BOOKS===\n\n";
	bool isEmpty = true;
	
	while (getline(inFile, line)){
		isEmpty = false;
		stringstream ss(line);
		string id, title, author, price, quantity;
		
		getline (ss, id, '|');
		getline (ss, title, '|');
		getline (ss, author, '|');
		getline (ss, price, '|');
		getline (ss, quantity, '|');
		
		cout << "                                                                       Book ID     :" << id << endl;
		cout << "                                                                       Title       :" << title << endl;
		cout << "                                                                       Author      :" << author << endl;
		cout << "                                                                       Price       : Rs. " << price << endl;
		cout << "                                                                       Quantity    :" << quantity << endl;
		cout << "                                              -----------------------------------------------------------------------------------\n\n"; 
	}
	inFile.close();
	
	if (isEmpty) {
		cout << "                                                                       No books available.\n";
	}
	cout << "\n                                                                       Press [Enter] to reture to Main Menu...";
	cin.ignore();
	cin.get();
	system("cls");
}

//Add Book
void addBook() {
	string b_id, b_title, b_author, b_price, b_quantity;
	system("cls");
	Titlebar();
	
	cout << "\n                                                                           === ADD NEW BOOK ===\n\n";
	cin.ignore();
	cout << "                                                                           Book ID     : "; 
	getline (cin, b_id);
	
	cout << "                                                                           Title       : "; 
	getline (cin, b_title);
	
	cout << "                                                                           Author      : "; 
	getline (cin, b_author);
	
	cout << "                                                                           Price       : Rs. "; 
	getline (cin, b_price);
	
	cout << "                                                                           Quantity    : "; 
	getline (cin, b_quantity);
	
	ofstream outFile(BOOK_FILE.c_str(), ios::app);
	outFile << b_id << "|" << b_title << "|" << b_author << "|" << b_price << "|" << b_quantity << "\n";
	outFile.close();
	
	cout << "\n\n                                                                              Book added successfully!\n";
	cout << "\n                                                                        Press [Enter] to return to Main Menu...";
	cin.get();
	system ("cls"); 
}

//Update Book
void updateBook() {
	string id;
	system("cls");
	Titlebar();
	
	cout << "\n                                                                           === UPDATE BOOK ===\n\n";
	cout << "                                                                           Enter Book ID to update   : ";
	cin.ignore();
	getline (cin, id);
	
	if (id.empty()) {
		cout << "\n                                                                Book ID not entered. Returning to main menu...\n";
		cout << "\n                                                                     Press [Enter] to return Main Menu";
		cin.get();
		system("cls");
		return;
	}
	
	ifstream inFile(BOOK_FILE.c_str());
	ofstream tempFile("temp.txt");
	string line;
	bool found = false;
	
	while (getline (inFile, line)) {
		stringstream ss(line);
		string currentId, title, author, price, quantity;
		getline (ss, currentId, '|');
		getline (ss, title, '|');
		getline (ss, author, '|');  
		getline (ss, price, '|');
		getline (ss, quantity);
		
		if (currentId == id) {
			Book b;
			cout << "                                                                           Enter new Title           : ";
			getline (cin, b.title);
			
			cout << "                                                                           Enter new Author          : ";
			getline (cin, b.author);
			
			cout << "                                                                           Enter new Price           : Rs. ";
			if (!(cin >> b.price)) {
				cin.clear();
				while (cin.get() != '\n');
				cin.get();
				system ("cls");
				return;  
			}
			cout << "                                                                           Enter new Quantity        : ";
			if (!(cin >> b.quantity)) {
				cin.clear();
				while (cin.get() != '\n');
				cin.get();
				system("cls");
				return;
			}
			cin.ignore();
			tempFile << id << "|" << b.title << "|" << b.author << "|" << "|" << b.price << "|" << b.quantity << "\n";
			found = true;
		} else {
			tempFile << line << "\n";
		}
}

	inFile.close();
	tempFile.close();
	remove(BOOK_FILE.c_str());
	rename("temp.txt", BOOK_FILE.c_str());
	
	if(found) 
		cout << "\n                                                                             Book update successfully...\n";
	else
		cout << "\n                                                                                   Book ID not found.";

 
	cout << "\n                                                                         Press [Enter] to return Main Menu...";
	cin.get();
	system("cls");
}

//Delete Book 
void deleteBook() {
	string id;
	system ("cls");
	Titlebar();
	cout << "\n                                                                            === DELETE BOOK ===\n";
	cout << "\n                                                                            Enter Book ID to delete    :";
	cin.ignore();
	getline(cin, id);
	
	ifstream inFile(BOOK_FILE.c_str());
	ofstream tempFile("temp.txt");
	string line;
	bool found = false;
	
	while (getline(inFile, line)) {
		stringstream ss(line);
		string currentId;
		getline (ss, currentId, '|');
		
		if (currentId != id) {
			tempFile << line << "\n";
		} else {
			found = true;
		}
	}
	
	inFile.close();
	tempFile.close();
	remove(BOOK_FILE.c_str());
	rename ("temp.txt", BOOK_FILE.c_str());
	
	if (found)
		cout << "\n                                                                                Book delete successfully.\n";
	else
		cout << "\n                                                                                Book ID not found.\n";
		
		cout << "\n                                                                         Press [Enter] to return Main Menu...";
		cin.get();
		system("cls");
}

//Manage Sales 
void manageSales() {
	string bookId;
	int qtySold;
	system ("cls");
	Titlebar();
	cout << "\n                                                                           ===MANAGE SALES ===\n";
	cout << "\n                                                                           Enter Book ID sold    : ";
	cin.ignore();
	getline(cin, bookId);
	
	if (bookId.empty()) {
		cout << "\n                                                             Book ID not enterd. Returning to Main Menu...\n";
		cout << "\n                                                                   Press [Enter] to return Main Menu...";
		cin.get();
		system("cls");
		return;
	}
	
	cout << "\n                                                                           Enter quantity sold   : ";
	if (!(cin >> qtySold)) {
		cin.clear();
		while (cin.get() != '\n');
		cout << "\n                                                          Invalid quantity entered. Returning to Main Menu...\n";
		cout << "\n                                                                 Press [Enter] to return Main Menu...";
		cin.get();
		system("cls");
		return;
	}
	
	cin.ignore(); 
	
	bool bookFound = false;
	bool salesCompleted = false;
	ifstream inFile(BOOK_FILE.c_str());
	ofstream tempFile ("temp.txt");
	string line;
	
	while (getline(inFile, line)) {
		stringstream ss(line);
		string id, title, author, priceStr, quantityStr;
		getline (ss, id, '|');
		getline (ss, title, '|');
		getline (ss, author, '|');
		getline (ss, priceStr, '|');
		getline (ss, quantityStr, '|');
		
		if (id == bookId) {
			bookFound = true;
			int quantity;
			double price;
			stringstream ssQty (quantityStr);
			stringstream ssPrice(priceStr);
			ssQty >> quantity;
			ssPrice >> price;
			
			if (quantity >= qtySold) {
				quantity -= qtySold;
				tempFile << id << "|" << title << "|" << author << "|" << price << "|" << quantity <<"\n";
				
				ofstream salesFile(SALES_FILE.c_str(), ios::app);
				salesFile << id << "|" << qtySold << "\n";
				salesFile.close();
				
				cout << "\n                                                                     Sales recorded and stock update successfully.\n";
			} else {
				cout << "\n                                                                         Not enough stock! Available: " << quantity << "\n";
				tempFile << line << "\n";
			}			
		} else {
			tempFile << line << "\n";
		}
	}
	inFile.close();
	tempFile.close();
	remove(BOOK_FILE.c_str());
	rename("temp.txt", BOOK_FILE.c_str());
	
	if (!bookFound) {
		cout << "\n                                                                                 Book ID not found.\n";
	}
	
	cout << "\n                                                                        Press [Enter] to return Main Menu...";
	cin.get();
	system("cls");
}

//Company Details
void viewCompanyDetails() {
	system("cls");
	Titlebar();
	cout << "\n                                                                         === COMPANY DETAILS ===\n\n";
	cout << "                                                                         Company   : GENIUS BOOKS\n";
	cout << "                                                                         Address   : 45/B, Main Street, Colombo.\n ";
	cout << "                                                                        Phone     : +94 77 569 2587\n";
	cout << "                                                                         Email     : genius@books.lk\n";
	cout << "\n                                                                      Press [Enter] to return Main Menu...";
	cin.ignore();
	cin.get();
	system("cls");
}
