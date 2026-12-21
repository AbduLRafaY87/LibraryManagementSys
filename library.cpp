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


// cuts a line at every | 
int splitLine(string line, string parts[], int maxParts) {
    int count = 0;
    string piece = "";
    for (unsigned i = 0; i < line.size(); i++) {
        if (line[i] == '|') {
            if (count < maxParts) {
                parts[count] = piece;
                count++;
            }
            piece = "";
        } else {
            piece = piece + line[i];
        }
    }
    if (count < maxParts) {
        parts[count] = piece;
        count++;
    }
    return count;
}

void saveBooks() {
    ofstream out("books.txt");
    for (int i = 0; i < bookCount; i++) {
        out << books[i].isbn << "|" << books[i].title << "|" << books[i].author << "|"
            << books[i].isReference << "|" << books[i].copies << "\n";
    }
}

void saveMembers() {
    ofstream out("members.txt");
    for (int i = 0; i < memberCount; i++) {
        out << members[i].id << "|" << members[i].name << "\n";
    }
}

void saveIssues() {
    ofstream out("issues.txt");
    for (int i = 0; i < issueCount; i++) {
        out << issues[i].isbn << "|" << issues[i].memberId << "|"
            << issues[i].issueDate.day << "|" << issues[i].issueDate.month << "|" << issues[i].issueDate.year << "|"
            << issues[i].dueDate.day << "|" << issues[i].dueDate.month << "|" << issues[i].dueDate.year << "|"
            << issues[i].returnDate.day << "|" << issues[i].returnDate.month << "|" << issues[i].returnDate.year << "|"
            << issues[i].fine << "\n";
    }
}

void saveAll() {
    saveBooks();
    saveMembers();
    saveIssues();
}

void loadBooks() {
    ifstream in("books.txt");      // if the file does not exist yet, nothing is loaded
    string line;
    string parts[12];
    while (bookCount < MAX_BOOKS && getline(in, line)) {
        int n = splitLine(line, parts, 12);
        if (n == 5) {              // lines with the wrong number of fields are skipped
            books[bookCount].isbn = parts[0];
            books[bookCount].title = parts[1];
            books[bookCount].author = parts[2];
            books[bookCount].isReference = atoi(parts[3].c_str());
            books[bookCount].copies = atoi(parts[4].c_str());
            bookCount++;
        }
    }
}

void loadMembers() {
    ifstream in("members.txt");
    string line;
    string parts[12];
    while (memberCount < MAX_MEMBERS && getline(in, line)) {
        int n = splitLine(line, parts, 12);
        if (n == 2) {
            members[memberCount].id = atoi(parts[0].c_str());
            members[memberCount].name = parts[1];
            memberCount++;
        }
    }
}

void loadIssues() {
    ifstream in("issues.txt");
    string line;
    string parts[12];
    while (issueCount < MAX_ISSUES && getline(in, line)) {
        int n = splitLine(line, parts, 12);
        if (n == 12) {
            issues[issueCount].isbn = parts[0];
            issues[issueCount].memberId = atoi(parts[1].c_str());
            issues[issueCount].issueDate = makeDate(atoi(parts[2].c_str()), atoi(parts[3].c_str()), atoi(parts[4].c_str()));
            issues[issueCount].dueDate = makeDate(atoi(parts[5].c_str()), atoi(parts[6].c_str()), atoi(parts[7].c_str()));
            issues[issueCount].returnDate = makeDate(atoi(parts[8].c_str()), atoi(parts[9].c_str()), atoi(parts[10].c_str()));
            issues[issueCount].fine = atoi(parts[11].c_str());
            issueCount++;
        }
    }
}

void loadAll() {
    loadBooks();
    loadMembers();
    loadIssues();
}


