#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <exception>
using namespace std;


string trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r");
    if (a == string::npos)
        return "";
    size_t b = s.find_last_not_of(" \t\r");
    return s.substr(a, b - a + 1);
}

string upper(string s) {
    for (char& ch : s)
        ch = toupper(static_cast<unsigned char>(ch));
    return s;
}

int currentYear() {
    time_t t = time(nullptr);
    return localtime(&t)->tm_year + 1900;
}

class AlumniException : public exception {
    string msg;

public:
    AlumniException(const string& m) : msg(m) {}

    const char* what() const noexcept override {
        return msg.c_str();
    }
};

bool validEmail(const string& e) {
    size_t at = e.find('@');
    if (at == string::npos || at == 0 || e.find('@', at + 1) != string::npos)
        return false;
    if (e.find(' ') != string::npos)
        return false;
    size_t dot = e.find('.', at + 2);
    return dot != string::npos && e.back() != '.';
}

class Record {
    int id, year;
    string name, email, branch, company;

public:
    Record() : id(0), year(0) {}

    Record(int id, string name, string email,
           string branch, int year, string company = "N/A")
        : id(id), year(year), name(name),
          email(email), branch(upper(branch)), company(company) {

        if (name.empty())
            throw AlumniException("Name cannot be empty.");

        if (!validEmail(email))
            throw AlumniException("Invalid email.");

        if (branch.empty())
            throw AlumniException("Branch cannot be empty.");

        if (year < 2000 || year > currentYear())
            throw AlumniException("Invalid year.");
    }

    int getId() const { return id; }
    int getYear() const { return year; }

    string getName() const { return name; }
    string getBranch() const { return branch; }

    void setCompany(const string& c) {
        company = c.empty() ? "N/A" : c;
    }

    void display() const {
        cout << id << " | " << name << " | "
             << email << " | " << branch << " | "
             << year << " | " << company << "\n";
    }
};

class User {
protected:
    string username;

public:
    User(string u) : username(u) {}

    virtual ~User() {}

    virtual void role() const {
        cout << "User: " << username << "\n";
    }
};

class Manager : public User {
    string password;

public:
    Manager(string u, string p) : User(u), password(p) {}

    bool login(const string& u, const string& p) const {
        return u == username && p == password;
    }

    void role() const override {
        cout << "Manager: " << username << "\n";
    }
};

class AlumniDB {
    vector<Record> list;
    int nextId = 1;

public:
    int newId() const {
        return nextId;
    }

    void add(const Record& r) {
        list.push_back(r);
        nextId++;
    }

    const vector<Record>& all() const {
        return list;
    }

    Record& find(int id) {
        for (auto& r : list) {
            if (r.getId() == id)
                return r;
        }

        throw AlumniException("ID not found.");
    }

    void remove(int id) {
        for (auto it = list.begin(); it != list.end(); ++it) {
            if (it->getId() == id) {
                list.erase(it);
                return;
            }
        }

        throw AlumniException("ID not found.");
    }

    vector<Record> search(const string& name) const {
        if (name.empty())
            throw AlumniException("Name cannot be empty.");

        vector<Record> v;

        for (auto& r : list) {
            if (upper(r.getName()).find(upper(name)) != string::npos)
                v.push_back(r);
        }

        return v;
    }

    vector<Record> search(int year) const {
        vector<Record> v;

        for (auto& r : list) {
            if (r.getYear() == year)
                v.push_back(r);
        }

        return v;
    }
};

class Report {
    const vector<Record>& rec;

public:
    Report(const vector<Record>& v) : rec(v) {}

    void generate() const {
        map<int, int> byYear;
        map<string, int> byBranch;

        for (auto& r : rec) {
            byYear[r.getYear()]++;
            byBranch[r.getBranch()]++;
        }

        cout << "Total alumni: " << rec.size() << "\n";

        cout << "\nBy Year:\n";
        for (auto& p : byYear)
            cout << p.first << ": " << p.second << "\n";

        cout << "\nBy Branch:\n";
        for (auto& p : byBranch)
            cout << p.first << ": " << p.second << "\n";
    }

