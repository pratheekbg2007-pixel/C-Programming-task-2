#include <iostream>
#include <string>
#include <vector>

class Transaction {
public:
    std::string type;
    double amount;
    std::string details;

    Transaction(const std::string& t, double a, const std::string& d)
        : type(t), amount(a), details(d) {}
};

class Customer {
private:
    std::string name;
    int accountNumber;
    double balance;
    std::vector<Transaction> history;

public:
    Customer(std::string n, int accNo, double bal = 0.0)
        : name(n), accountNumber(accNo), balance(bal) {}

    void deposit(double amount) {
        balance += amount;
        history.emplace_back("Deposit", amount, "Deposited to account");
    }

    void withdraw(double amount) {
        if (amount <= balance) {
            balance -= amount;
            history.emplace_back("Withdrawal", amount, "Withdrawn from account");
        } else {
            std::cout << "Insufficient funds\n";
        }
    }

    void transfer(Customer &recipient, double amount) {
        if (amount <= balance) {
            balance -= amount;
            recipient.balance += amount;
            history.emplace_back("Transfer", amount, "Transferred to account " + std::to_string(recipient.accountNumber));
            recipient.history.emplace_back("Received", amount, "Received from account " + std::to_string(accountNumber));
        } else {
            std::cout << "Insufficient funds\n";
        }
    }

    void showDetails() const {
        std::cout << "Account No: " << accountNumber << "\nName: " << name << "\nBalance: ₹" << balance << "\n";
    }

    void showTransactionHistory() const {
        std::cout << "Transaction History for " << name << ":\n";
        for (const auto& t : history) {
            std::cout << t.type << ": ₹" << t.amount << " - " << t.details << "\n";
        }
    }
};

int main() {
    Customer c1("prathik", 1001, 5000);
    Customer c2("surya", 1002, 3000);

    c1.deposit(1000);
    c1.withdraw(2000);
    c1.transfer(c2, 500);

    c1.showDetails();
    c1.showTransactionHistory();

    c2.showDetails();
    c2.showTransactionHistory();

    return 0;
}