string addBook(Book b) {
    if (bookCount >= MAX_BOOKS) {
        return "Book list is full.";
    }
    if (findBook(b.isbn) != -1) {
        return "A book with this ISBN already exists.";
    }
    int i = bookCount - 1;
    while (i >= 0 && books[i].isbn > b.isbn) {
        books[i + 1] = books[i];      // move bigger isbns one place to the right
        i--;
    }
    books[i + 1] = b;
    bookCount++;
    return "";
}

string addMember(Member m) {
    if (memberCount >= MAX_MEMBERS) {
        return "Member list is full.";
    }
    if (findMember(m.id) != -1) {
        return "That member ID already exists.";
    }
    members[memberCount] = m;
    memberCount++;
    return "";
}

string issueBook(string isbn, int memberId, Date today, Date &dueOut) {
    int b = findBook(isbn);
    int m = findMember(memberId);
    if (b == -1 || m == -1) {
        return "Book or member not found.";
    }
    if (books[b].isReference == 1) {                       // T2
        return "Reference books cannot be issued.";
    }
    if (books[b].copies == 0) {
        return "No copies available.";
    }
    for (int i = 0; i < issueCount; i++) {
        if (issues[i].isbn == isbn && issues[i].memberId == memberId && issues[i].returnDate.year == 0) {
            return "This member already holds this book.";
        }
    }
    if (issueCount >= MAX_ISSUES) {
        return "Issue list is full.";
    }

    issues[issueCount].isbn = isbn;
    issues[issueCount].memberId = memberId;
    issues[issueCount].issueDate = today;
    issues[issueCount].dueDate = addDays(today, LOAN_DAYS);
    issues[issueCount].returnDate = makeDate(0, 0, 0);     // not returned yet
    issues[issueCount].fine = 0;
    dueOut = issues[issueCount].dueDate;
    issueCount++;
    books[b].copies--;
    return "";
}

string returnBook(string isbn, int memberId, Date today, int &lateOut, int &fineOut) {
    for (int i = 0; i < issueCount; i++) {
        if (issues[i].isbn == isbn && issues[i].memberId == memberId && issues[i].returnDate.year == 0) {
            if (toDays(today) < toDays(issues[i].issueDate)) {
                return "Return date is before the issue date.";
            }
            issues[i].returnDate = today;
            lateOut = toDays(today) - toDays(issues[i].dueDate);
            fineOut = calcFine(lateOut);
            issues[i].fine = fineOut;
            books[findBook(isbn)].copies++;
            return "";
        }
    }
    return "No open issue found for this book and member.";
}


void listBooks() {
    cout << left << setw(15) << "ISBN" << setw(28) << "Title" << setw(20) << "Author"
         << setw(6) << "Type" << "Copies\n";
    for (int i = 0; i < bookCount; i++) {
        cout << left << setw(15) << books[i].isbn << setw(28) << books[i].title << setw(20) << books[i].author;
        if (books[i].isReference == 1) {
            cout << setw(6) << "Ref";
        } else {
            cout << setw(6) << "Norm";
        }
        cout << books[i].copies << "\n";
    }
    if (bookCount == 0) {
        cout << "(no books yet)\n";
    }
}

// titles and authors are not sorted so this checks every book
void searchBooks(string text) {
    string lowerText = toLower(text);
    int found = 0;
    for (int i = 0; i < bookCount; i++) {
        bool inTitle = toLower(books[i].title).find(lowerText) != string::npos;
        bool inAuthor = toLower(books[i].author).find(lowerText) != string::npos;
        if (inTitle || inAuthor || books[i].isbn == text) {
            cout << books[i].isbn << " | " << books[i].title << " | " << books[i].author
                 << " | copies: " << books[i].copies;
            if (books[i].isReference == 1) {
                cout << " | REFERENCE";
            }
            cout << "\n";
            found++;
        }
    }
    if (found == 0) {
        cout << "No matching books.\n";
    }
}

