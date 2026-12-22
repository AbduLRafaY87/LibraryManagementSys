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


bool isNumber(string s) {
    if (s.empty() || s.size() > 9) {
        return false;
    }
    for (unsigned i = 0; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') {
            return false;
        }
    }
    return true;
}

int readInt(string prompt, int low, int high) {
    string text;
    while (true) {
        cout << prompt;
        if (!getline(cin, text)) {
            exit(0);
        }
        if (isNumber(text)) {
            int value = atoi(text.c_str());
            if (value >= low && value <= high) {
                return value;
            }
        }
        cout << "Invalid input. Enter a number from " << low << " to " << high << ".\n";
    }
}

string readLine(string prompt) {
    string text;
    while (true) {
        cout << prompt;
        if (!getline(cin, text)) {
            exit(0);
        }
        if (!text.empty() && text.find('|') == string::npos) {
            return text;
        }
        cout << "Text cannot be empty or contain '|'.\n";
    }
}

string toLower(string s) {
    for (unsigned i = 0; i < s.size(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] + 32;
        }
    }
    return s;
}

//date handling

bool isLeap(int year) {
    if (year % 400 == 0) {
        return true;
    }
    if (year % 100 == 0) {
        return false;
    }
    if (year % 4 == 0) {
        return true;
    }
    return false;
}

int daysInMonth(int month, int year) {
    if (month == 2 && isLeap(year)) {
        return 29;
    }
    int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return days[month - 1];
}

bool isValidDate(Date d) {
    if (d.year < 2000 || d.year > 2100) {
        return false;
    }
    if (d.month < 1 || d.month > 12) {
        return false;
    }
    if (d.day < 1 || d.day > daysInMonth(d.month, d.year)) {
        return false;
    }
    return true;
}

int toDays(Date d) {
    int total = 0;
    for (int y = 2000; y < d.year; y++) {
        if (isLeap(y)) {
            total = total + 366;
        } else {
            total = total + 365;
        }
    }
    for (int m = 1; m < d.month; m++) {
        total = total + daysInMonth(m, d.year);
    }
    return total + d.day;
}

Date addDays(Date d, int n) {
    for (int i = 0; i < n; i++) {
        d.day++;
        if (d.day > daysInMonth(d.month, d.year)) {
            d.day = 1;
            d.month++;
        }
        if (d.month > 12) {
            d.month = 1;
            d.year++;
        }
    }
    return d;
}

Date makeDate(int day, int month, int year) {
    Date d;
    d.day = day;
    d.month = month;
    d.year = year;
    return d;
}

Date readDate(string label) {
    Date d;
    while (true) {
        cout << label << "\n";
        d.day = readInt("  Day: ", 1, 31);
        d.month = readInt("  Month: ", 1, 12);
        d.year = readInt("  Year: ", 2000, 2100);
        if (isValidDate(d)) {
            return d;
        }
        cout << "That date does not exist. Try again.\n";
    }
}

string dateText(Date d) {
    string text = "";
    if (d.day < 10) {
        text = text + "0";
    }
    text = text + to_string(d.day) + "-";
    if (d.month < 10) {
        text = text + "0";
    }
    text = text + to_string(d.month) + "-" + to_string(d.year);
    return text;
}

void printDate(Date d) {
    cout << dateText(d);
}

// twist 1

int calcFine(int lateDays) {
    if (lateDays <= 0) {
        return 0;
    }
    if (lateDays <= GRACE_DAYS) {
        return lateDays * RATE;
    }
    int normalPart = GRACE_DAYS * RATE;
    int doublePart = (lateDays - GRACE_DAYS) * 2 * RATE;
    return normalPart + doublePart;
}


// binary search

int findBook(string isbn) {
    int low = 0;
    int high = bookCount - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (books[mid].isbn == isbn) {
            return mid;
        }
        if (books[mid].isbn < isbn) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

int findMember(int id) {
    for (int i = 0; i < memberCount; i++) {
        if (members[i].id == id) {
            return i;
        }
    }
    return -1;
}