#include <iostream>
#include <string>
using namespace std;

namespace MessApp {

inline double calcCost(double rate, int tokens) {
    return rate * tokens;
}

class Member {
protected:
    string name;

public:
    explicit Member(const string& memberName) : name(memberName) {}
    virtual ~Member() = default;

    const string& getName() const {
        return name;
    }

    virtual void printRole() const {
        cout << "Member: " << name << "\n";
    }
};

class Account : public Member {
private:
    double balance;
    double spent;
    double* logs;
    int cap;
    int used;
    static int activeAccounts;

    void addLog(double cost) {
        if (used < cap) {
            logs[used++] = cost;
        }
    }

public:
    Account(const string& studentName, double startBal, int logCap = 10)
        : Member(studentName), balance(startBal), spent(0.0),
          cap(logCap > 0 ? logCap : 1), used(0) {
        logs = new double[cap];
        activeAccounts++;
    }

    Account(const Account& other)
        : Member(other.name), balance(other.balance), spent(other.spent),
          cap(other.cap), used(other.used) {
        logs = new double[cap];
        for (int i = 0; i < used; i++) {
            logs[i] = other.logs[i];
        }
        activeAccounts++;
    }

    ~Account() override {
        delete[] logs;
        activeAccounts--;
    }

    double getBalance() const {
        return balance;
    }

    void printRole() const override {
        cout << "Mess Student: " << name << " | Bal: " << balance << "\n";
    }

    Account& topUp(double amount) {
        if (amount > 0) {
            balance += amount;
        }
        return *this;
    }

    Account& operator+=(double amount) {
        return topUp(amount);
    }

    bool buyMeal(const string& meal, double rate, int tokens = 1) {
        double cost = calcCost(rate, tokens);
        if (tokens <= 0 || rate < 0 || cost > balance) {
            return false;
        }
        balance -= cost;
        spent += cost;
        addLog(cost);
        cout << "Bought " << tokens << "x " << meal << " (-" << cost << ")\n";
        return true;
    }

    void show() const {
        cout << name << " | Bal: " << balance << " | Spent: " << spent << " | Logs: ";
        for (int i = 0; i < used; i++) {
            cout << logs[i] << " ";
        }
        cout << "\n";
    }

    static int getActiveAccounts() {
        return activeAccounts;
    }

    friend void compareSpend(const Account& a, const Account& b);
    friend ostream& operator<<(ostream& os, const Account& acc);
};

int Account::activeAccounts = 0;

void compareSpend(const Account& a, const Account& b) {
    if (a.spent > b.spent) {
        cout << a.name << " spent more.\n";
    } else if (b.spent > a.spent) {
        cout << b.name << " spent more.\n";
    } else {
        cout << "Both spent equally.\n";
    }
}

ostream& operator<<(ostream& os, const Account& acc) {
    os << acc.name << " | Bal: " << acc.balance << " | Spent: " << acc.spent << " | Logs: ";
    for (int i = 0; i < acc.used; i++) {
        os << acc.logs[i] << " ";
    }
    return os;
}

void orderMeal(Account& acc) {
    int item, tokens;
    cout << "Menu: 1.Breakfast(30)  2.Lunch(60)  3.Snacks(25)  4.Dinner(65)\n";
    cout << "Select item (1-4): ";
    cin >> item;

    string meal;
    double rate = 0;
    if (item == 1) { meal = "Breakfast"; rate = 30; }
    else if (item == 2) { meal = "Lunch"; rate = 60; }
    else if (item == 3) { meal = "Snacks"; rate = 25; }
    else if (item == 4) { meal = "Dinner"; rate = 65; }
    else {
        cout << "Invalid menu item.\n";
        return;
    }

    cout << "Enter number of tokens: ";
    cin >> tokens;

    if (!acc.buyMeal(meal, rate, tokens)) {
        cout << "Failed (check tokens or balance).\n";
    }
}

void addAccount(Account**& accounts, int& count, int& cap) {
    if (count == cap) {
        int newCap = cap * 2;
        Account** temp = new Account*[newCap];
        for (int i = 0; i < count; i++) {
            temp[i] = accounts[i];
        }
        delete[] accounts;
        accounts = temp;
        cap = newCap;
    }

    string n;
    double b;
    cout << "Enter student " << (count + 1) << " name & balance: ";
    cin >> n >> b;
    accounts[count++] = new Account(n, b);
}

void runTopUp(Account* const* accounts, int count) {
    if (count == 0) {
        cout << "No accounts available.\n";
        return;
    }
    int idx;
    double amt;
    cout << "Select account (1-" << count << "): ";
    cin >> idx;
    if (idx < 1 || idx > count) {
        cout << "Invalid account.\n";
        return;
    }
    cout << "Enter top-up amount: ";
    cin >> amt;
    *accounts[idx - 1] += amt;
}

void runBuyMeal(Account* const* accounts, int count) {
    if (count == 0) {
        cout << "No accounts available.\n";
        return;
    }
    int idx;
    cout << "Select account (1-" << count << "): ";
    cin >> idx;
    if (idx < 1 || idx > count) {
        cout << "Invalid account.\n";
        return;
    }
    orderMeal(*accounts[idx - 1]);
}

void runCompare(Account* const* accounts, int count) {
    if (count < 2) {
        cout << "Create at least 2 accounts to compare.\n";
        return;
    }
    int a, b;
    cout << "Select two accounts to compare (1-" << count << "): ";
    cin >> a >> b;
    if (a < 1 || a > count || b < 1 || b > count || a == b) {
        cout << "Invalid selection.\n";
        return;
    }
    compareSpend(*accounts[a - 1], *accounts[b - 1]);
}

void runCheckBalance(Account* const* accounts, int count) {
    if (count == 0) {
        cout << "No accounts available.\n";
        return;
    }
    int idx;
    cout << "Select account (1-" << count << "): ";
    cin >> idx;
    if (idx < 1 || idx > count) {
        cout << "Invalid account.\n";
        return;
    }
    const Account* acc = accounts[idx - 1];
    cout << acc->getName() << " | Balance: " << acc->getBalance() << "\n";
}

} // namespace MessApp

int main() {
    using namespace MessApp;

    int cap = 5;
    int count = 0;
    Account** accounts = new Account*[cap];

    int startChoice;
    cout << "1. Create Account\n2. Skip Account Creation\nChoice: ";
    cin >> startChoice;

    if (startChoice == 1) {
        addAccount(accounts, count, cap);
    }

    int ch;
    while (true) {
        cout << "\n1.TopUp  2.Buy Meal  3.Add Account  4.Show All  5.Compare  6.Count  7.Balance  0.Exit\nChoice: ";
        cin >> ch;
        if (ch == 0) break;
        if (ch == 1) {
            runTopUp(accounts, count);
        } else if (ch == 2) {
            runBuyMeal(accounts, count);
        } else if (ch == 3) {
            addAccount(accounts, count, cap);
        } else if (ch == 4) {
            if (count == 0) {
                cout << "No accounts created yet.\n";
            } else {
                for (int i = 0; i < count; i++) {
                    cout << (i + 1) << ". " << *accounts[i] << "\n";
                }
            }
        } else if (ch == 5) {
            runCompare(accounts, count);
        } else if (ch == 6) {
            cout << "Active accounts: " << Account::getActiveAccounts() << "\n";
        } else if (ch == 7) {
            runCheckBalance(accounts, count);
        }
    }

    for (int i = 0; i < count; i++) {
        delete accounts[i];
    }
    delete[] accounts;
    return 0;
}