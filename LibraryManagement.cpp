#include <iostream>
#include <string>
using namespace std;

//--------------- Constants ---------------
const int MAX_BORROW = 3;
// --------------- Structs ---------------
struct Book {
    int    id;
    string title;
    string author;
    bool   isBorrowed;
    int    borrowedByMemberId;
    Book*  next;
};

struct Member {
    int     id;
    string  name;
    string  password;
    int     borrowedCount;
    Member* next;
};

struct HistoryNode {
    int         bookId;
    string      bookTitle;
    int         memberId;
    string      memberName;
    string      action;
    HistoryNode* next;
};
// --------------- Global Variables ---------------
Book*        bookHead   = NULL;
Member*      memberHead = NULL;
HistoryNode* top        = NULL;
int bookCounter   = 1;
int memberCounter = 1;

string librarianUsername = "admin";
string librarianPassword = "admin123";
// --------------- Helper: Find Book / Member ---------------
Book* findBookById(int id) {
    Book* temp = bookHead;
    while (temp != NULL) {
        if (temp->id == id){
		
		 return temp;
	}
        temp = temp->next;
    }
    return NULL;
}

Member* findMemberById(int id) {
    Member* temp = memberHead;
    while (temp != NULL) {
        if (temp->id == id) {
		return temp;
	}
        temp = temp->next;
    }
    return NULL;
}
// --------------- Stack: Push History ---------------
void pushHistory(int bookId, string bookTitle,
                 int memberId, string memberName, string action) {
    HistoryNode* newNode = new HistoryNode();
    newNode->bookId      = bookId;
    newNode->bookTitle   = bookTitle;
    newNode->memberId    = memberId;
    newNode->memberName  = memberName;
    newNode->action      = action;
    newNode->next        = top;
    top                  = newNode;
}
// --------------- Preload Sample Data ---------------
void preloadData() {
    // --- Preload Books ---
    string titles[]  = {"The Great Gatsby", "To Kill a Mockingbird",
                        "1984", "Clean Code", "Intro to Algorithms"
                       };
    string authors[] = {"F. Scott Fitzgerald", "Harper Lee",
                        "George Orwell", "Robert C. Martin", "Thomas Cormen"
                       };

    for (int i = 0; i < 5; i++) {
        Book* b = new Book();
        b->id                 = bookCounter++;
        b->title              = titles[i];
        b->author             = authors[i];
        b->isBorrowed         = false;
        b->borrowedByMemberId = 0;
        b->next               = NULL;

        if (bookHead == NULL) {
            bookHead = b;
        } else {
            Book* temp = bookHead;
            while (temp->next != NULL)
			
			 temp = temp->next;
            temp->next = b;
        }
    }

    // --- Preload Members ---
    string names[]     = {"Abebe dereje", "Tigist Haile", "Dawit Bekele"};
    string passwords[] = {"member1", "member2", "member3"};

    for (int i = 0; i < 3; i++) {
        Member* m        = new Member();
        m->id            = memberCounter++;
        m->name          = names[i];
        m->password      = passwords[i];
        m->borrowedCount = 0;
        m->next          = NULL;

        if (memberHead == NULL) {
            memberHead = m;
        } else {
            Member* temp = memberHead;
            while (temp->next != NULL) temp = temp->next;
            temp->next = m;
        }
    }
}
// --------------- LIBRARIAN: Add Book ---------------
void addBook() {
    Book* newBook = new Book();
    newBook->id                 = bookCounter++;
    newBook->isBorrowed         = false;
    newBook->borrowedByMemberId = 0;
    newBook->next               = NULL;

    cout << "\n  Enter Book Title  : ";
    cin.ignore();
    getline(cin, newBook->title);
    cout << "  Enter Author Name : ";
    getline(cin, newBook->author);

    // Duplicate check
    Book* temp = bookHead;
    while (temp != NULL) {
        if (temp->title == newBook->title) {
            cout << "\n  Book with this title already exists.\n";
            bookCounter--;
            delete newBook;
            return;
        }
        temp = temp->next;
    }

    if (bookHead == NULL) {
        bookHead = newBook;
    } else {
        Book* t = bookHead;
        while (t->next != NULL)
		 t = t->next;
        t->next = newBook;
    }
    cout << "\n  Book added successfully! (Book ID: " << newBook->id << ")\n";
}
//  --------------- LIBRARIAN: Delete Book ---------------
void deleteBook() {
    int id;
    cout << "\n  Enter Book ID to delete: ";
    cin >> id;

    if (bookHead == NULL) {
        cout << "\n  No books has to delete.\n";
        return;
    }

    if (bookHead->id == id) {
        if (bookHead->isBorrowed) {
            cout << "\n  Cannot delete a currently borrowed book.\n";
            return;
        }
        Book* temp = bookHead;
        bookHead   = bookHead->next;
        delete temp;
        cout << "\n  Book deleted successfully.\n";
        return;
    }

    Book* prev = bookHead;
    Book* curr = bookHead->next;
    while (curr != NULL) {
        if (curr->id == id) {
            if (curr->isBorrowed) {
                cout << "\n  Cannot delete a currently borrowed book.\n";
                return;
            }
            prev->next = curr->next;
            delete curr;
            cout << "\n  Book deleted successfully.\n";
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    cout << "\n  Book ID not found.\n";
}
//  --------------- LIBRARIAN: Add Member ---------------
void addMember() {
    Member* newMember    = new Member();
    newMember->id        = memberCounter++;
    newMember->borrowedCount = 0;
    newMember->next      = NULL;

    cout << "\n  Enter Member Name   : ";
    cin.ignore();
    getline(cin, newMember->name);
    cout << "  Set Member Password : ";
    cin >> newMember->password;

    if (memberHead == NULL) {
        memberHead = newMember;
    } else {
        Member* temp = memberHead;
        while (temp->next != NULL){
		
		 temp = temp->next;
	}
        temp->next = newMember;
    }
    cout << "\n  Member added! (ID: " << newMember->id
         << ", Password: " << newMember->password << ")\n";
}
//  --------------- LIBRARIAN: Delete Member ---------------
void deleteMember() {
    int id;
    cout << "\n  Enter Member ID to delete: ";
    cin >> id;

    if (memberHead == NULL) {
        cout << "\n  No members to delete.\n";
        return;
    }

    Book* b = bookHead;
    while (b != NULL) {
        if (b->isBorrowed && b->borrowedByMemberId == id) {
            cout << "\n  Cannot delete. Member still has borrowed books.\n";
            return;
        }
        b = b->next;
    }

    if (memberHead->id == id) {
        Member* temp = memberHead;
        memberHead   = memberHead->next;
        delete temp;
        cout << "\n  Member deleted successfully.\n";
        return;
    }

    Member* prev = memberHead;
    Member* curr = memberHead->next;
    while (curr != NULL) {
        if (curr->id == id) {
            prev->next = curr->next;
            delete curr;
            cout << "\n  Member deleted successfully.\n";
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    cout << "\n  Member ID not found.\n";
}
//  --------------- LIBRARIAN: View All Books ---------------
void viewAllBooks() {
    if (bookHead == NULL) {
        cout << "\n  No books in the library.\n";
        return;
    }
    cout << "\n  =======================================================\n";
    cout << "                LIBRARY BOOK COLLECTION\n";
    cout << "  =======================================================\n";
    cout << "  ID | Title                   | Author            | Status\n";
    cout << "  ---|-------------------------|-------------------|----------\n";
    Book* temp = bookHead;
    while (temp != NULL) {
        string status = temp->isBorrowed ? "Borrowed" : "Available";
        cout << "  " << temp->id << "  | " << temp->title
             << " | " << temp->author << " | " << status;
        if (temp->isBorrowed) {
            Member* m = findMemberById(temp->borrowedByMemberId);
            if (m) 
			cout << " (by " << m->name << ")";
        }
        cout << "\n";
        temp = temp->next;
    }
    cout << "  =======================================================\n";
}
//  --------------- LIBRARIAN: View All Members ---------------
void viewAllMembers() {
    if (memberHead == NULL) {
        cout << "\n  No members registered.\n";
        return;
    }
    cout << "\n  =======================================================\n";
    cout << "                   REGISTERED MEMBERS\n";
    cout << "  =======================================================\n";
    cout << "  ID | Name               | Borrowed | Books\n";
    cout << "  ---|--------------------|---------|-----------------------\n";
    Member* temp = memberHead;
    while (temp != NULL) {
        cout << "  " << temp->id << "  | " << temp->name
             << " | " << temp->borrowedCount << "/" << MAX_BORROW << "     | ";
        Book* b = bookHead;
        bool has = false;
        while (b != NULL) {
            if (b->isBorrowed && b->borrowedByMemberId == temp->id) {
                cout << "[" << b->id << "]" << b->title << "  ";
                has = true;
            }
            b = b->next;
        }
        if (!has) 
		cout << "None";
        cout << "\n";
        temp = temp->next;
    }
    cout << "  =======================================================\n";
}
//  --------------- LIBRARIAN: Search Books ---------------
void searchBooks() {
    int choice;
    cout << "\n  Search by:\n  [1] Book ID\n  [2] Title\n  Enter choice: ";
    cin >> choice;

    Book* temp = bookHead;
    bool  found = false;

    if (choice == 1) {
        int id;
        cout << "  Enter Book ID: ";
        cin >> id;
        while (temp != NULL) {
            if (temp->id == id) {
                found = true;
                break;
            }
            temp = temp->next;
        }
    } else if (choice == 2) {
        string title;
        cout << "  Enter Book Title: ";
        cin.ignore();
        getline(cin, title);
        while (temp != NULL) {
            if (temp->title == title) {
                found = true;
                break;
            }
            temp = temp->next;
        }
    }
    else {
    	cout<<"invalid choice please choice properly ! \n";
	}

    if (found) {
        string status = temp->isBorrowed ? "Borrowed" : "Available";
        cout << "\n  Book Found!\n";
        cout << "  ID     : " << temp->id     << "\n";
        cout << "  Title  : " << temp->title  << "\n";
        cout << "  Author : " << temp->author << "\n";
        cout << "  Status : " << status        << "\n";
        if (temp->isBorrowed) {
            Member* m = findMemberById(temp->borrowedByMemberId);
            if (m) cout << "  Borrowed by: " << m->name << "\n";
        }
    } else cout << "\n  Book not found.\n";
}
//  --------------- LIBRARIAN: Search Members ---------------
void searchMembers() {
    int choice;
    cout << "\n  Search by:\n  [1] Member ID\n  [2] Name\n  Enter choice: ";
    cin >> choice;

    Member* temp = memberHead;
    bool    found = false;

    if (choice == 1) {
        int id;
        cout << "  Enter Member ID: ";
        cin >> id;
        while (temp != NULL) {
            if (temp->id == id) {
                found = true;
                break;
            }
            temp = temp->next;
        }
    } else if (choice== 2) {
        string name;
        cout << "  Enter Member Name: ";
        cin.ignore();
        getline(cin, name);
        while (temp != NULL) {
            if (temp->name == name) {
                found = true;
                break;
            }
            temp = temp->next;
        }
    }
    else {
    	cout<<"invalid choice please insert properly ! \n";
	}

    if (found) {
        cout << "\n  Member Found!\n";
        cout << "  ID            : " << temp->id            << "\n";
        cout << "  Name          : " << temp->name          << "\n";
        cout << "  Borrow Count  : " << temp->borrowedCount << "/" << MAX_BORROW << "\n";
        cout << "  Borrowed Books: ";
        Book* b = bookHead;
        bool has = false;
        while (b != NULL) {
            if (b->isBorrowed && b->borrowedByMemberId == temp->id) {
                cout << "\n    - [" << b->id << "] " << b->title;
                has = true;
            }
            b = b->next;
        }
        if (!has) cout << "None";
        cout << "\n";
    } else cout << "\n  Member not found.\n";
}
//  --------------- LIBRARIAN: Borrow Book for Member ---------------
void borrowBookForMember() {
    int memberId, bookId;
    cout << "\n  Enter Member ID : ";
    cin >> memberId;
    Member* member = findMemberById(memberId);
    if (!member) {
        cout << "\n  Member not found.\n";
        return;
    }

    if (member->borrowedCount >= MAX_BORROW) {
        cout << "\n  Borrow limit reached! "
             << member->name << " can only borrow "
             << MAX_BORROW << " books at a time.\n";
        return;
    }

    cout << "  Enter Book ID   : ";
    cin >> bookId;
    Book* book = findBookById(bookId);
    if (!book)         {
        cout << "\n  Book not found.\n";
        return;
    }
    if (book->isBorrowed) {
        cout << "\n  This book is already borrowed.\n";
        return;
    }

    book->isBorrowed         = true;
    book->borrowedByMemberId = memberId;
    member->borrowedCount++;
    pushHistory(book->id, book->title, member->id, member->name, "Borrowed");
    cout << "\n  \"" << book->title << "\" borrowed for "
         << member->name << ". ("
         << member->borrowedCount << "/" << MAX_BORROW << " books)\n";
}
//  --------------- MEMBERS : Return Book for LIBRARIANS ---------------
void returnBookForMember() {
    int memberId, bookId;
    cout << "\n  Enter Member ID : ";
    cin >> memberId;
    Member* member = findMemberById(memberId);
    if (!member) {
        cout << "\n  Member not found.\n";
        return;
    }

    cout << "  Enter Book ID   : ";
    cin >> bookId;
    Book* book = findBookById(bookId);
    if (!book) {
        cout << "\n  Book not found.\n";
        return;
    }

    if (!book->isBorrowed || book->borrowedByMemberId != memberId) {
        cout << "\n  This book was not borrowed by this member.\n";
        return;
    }

    book->isBorrowed         = false;
    book->borrowedByMemberId = 0;
    member->borrowedCount--;
    pushHistory(book->id, book->title, member->id, member->name, "Returned");
    cout << "\n  \"" << book->title << "\" returned by " << member->name << ".\n";
}
//  --------------- LIBRARIAN: View History ---------------
void viewHistory() {
    if (top == NULL) {
        cout << "\n  No borrowing history.\n";
        return;
    }
    cout << "\n  =======================================================\n";
    cout << "           BORROWING HISTORY  (Latest First)\n";
    cout << "  =======================================================\n";
    cout << "  BID | Title                | Member          | Action\n";
    cout << "  ----|----------------------|-----------------|----------\n";
    HistoryNode* temp = top;
    while (temp != NULL) {
        cout << "  " << temp->bookId << "   | " << temp->bookTitle
             << " | " << temp->memberName << " | " << temp->action << "\n";
        temp = temp->next;
    }
    cout << "  =======================================================\n";
}
//  --------------- LIBRARIAN: Change Password ---------------
void librarianChangePassword() {
    string current, newPass, confirm;
    cout << "\n  Enter Current Password : ";
    cin >> current;
    if (current != librarianPassword) {
        cout << "\n  Incorrect current password.\n";
        return;
    }
    cout << "  Enter New Password     : ";
    cin >> newPass;
    cout << "  Confirm New Password   : ";
    cin >> confirm;
    if (newPass != confirm) {
        cout << "\n  Passwords do not match.\n";
        return;
    }
    librarianPassword = newPass;
    cout << "\n  Password changed successfully!\n";
}
//  --------------- MEMBER: View All Books ---------------
void memberViewAllBooks() {
    if (bookHead == NULL) {
        cout << "\n  No books available.\n";
        return;
    }
    cout << "\n  =======================================================\n";
    cout << "                      ALL BOOKS\n";
    cout << "  =======================================================\n";
    cout << "  ID | Title                   | Author            | Status\n";
    cout << "  ---|-------------------------|-------------------|----------\n";
    Book* temp = bookHead;
    while (temp != NULL) {
        string status = temp->isBorrowed ? "Borrowed" : "Available";
        cout << "  " << temp->id << "  | " << temp->title
             << " | " << temp->author << " | " << status << "\n";
        temp = temp->next;
    }
    cout << "  =======================================================\n";
}
//  --------------- MEMBER: Search Book ---------------
void memberSearchBook() {
    int choice;
    cout << "\n  Search by:\n  [1] Book ID\n  [2] Title\n  Enter choice: ";
    cin >> choice;

    Book* temp = bookHead;
    bool found = false;
    if (choice == 1) {
        int id;
        cout << "  Enter Book ID: ";
        cin >> id;
        while (temp != NULL) {
            if (temp->id == id) {
                found = true;
                break;
            }
            temp = temp->next;
        }
    } else if (choice == 2 ) {
        string title;
        cout << "  Enter Title: ";
        cin.ignore();
        getline(cin, title);
        while (temp != NULL) {
            if (temp->title == title) {
                found = true;
                break;
            }
            temp = temp->next;
        }
    }

	 else {
    	cout<<"invalid choice please choice properly ! \n";
	}

    if (found) {
        string status = temp->isBorrowed ? "Borrowed" : "Available";
        cout << "\n  Book Found!\n";
        cout << "  ID     : " << temp->id     << "\n";
        cout << "  Title  : " << temp->title  << "\n";
        cout << "  Author : " << temp->author << "\n";
        cout << "  Status : " << status        << "\n";
    } else cout << "\n  Book not found.\n";
}
//  --------------- MEMBER: View My Borrowed Books ---------------
void memberViewBorrowedBooks(int memberId) {
    Member* me = findMemberById(memberId);
    cout << "\n  =======================================================\n";
    cout << "                 YOUR BORROWED BOOKS\n";
    cout << "  =======================================================\n";
    cout << "  Borrowed: " << me->borrowedCount << "/" << MAX_BORROW << "\n\n";
    Book* temp = bookHead;
    bool found = false;
    while (temp != NULL) {
        if (temp->isBorrowed && temp->borrowedByMemberId == memberId) {
            cout << "  [" << temp->id << "] " << temp->title
                 << " - " << temp->author << "\n";
            found = true;
        }
        temp = temp->next;
    }
    if (!found) cout << "  You have no borrowed books.\n";
    cout << "  =======================================================\n";
}
//  --------------- MEMBER: View My Profile ---------------
void memberViewProfile(int memberId) {
    Member* me = findMemberById(memberId);
    cout << "\n  =======================================================\n";
    cout << "                    MY PROFILE\n";
    cout << "  =======================================================\n";
    cout << "  ID           : " << me->id            << "\n";
    cout << "  Name         : " << me->name          << "\n";
    cout << "  Borrow Limit : " << me->borrowedCount
         << " / " << MAX_BORROW << " books\n";
    cout << "  =======================================================\n";
}
//  --------------- MEMBER: Change Password ---------------
void memberChangePassword(int memberId) {
    Member* me = findMemberById(memberId);
    string current, newPass, confirm;
    cout << "\n  Enter Current Password : ";
    cin >> current;
    if (current != me->password) {
        cout << "\n  Incorrect current password.\n";
        return;
    }
    cout << "  Enter New Password     : ";
    cin >> newPass;
    cout << "  Confirm New Password   : ";
    cin >> confirm;
    if (newPass != confirm) {
        cout << "\n  Passwords do not match.\n";
        return;
    }
    me->password = newPass;
    cout << "\n  Password changed successfully!\n";
}
//  --------------- MENU ---------------
void librarianMenu() {
    int choice;
    cout << "\n  Welcome, Librarian!\n";
    do {
        cout << "\n  =========== LIBRARIAN MENU ===========\n";
        cout << "  [1]  Add Book\n";
        cout << "  [2]  Delete Book\n";
        cout << "  [3]  Add Member\n";
        cout << "  [4]  Delete Member\n";
        cout << "  [5]  View All Books\n";
        cout << "  [6]  View All Members\n";
        cout << "  [7]  Search Books\n";
        cout << "  [8]  Search Members\n";
        cout << "  [9]  Borrow Book for Member\n";
        cout << "  [10] Return Book for Member\n";
        cout << "  [11] View Borrow History\n";
        cout << "  [12] Change Password\n";
        cout << "  [0]  Logout\n";
        cout << "  ======================================\n";
        cout << "  Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            addBook();
            break;
        case 2:
            deleteBook();
            break;
        case 3:
            addMember();
            break;
        case 4:
            deleteMember();
            break;
        case 5:
            viewAllBooks();
            break;
        case 6:
            viewAllMembers();
            break;
        case 7:
            searchBooks();
            break;
        case 8:
            searchMembers();
            break;
        case 9:
            borrowBookForMember();
            break;
        case 10:
            returnBookForMember();
            break;
        case 11:
            viewHistory();
            break;
        case 12:
            librarianChangePassword();
            break;
        case 0:
            cout << "\n  Logged out.\n";
            break;
        default:
            cout << "\n  Invalid choice.\n";
        }
    } while (choice!=0);
}

void memberMenu(int memberId) {
    Member* member = findMemberById(memberId);
    int choice;
    cout << "\n  Welcome, " << member->name << "!\n";
   do {
        cout << "\n  =========== MEMBER MENU ===========\n";
        cout << "  [1] View All Books\n";
        cout << "  [2] Search a Book\n";
        cout << "  [3] View My Borrowed Books\n";
        cout << "  [4] View My Profile\n";
        cout << "  [5] Change Password\n";
        cout << "  [0] Logout\n";
        cout << "  ===================================\n";
        cout << "  Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            memberViewAllBooks();
            break;
        case 2:
            memberSearchBook();
            break;
        case 3:
            memberViewBorrowedBooks(memberId);
            break;
        case 4:
            memberViewProfile(memberId);
            break;
        case 5:
            memberChangePassword(memberId);
            break;
        case 0:
            cout << "\n  Logged out.\n";
            break;
        default:
            cout << "\n  Invalid choice.\n";
        }
    } while (choice!=0);
}
//  --------------- LOGIN SCREEN ---------------
void loginScreen() {
    int choice;
    do {
        cout << "\n  =============================================\n";
        cout << "      LIBRARY BOOK MANAGEMENT SYSTEM\n";
        cout << "      Using Linked List and Stack in C++\n";
        cout << "  =============================================\n";

        // Show demo credentials
        cout << "\n  --- DEMO CREDENTIALS ---\n";
        cout << "  Librarian  : admin / admin123\n";
        cout << "  Member 1   : ID=1, Pass=member1  (Abebe Kebede)\n";
        cout << "  Member 2   : ID=2, Pass=member2  (Tigist Haile)\n";
        cout << "  Member 3   : ID=3, Pass=member3  (Dawit Bekele)\n";
        cout << "  ------------------------\n";

        cout << "\n  [1] Librarian Login\n";
        cout << "  [2] Member Login\n";
        cout << "  [0] Exit\n";
        cout << "  =============================================\n";
        cout << "  Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            string username, password;
            cout << "\n  Username : ";
            cin >> username;
            cout << "  Password : ";
            cin >> password;

            if (username == librarianUsername && password == librarianPassword)
                librarianMenu();
            else
                cout << "\n  Invalid credentials.\n";

        } else if (choice == 2) {
            int    id;
            string password;
            cout << "\n  Member ID : ";
            cin >> id;
            cout << "  Password  : ";
            cin >> password;

            Member* member = findMemberById(id);
            if (member != NULL && member->password == password)
                memberMenu(id);
            else
                cout << "\n  Invalid Member ID or Password.\n";

        } else if (choice == 0) {
            cout << "\n  Goodbye!\n\n";
        } else {
            cout << "\n  Invalid choice.\n";
        }

    } while (choice!=0);
}
//  --------------- MAIN ---------------
int main() {
    preloadData();
    loginScreen();
    return 0;
}