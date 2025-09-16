#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ----------------- Class Transaction -----------------
class Transaction {
public:
    double amount;      // Số tiền
    string type;        // Loại giao dịch: "Nạp", "Rút", "Chuyển"
    string date;        // Ngày giao dịch

    Transaction(double a, string t, string d) {
        amount = a;
        type = t;
        date = d;
    }

    string toString() const {
        return type + " " + to_string(amount) + " vào ngày " + date;
    }
};

// ----------------- Class Account -----------------
class Account {
protected:
    string accountNumber;         // Số tài khoản
    string ownerName;             // Tên chủ tài khoản
    double balance;               // Số dư
    vector<Transaction> history;  // Lịch sử giao dịch

public:
    // Hàm khởi tạo
    Account(string a, string o, double b) {
        accountNumber = a;
        ownerName = o;
        balance = b;
    }

    // Toán tử += : thêm giao dịch vào tài khoản
    virtual Account operator+=(const Transaction& t) {
        if (t.type == "Nạp") {
            balance += t.amount;
        } else if (t.type == "Rút") {
            if (t.amount > balance) {
                cout << "Không đủ tiền để rút theo giao dịch!\n";
                return *this;
            }
            balance -= t.amount;
        }
        history.push_back(t);
        return *this;
    }

    // Toán tử == : so sánh hai tài khoản (theo số dư)
    bool operator==(const Account& other) const {
        return this->balance == other.balance;
    }

    // Lấy số dư
    double getBalance() const {
        return balance;
    }

    // In thông tin tài khoản
    virtual void printAccountInfo() const {
        cout << "Số tài khoản: " << accountNumber << endl;
        cout << "Chủ tài khoản: " << ownerName << endl;
        cout << "Số dư: " << balance << endl;
    }

    // In lịch sử giao dịch
    void printTransactions() {
        cout << "Lịch sử giao dịch của tài khoản " << accountNumber << ":\n";
        if (history.empty()) {
            cout << " - Chưa có giao dịch nào\n";
        }
        for (auto &t : history) {
            cout << " - " << t.toString() << endl;
        }
    }
};

// ----------------- Class SavingAccount (kế thừa) -----------------
class SavingAccount : public Account {
private:
    double interestRate;  // Lãi suất (%)
    int withdrawalCount;  // Số lần rút
    int withdrawalLimit;  // Giới hạn số lần rút

public:
    SavingAccount(string a, string o, double b, double rate, int limit)
        : Account(a, o, b) {
        interestRate = rate;
        withdrawalLimit = limit;
        withdrawalCount = 0;
    }

    // Ghi đè toán tử += (rút tiền bị giới hạn)
    Account operator+=(const Transaction& t) override {
        if (t.type == "Rút") {
            if (withdrawalCount >= withdrawalLimit) {
                cout << "Đã vượt quá số lần rút cho phép!\n";
                return *this;
            }
            withdrawalCount++;
        }
        return Account::operator+=(t); // gọi lại của cha
    }

    // Áp dụng lãi suất
    void applyInterest() {
        double interest = balance * interestRate / 100;
        balance += interest;
        history.push_back(Transaction(interest, "Cộng lãi suất", "Hôm nay"));
    }

    void printAccountInfo() const override {
        cout << "[Tài khoản tiết kiệm]\n";
        Account::printAccountInfo();
        cout << "Lãi suất: " << interestRate << "%\n";
        cout << "Đã rút: " << withdrawalCount << "/" << withdrawalLimit << " lần\n";
    }
};

// ----------------- Class Customer -----------------
class Customer {
private:
    string name;
    string id;
    vector<Account> accounts; // Danh sách tài khoản (Account hoặc SavingAccount)

public:
    Customer(string n, string i) {
        name = n;
        id = i;
    }

    // Mở tài khoản thường
    void openAccount(string accNum, double balance) {
        accounts.push_back(Account(accNum, name, balance));
    }

    // Mở tài khoản tiết kiệm
    void openSavingAccount(string accNum, double balance, double rate, int limit) {
        accounts.push_back(SavingAccount(accNum, name, balance, rate, limit));
    }

    // Tổng số dư
    double totalBalance() {
        double sum = 0;
        for (auto acc : accounts) {
            sum += acc.getBalance();
        }
        return sum;
    }

    // In thông tin khách hàng
    void printCustomerInfo() {
        cout << "Khách hàng: " << name << " (ID: " << id << ")\n";
        cout << "Có " << accounts.size() << " tài khoản.\n";
        for (auto acc : accounts) {
            acc.printAccountInfo();
            cout << "\n";
        }
        cout << "Tổng số dư: " << totalBalance() << endl;
    }
};

int main() {
    Customer c("Nguyễn Văn A", "KH001");

    c.openAccount("ACC001", 5000);
    c.openSavingAccount("SAV001", 10000, 5, 2);

    cout << "Thông tin ban đầu:\n";
    c.printCustomerInfo();

    Transaction t1(2000, "Nạp", "14/09/2025");
    Transaction t2(3000, "Rút", "14/09/2025");
    Transaction t3(15000, "Rút", "14/09/2025");
    Transaction t4(1000, "Rút", "14/09/2025");

    cout << "\nGiao dịch tài khoản thường:\n";
    c.openAccount("ACC002", 2000);
    c.printCustomerInfo();

    cout << "\nGiao dịch tài khoản tiết kiệm:\n";
    SavingAccount sav("SAV002", "Nguyễn Văn A", 10000, 5, 2);
    sav += t2;
    sav += t2;
    sav += t4;
    sav.applyInterest();

    sav.printAccountInfo();
    sav.printTransactions();

    cout << "\nSau các giao dịch:\n";
    c.printCustomerInfo();

    return 0;
}