void showOverdue(Date today) {
    int count = 0;
    for (int i = 0; i < issueCount; i++) {
        bool stillOut = issues[i].returnDate.year == 0;
        if (stillOut && toDays(today) > toDays(issues[i].dueDate)) {
            int b = findBook(issues[i].isbn);
            int m = findMember(issues[i].memberId);
            int late = toDays(today) - toDays(issues[i].dueDate);
            cout << members[m].name << " has '" << books[b].title << "', due ";
            printDate(issues[i].dueDate);
            cout << ", " << late << " days late, fine so far Rs " << calcFine(late) << "\n";
            count++;
        }
    }
    if (count == 0) {
        cout << "No overdue books.\n";
    }
}


void exportOverdueHtml(Date today) {
    ofstream out("overdue.html");
    out << "<!DOCTYPE html><html><head><meta charset='utf-8'><title>Overdue report</title>"
        << "<style>body{font-family:sans-serif;margin:30px}table{border-collapse:collapse;width:100%}"
        << "th,td{border:1px solid #ccc;padding:8px;text-align:left}th{background:#14213d;color:#fff}"
        << ".hot{background:#fde2e0}</style></head><body>"
        << "<h2>Overdue books as of " << dateText(today) << "</h2>"
        << "<input id='q' placeholder='Search member, title or ISBN' style='padding:8px;width:300px;margin-bottom:12px'>"
        << "<table id='t'><tr><th>Member</th><th>Title</th><th>ISBN</th><th>Days late</th><th>Fine (Rs)</th></tr>";
    for (int i = 0; i < issueCount; i++) {
        bool stillOut = issues[i].returnDate.year == 0;
        if (stillOut && toDays(today) > toDays(issues[i].dueDate)) {
            int b = findBook(issues[i].isbn);
            int m = findMember(issues[i].memberId);
            int late = toDays(today) - toDays(issues[i].dueDate);
            out << "<tr";
            if (late > GRACE_DAYS) {
                out << " class='hot'";      // more than 14 days late is shaded red
            }
            out << "><td>" << members[m].name << "</td><td>" << books[b].title << "</td><td>" << issues[i].isbn
                << "</td><td>" << late << "</td><td>" << calcFine(late) << "</td></tr>";
        }
    }
    out << "</table><script>document.getElementById('q').oninput=function(){var v=this.value.toLowerCase();"
        << "var r=document.getElementById('t').rows;for(var i=1;i<r.length;i++)"
        << "r[i].style.display=r[i].innerText.toLowerCase().indexOf(v)>-1?'':'none';};</script></body></html>";
}


bool parseDate(string day, string month, string year, Date &result) {
    if (!isNumber(day) || !isNumber(month) || !isNumber(year)) {
        return false;
    }
    result = makeDate(atoi(day.c_str()), atoi(month.c_str()), atoi(year.c_str()));
    return isValidDate(result);
}

// runs one request line and returns a message about what happened
string handleRequest(string line) {
    string p[8];
    int n = splitLine(line, p, 8);

    if (p[0] == "ADDBOOK" && n == 6) {
        if (p[1] == "" || p[2] == "" || p[3] == "") {
            return "Rejected: text fields cannot be empty.";
        }
        if (!isNumber(p[4]) || !isNumber(p[5])) {
            return "Rejected: reference and copies must be numbers.";
        }
        Book b;
        b.isbn = p[1];
        b.title = p[2];
        b.author = p[3];
        b.isReference = atoi(p[4].c_str());
        b.copies = atoi(p[5].c_str());
        if (b.isReference > 1 || b.copies < 1 || b.copies > 1000) {
            return "Rejected: reference must be 0 or 1 and copies 1 to 1000.";
        }
        string err = addBook(b);
        if (err != "") {
            return "Rejected: " + err;
        }
        return "OK: book added.";
    }

    if (p[0] == "ADDMEMBER" && n == 3) {
        if (!isNumber(p[1]) || p[2] == "") {
            return "Rejected: invalid member details.";
        }
        Member m;
        m.id = atoi(p[1].c_str());
        m.name = p[2];
        if (m.id < 1) {
            return "Rejected: ID must be 1 or more.";
        }
        string err = addMember(m);
        if (err != "") {
            return "Rejected: " + err;
        }
        return "OK: member added.";
    }

    if ((p[0] == "ISSUE" || p[0] == "RETURN") && n == 6) {
        Date date;
        if (!isNumber(p[2]) || !parseDate(p[3], p[4], p[5], date)) {
            return "Rejected: invalid member ID or date.";
        }
        int memberId = atoi(p[2].c_str());
        if (p[0] == "ISSUE") {
            Date due;
            string err = issueBook(p[1], memberId, date, due);
            if (err != "") {
                return "Rejected: " + err;
            }
            return "OK: issued, due " + dateText(due) + ".";
        }
        int late = 0;
        int fine = 0;
        string err = returnBook(p[1], memberId, date, late, fine);
        if (err != "") {
            return "Rejected: " + err;
        }
        if (late < 0) {
            late = 0;
        }
        return "OK: returned, " + to_string(late) + " days late, fine Rs " + to_string(fine) + ".";
    }

    return "Rejected: unknown or incomplete request.";
}