    void generate(int year) const {
        int c = 0;

        for (auto& r : rec) {
            if (r.getYear() == year)
                c++;
        }

        cout << "Alumni of " << year << ": " << c << "\n";
    }

    void generate(const string& branch) const {
        string key = upper(branch);
        int c = 0;

        for (auto& r : rec) {
            if (r.getBranch() == key)
                c++;
        }

        cout << "Alumni of " << key << ": " << c << "\n";
    }
};

string in(const string& p) {
    string s;

    cout << p;

    if (!getline(cin, s))
        exit(0);

    return trim(s);
}

int num(const string& p) {
    string s = in(p);

    try {
        size_t pos;
        int n = stoi(s, &pos);

        if (pos == s.size())
            return n;
    }
    catch (const exception&) {
        
    }

    throw AlumniException("Enter a valid number.");
}

void show(const vector<Record>& v) {
    if (v.empty()) {
        cout << "No records found.\n";
        return;
    }

    for (auto& r : v)
        r.display();
}

void managerMenu(AlumniDB& db) {
    while (true) {
        try {
            cout << "\n--- MANAGER MENU ---\n";
            cout << "1. View All\n";
            cout << "2. Update Company\n";
            cout << "3. Delete Record\n";
            cout << "4. Generate Report\n";
            cout << "5. Year Report\n";
            cout << "6. Branch Report\n";
            cout << "0. Logout\n";

            int c = num("Choice: ");

            if (c == 0)
                return;

            if (c == 1) {
                show(db.all());
            }
            else if (c == 2) {
                Record& r = db.find(num("Enter ID: "));
                r.setCompany(in("New Company: "));
                cout << "Company updated successfully.\n";
            }
            else if (c == 3) {
                db.remove(num("Enter ID: "));
                cout << "Record deleted successfully.\n";
            }
            else if (c == 4) {
                Report(db.all()).generate();
            }
            else if (c == 5) {
                Report(db.all()).generate(num("Enter Year: "));
            }
            else if (c == 6) {
                Report(db.all()).generate(in("Enter Branch: "));
            }
            else {
                cout << "Invalid choice.\n";
            }
        }
        catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
        }
    }
}

int main() {
    AlumniDB db;

    Manager mgr("manoj", "manoj123");

    while (true) {
        try {
            cout << "\n===== ALUMNI MANAGEMENT SYSTEM =====\n";
            cout << "1. Register Alumni\n";
            cout << "2. Search By Name\n";
            cout << "3. Search By Year\n";
            cout << "4. Manager Login\n";
            cout << "0. Exit\n";

            int c = num("Enter Choice: ");

            if (c == 0)
                break;

            if (c == 1) {
                string n = in("Name: ");
                string e = in("Email: ");
                string b = in("Branch: ");
                int y = num("Passing Year: ");
                string co = in("Company: ");

                Record r(db.newId(), n, e, b, y,
                         co.empty() ? "N/A" : co);

                db.add(r);

                cout << "Registration Successful!\n";
                cout << "Your ID: " << r.getId() << "\n";
            }
            else if (c == 2) {
                show(db.search(in("Enter Name: ")));
            }
            else if (c == 3) {
                show(db.search(num("Enter Year: ")));
            }
            else if (c == 4) {
                string u = in("Username: ");
                string p = in("Password: ");

                if (!mgr.login(u, p))
                    throw AlumniException("Wrong username or password.");

                cout << "Login Successful!\n";

                mgr.role();

                managerMenu(db);
            }
            else {
                cout << "Invalid choice.\n";
            }
        }
        catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
        }
    }

    cout << "Thank you for using Alumni Management System!\n";

    return 0;
}
