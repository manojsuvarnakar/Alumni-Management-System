#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;


int currentYear() {
    time_t t = time(nullptr);
    return localtime(&t)->tm_year + 1900;
}

class AlumniException : public exception {
    string msg;
public:
    AlumniException(const string& m) : msg(m) {}
    const char* what() const noexcept override { return msg.c_str(); }
};

class Record {
    int id, year;
    string name, email, branch, company;
public:
    Record() : id(0), year(0) {}
    Record(int id, string name, string email, string branch, int year, string company = "N/A")
        : id(id), year(year), name(name), email(email), branch(branch), company(company) {
        if (name.empty() || email.find('@') == string::npos) throw AlumniException("Invalid name or email.");
        if (year < 2000 || year > currentYear()) throw AlumniException("Invalid year. It must be between 2000 and the current year.");
    }
    int getId() const { return id; }
    int getYear() const { return year; }
    string getName() const { return name; }
    string getBranch() const { return branch; }
    void setCompany(const string& c) { company = c; }
    void display() const {
        cout << id << " | " << name << " | " << email << " | " << branch << " | " << year << " | " << company << "\n";
    }
};

class User {
protected:
    string username;
public:
    User(string u) : username(u) {}
    virtual ~User() {}
    virtual void role() const { cout << "User: " << username << "\n"; }
};
class Manager : public User {
    string password;
public:
    Manager(string u, string p) : User(u), password(p) {}
    bool login(const string& u, const string& p) const { return u == username && p == password; }
    void role() const override { cout << "Manager: " << username << "\n"; }
};

class AlumniDB {
    vector<Record> list;
    int nextId = 1;
public:
    int newId() { return nextId++; }
    void add(const Record& r) { list.push_back(r); }
    const vector<Record>& all() const { return list; }
    Record& find(int id) {
        for (auto& r : list) if (r.getId() == id) return r;
        throw AlumniException("ID not found.");
    }
    void remove(int id) {
        for (auto it = list.begin(); it != list.end(); ++it)
            if (it->getId() == id) { list.erase(it); return; }
        throw AlumniException("ID not found.");
    }
    vector<Record> search(const string& name) const {
        vector<Record> v;
        for (auto& r : list) if (r.getName().find(name) != string::npos) v.push_back(r);
        return v;
    }
    vector<Record> search(int year) const {
        vector<Record> v;
        for (auto& r : list) if (r.getYear() == year) v.push_back(r);
        return v;
    }
};

class Report {
    const vector<Record>& rec;
public:
    Report(const vector<Record>& v) : rec(v) {}
    void generate() const {
        map<int, int> byYear; map<string, int> byBranch;
        for (auto& r : rec) { byYear[r.getYear()]++; byBranch[r.getBranch()]++; }
        cout << "Total alumni: " << rec.size() << "\nBy year:\n";
        for (auto& p : byYear) cout << "  " << p.first << ": " << p.second << "\n";
        cout << "By branch:\n";
        for (auto& p : byBranch) cout << "  " << p.first << ": " << p.second << "\n";
    }
    void generate(int year) const {
        int c = 0; for (auto& r : rec) if (r.getYear() == year) c++;
        cout << "Alumni of " << year << ": " << c << "\n";
    }
    void generate(const string& branch) const {
        int c = 0; for (auto& r : rec) if (r.getBranch() == branch) c++;
        cout << "Alumni of " << branch << ": " << c << "\n";
    }
};

string in(const string& p) {
    string s; cout << p;
    if (!getline(cin, s)) exit(0);
    return s;
}
int num(const string& p) {
    try { return stoi(in(p)); } catch (...) { throw AlumniException("Enter a valid number."); }
}
void show(const vector<Record>& v) {
    if (v.empty()) cout << "No records.\n";
    for (auto& r : v) r.display();
}

void managerMenu(AlumniDB& db) {
    while (true) {
        try {
            cout << "\n1.View all 2.Update company 3.Delete 4.Report 5.Year report 6.Branch report 0.Logout\n";
            int c = num("Choice: ");
            if (c == 0) return;
            if (c == 1) show(db.all());
            else if (c == 2) { int id = num("ID: "); db.find(id).setCompany(in("New company: ")); }
            else if (c == 3) db.remove(num("ID: "));
            else if (c == 4) Report(db.all()).generate();
            else if (c == 5) Report(db.all()).generate(num("Year: "));
            else if (c == 6) Report(db.all()).generate(in("Branch: "));
        } catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }
}

int main() {
    AlumniDB db;
    Manager mgr("admin", "admin123");
    while (true) {
        try {
            cout << "\n1.Register 2.Search by name 3.Search by year 4.Manager login 0.Exit\n";
            int c = num("Choice: ");
            if (c == 0) break;
            if (c == 1) {
                string n = in("Name: "), e = in("Email: "), b = in("Branch: ");
                int y = num("Year: ");
                string co = in("Company: ");
                Record r(db.newId(), n, e, b, y, co.empty() ? "N/A" : co);
                db.add(r);
                cout << "Registered, ID " << r.getId() << "\n";
            }
            else if (c == 2) show(db.search(in("Name: ")));
            else if (c == 3) show(db.search(num("Year: ")));
            else if (c == 4) {
                string u = in("Username: "), p = in("Password: ");
                if (!mgr.login(u, p)) throw AlumniException("Wrong username or password.");
                mgr.role();
                managerMenu(db);
            }
        } catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    }
    return 0;
}
