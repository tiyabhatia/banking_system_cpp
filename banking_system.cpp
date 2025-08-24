#include <iostream>
#include <vector>
#include <string>
#include <ctime>
using namespace std;

class Transaction {
public:
    string type;
    double amount;
    string timestamp;
    string note;

    Transaction(string t, double a, string n = "") {
        type = t;
        amount = a;
        note = n;
        time_t now = time(0);
        timestamp = ctime(&now);
        if (!timestamp.empty() && timestamp.back() == '\n') timestamp.pop_back();
    }
};

class Account {
public:
    int accountNumber;
    double balance;
    vector<Transaction> transactions;

    Account(int accNo) {
        accountNumber = accNo;
        balance = 0.0;
    }

    void deposit(double amount) {
        balance += amount;
        transactions.push_back(Transaction("Deposit", amount));
    }

    bool withdraw(double amount) {
        if (amount > balance) return false;
        balance -= amount;
        transactions.push_back(Transaction("Withdrawal", amount));
        return true;
    }

    bool transfer(Account &toAccount, double amount) {
        if (amount > balance) return false;
        balance -= amount;
        toAccount.balance += amount;
        transactions.push_back(Transaction("Transfer to Acc " + to_string(toAccount.accountNumber), amount));
        toAccount.transactions.push_back(Transaction("Transfer from Acc " + to_string(accountNumber), amount));
        return true;
    }

    void showTransactions() {
        cout << "Transaction History for Account " << accountNumber << ":\n";
        for (auto &t : transactions) {
            cout << t.type << " | Amount: " << t.amount << " | Date: " << t.timestamp;
            if (!t.note.empty()) cout << " | Note: " << t.note;
            cout << "\n";
        }
    }

    void showAccountInfo() {
        cout << "Account Number: " << accountNumber << " | Balance: " << balance << "\n";
    }
};

class Customer {
public:
    string name;
    int id;
    vector<Account> accounts;

    Customer(string n, int i) {
        name = n;
        id = i;
    }

    void createAccount(int accNo) {
        accounts.push_back(Account(accNo));
    }

    Account* getAccount(int accNo) {
        for (auto &acc : accounts) {
            if (acc.accountNumber == accNo) return &acc;
        }
        return nullptr;
    }

    void showCustomerInfo() {
        cout << "Customer: " << name << " | ID: " << id << "\n";
        for (auto &acc : accounts) {
            acc.showAccountInfo();
        }
    }
};

int main() {
    Customer c1("Tiya", 101);
    Customer c2("Aarav", 102);

    c1.createAccount(1001);
    c2.createAccount(2001);

    Account* acc1 = c1.getAccount(1001);
    Account* acc2 = c2.getAccount(2001);

    if (acc1 && acc2) {
        acc1->deposit(5000);
        acc1->withdraw(1500);
        acc1->transfer(*acc2, 1000);

        cout << "\n--- Customer Info ---\n";
        c1.showCustomerInfo();
        c2.showCustomerInfo();

        cout << "\n--- Transaction History ---\n";
        acc1->showTransactions();
        cout << "\n";
        acc2->showTransactions();
    }
    return 0;
}
