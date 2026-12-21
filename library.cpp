// P03 - Library Management System with Fine Calculator
// Twist T1 (roll 25): the fine doubles after late day 14
// Twist T2 (roll 22): reference books cannot be issued

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <iomanip>
using namespace std;

const int MAX_BOOKS = 500;
const int MAX_MEMBERS = 200;
const int MAX_ISSUES = 2000;
const int MAX_REQUESTS = 200;
const int LOAN_DAYS = 14;      // days a member can keep a book (my assumption)
const int RATE = 5;            // fine in Rs for one late day (my assumption)
const int GRACE_DAYS = 14;     // late days charged at the normal rate after this the fine doubles (Twist 1)

struct Date {
    int day;
    int month;
    int year;
};

struct Book {
    string isbn;
    string title;
    string author;
    int isReference;     // 1 = reference book, 0 = normal book (T2)
    int copies;          // copies on the shelf right now
};

struct Member {
    int id;
    string name;
};

struct Issue {
    string isbn;
    int memberId;
    Date issueDate;
    Date dueDate;
    Date returnDate;    
    int fine;
};

Book books[MAX_BOOKS];
int bookCount = 0;
Member members[MAX_MEMBERS];
int memberCount = 0;
Issue issues[MAX_ISSUES];
int issueCount = 0;