int processRequests(string results[]) {
    ifstream in("requests.txt");
    int count = 0;
    string line;
    while (count < MAX_REQUESTS && getline(in, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);          // Windows adds an extra \r at the end of a line
        }
        if (line.empty()) {
            continue;
        }
        results[count] = line + "  ->  " + handleRequest(line);
        count++;
    }
    if (count == MAX_REQUESTS && getline(in, line)) {
        cout << "Only the first " << MAX_REQUESTS << " requests were run. Send the rest again.\n";
    }
    in.close();
    ofstream clearFile("requests.txt");
    return count;
}

string jsText(string s) {
    string result = "";
    for (unsigned i = 0; i < s.size(); i++) {
        if (s[i] == '"' || s[i] == '\\') {
            result = result + '\\';
        }
        result = result + s[i];
    }
    return result;
}

void writeBooksJs(ofstream &out) {
    out << "\"books\": [";
    for (int i = 0; i < bookCount; i++) {
        if (i > 0) {
            out << ",";
        }
        out << "\n {\"isbn\":\"" << jsText(books[i].isbn) << "\",\"title\":\"" << jsText(books[i].title)
            << "\",\"author\":\"" << jsText(books[i].author) << "\",\"reference\":" << books[i].isReference
            << ",\"copies\":" << books[i].copies << "}";
    }
    out << "\n],\n";
}

void writeMembersJs(ofstream &out) {
    out << "\"members\": [";
    for (int i = 0; i < memberCount; i++) {
        if (i > 0) {
            out << ",";
        }
        out << "\n {\"id\":" << members[i].id << ",\"name\":\"" << jsText(members[i].name) << "\"}";
    }
    out << "\n],\n";
}

void writeLoansJs(ofstream &out, Date today) {
    out << "\"loans\": [";
    int written = 0;
    for (int i = 0; i < issueCount; i++) {
        if (issues[i].returnDate.year != 0) {
            continue;
        }
        int b = findBook(issues[i].isbn);
        int m = findMember(issues[i].memberId);
        int late = toDays(today) - toDays(issues[i].dueDate);
        if (late < 0) {
            late = 0;
        }
        if (written > 0) {
            out << ",";
        }
        out << "\n {\"member\":\"" << jsText(members[m].name) << "\",\"title\":\"" << jsText(books[b].title)
            << "\",\"isbn\":\"" << jsText(issues[i].isbn) << "\",\"due\":\"" << dateText(issues[i].dueDate)
            << "\",\"late\":" << late << ",\"fine\":" << calcFine(late) << "}";
        written++;
    }
    out << "\n],\n";
}

void exportWebData(Date today, string results[], int resultCount) {
    ofstream out("data.js");
    out << "var LIB = {\n";
    out << "\"generated\": \"" << dateText(today) << "\",\n";
    out << "\"rate\": " << RATE << ", \"loanDays\": " << LOAN_DAYS << ", \"graceDays\": " << GRACE_DAYS << ",\n";
    writeBooksJs(out);
    writeMembersJs(out);
    writeLoansJs(out, today);
    out << "\"results\": [";
    for (int i = 0; i < resultCount; i++) {
        if (i > 0) {
            out << ",";
        }
        out << "\n \"" << jsText(results[i]) << "\"";
    }
    out << "\n]\n};\n";
}


void menuAddBook() {
    Book b;
    b.isbn = readLine("ISBN: ");
    b.title = readLine("Title: ");
    b.author = readLine("Author: ");
    b.isReference = readInt("Reference book? (0 = no, 1 = yes): ", 0, 1);
    b.copies = readInt("Copies: ", 1, 1000);
    string err = addBook(b);
    if (err == "") {
        saveAll();
        cout << "Book added.\n";
    } else {
        cout << err << "\n";
    }
}

void menuAddMember() {
    Member m;
    m.id = readInt("Member ID: ", 1, 999999);
    m.name = readLine("Name: ");
    string err = addMember(m);
    if (err == "") {
        saveAll();
        cout << "Member added.\n";
    } else {
        cout << err << "\n";
    }
}

void menuIssueBook() {
    string isbn = readLine("ISBN: ");
    int id = readInt("Member ID: ", 1, 999999);
    Date today = readDate("Issue date:");
    Date due;
    string err = issueBook(isbn, id, today, due);
    if (err == "") {
        saveAll();
        cout << "Issued. Due date: ";
        printDate(due);
        cout << "\n";
    } else {
        cout << "Rejected: " << err << "\n";
    }
}

void menuReturnBook() {
    string isbn = readLine("ISBN: ");
    int id = readInt("Member ID: ", 1, 999999);
    Date today = readDate("Return date:");
    int late = 0;
    int fine = 0;
    string err = returnBook(isbn, id, today, late, fine);
    if (err != "") {
        cout << "Rejected: " << err << "\n";
        return;
    }
    saveAll();
    if (late > 0) {
        cout << "Returned " << late << " days late. Fine: Rs " << fine << "\n";
    } else {
        cout << "Returned on time. No fine.\n";
    }
}

void menuWebRequests() {
    Date today = readDate("Today's date:");
    string results[MAX_REQUESTS];
    int count = processRequests(results);
    saveAll();
    exportWebData(today, results, count);
    cout << count << " request(s) processed. data.js updated; refresh library.html in the browser.\n";
    for (int i = 0; i < count; i++) {
        cout << "  " << results[i] << "\n";
    }
}

void showMenu() {
    cout << "\n=== Library Management ===\n"
         << "1. Add book        2. Add member      3. Issue book\n"
         << "4. Return book     5. Search books    6. Overdue list\n"
         << "7. List all books\n"
         << "8. Export overdue HTML report\n"
         << "9. Process web requests and refresh web page\n"
         << "0. Exit\n";
}

int main() {
    loadAll();
    int choice;
    do {
        showMenu();
        choice = readInt("Choice: ", 0, 9);

        if (choice == 1) {
            menuAddBook();
        } else if (choice == 2) {
            menuAddMember();
        } else if (choice == 3) {
            menuIssueBook();
        } else if (choice == 4) {
            menuReturnBook();
        } else if (choice == 5) {
            searchBooks(readLine("Search text (title, author or ISBN): "));
        } else if (choice == 6) {
            showOverdue(readDate("Today's date:"));
        } else if (choice == 7) {
            listBooks();
        } else if (choice == 8) {
            exportOverdueHtml(readDate("Today's date:"));
            cout << "Saved overdue.html. Open it in a browser.\n";
        } else if (choice == 9) {
            menuWebRequests();
        }
    } while (choice != 0);

    saveAll();
    cout << "Goodbye.\n";
    return 0;
}