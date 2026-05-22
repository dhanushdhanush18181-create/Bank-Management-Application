/*
 * ============================================================
 *   BANK MANAGEMENT APPLICATION
 *   C++ | OOP + File Handling | Console-Based
 *   Developed for: SKCET | Course: CSE
 * ============================================================
 */

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <ctime>
#include <limits>
#include <algorithm>
#include <cstring>
#include <sstream>

using namespace std;

// ─────────────────────────────────────────────
//  UTILITY
// ─────────────────────────────────────────────

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pause() {
    cout << "\n  Press Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void drawLine(char ch = '-', int len = 66) {
    cout << "  ";
    for (int i = 0; i < len; i++) cout << ch;
    cout << "\n";
}

string currentTimestamp() {
    time_t now = time(nullptr);
    char buf[24];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return string(buf);
}

void printHeader(const string& title) {
    clearScreen();
    drawLine('=');
    cout << "  " << left << setw(50) << "  NATIONAL BANK — MANAGEMENT SYSTEM" << "\n";
    cout << "  " << title << "\n";
    drawLine('=');
    cout << "\n";
}

// ─────────────────────────────────────────────
//  STRUCT: Transaction (POD — safe for binary I/O)
// ─────────────────────────────────────────────

struct Transaction {
    char   type[12];
    double amount;
    double balanceAfter;
    char   timestamp[24];
    char   note[60];

    Transaction() { memset(this, 0, sizeof(*this)); }

    Transaction(const string& t, double amt, double bal, const string& n) {
        memset(this, 0, sizeof(*this));
        strncpy(type,      t.c_str(),  11);
        strncpy(timestamp, currentTimestamp().c_str(), 23);
        strncpy(note,      n.c_str(),  59);
        amount       = amt;
        balanceAfter = bal;
    }

    void print() const {
        string sign = (string(type) == "DEPOSIT") ? "+" : "-";
        cout << "  | "
             << setw(19) << left  << timestamp << " | "
             << setw(9)  << left  << type      << " | "
             << sign
             << setw(10) << right << fixed << setprecision(2) << amount       << " | "
             << setw(12) << right << fixed << setprecision(2) << balanceAfter << " |\n";
    }
};

// ─────────────────────────────────────────────
//  ENUM: Account type
// ─────────────────────────────────────────────

enum class AccType { SAVINGS, CURRENT };

// ─────────────────────────────────────────────
//  STRUCT: AccountRecord  (POD — safe for binary I/O)
// ─────────────────────────────────────────────

struct AccountRecord {
    long long accNo;
    char      name[60];
    char      phone[15];
    char      email[60];
    char      address[100];
    double    balance;
    char      pin[6];
    AccType   type;
    char      openDate[24];
    bool      active;

    AccountRecord() { memset(this, 0, sizeof(*this)); active = true; }
};

// ─────────────────────────────────────────────
//  CLASS: Account (Base) — wraps AccountRecord
// ─────────────────────────────────────────────

class Account {
protected:
    AccountRecord rec;
public:
    explicit Account(const AccountRecord& r) : rec(r) {}
    Account() {}

    long long   accNo()   const { return rec.accNo;   }
    double      balance() const { return rec.balance;  }
    string      name()    const { return rec.name;     }
    string      phone()   const { return rec.phone;    }
    string      email()   const { return rec.email;    }
    AccType     type()    const { return rec.type;     }
    bool        active()  const { return rec.active;   }
    AccountRecord record()const { return rec;          }

    bool verifyPin(const string& p) const { return string(rec.pin) == p; }

    virtual bool canWithdraw(double amt) const {
        return amt > 0 && amt <= rec.balance;
    }

    virtual double minBalance() const { return 0.0; }

    bool deposit(double amt) {
        if (amt <= 0) { cout << "\n  [ERROR] Invalid deposit amount.\n"; return false; }
        rec.balance += amt;
        return true;
    }

    virtual bool withdraw(double amt) {
        if (!canWithdraw(amt)) { cout << "\n  [ERROR] Insufficient balance.\n"; return false; }
        rec.balance -= amt;
        return true;
    }

    void deactivate()   { rec.active = false; rec.balance = 0; }

    void printSummary() const {
        string typeStr = (rec.type == AccType::SAVINGS) ? "Savings" : "Current";
        drawLine();
        cout << "  Account No  : " << rec.accNo   << "\n";
        cout << "  Name        : " << rec.name    << "\n";
        cout << "  Type        : " << typeStr     << "\n";
        cout << "  Balance     : Rs." << fixed << setprecision(2) << rec.balance << "\n";
        cout << "  Phone       : " << rec.phone   << "\n";
        cout << "  Email       : " << rec.email   << "\n";
        cout << "  Opened On   : " << rec.openDate<< "\n";
        cout << "  Status      : " << (rec.active ? "ACTIVE" : "CLOSED") << "\n";
        drawLine();
    }

    void printRow() const {
        string typeStr = (rec.type == AccType::SAVINGS) ? "SAVINGS" : "CURRENT";
        cout << "  | "
             << setw(13) << left  << rec.accNo
             << " | " << setw(22) << left  << rec.name
             << " | " << setw(9)  << left  << typeStr
             << " | Rs." << setw(12) << right << fixed << setprecision(2) << rec.balance
             << " | " << (rec.active ? "ACTIVE" : "CLOSED") << " |\n";
    }

    virtual ~Account() {}
};

// ─────────────────────────────────────────────
//  CLASS: SavingsAccount
// ─────────────────────────────────────────────

class SavingsAccount : public Account {
    static constexpr double MIN_BAL = 500.0;
    static constexpr double RATE    = 0.04;
public:
    explicit SavingsAccount(const AccountRecord& r) : Account(r) {}

    double minBalance() const override { return MIN_BAL; }

    bool canWithdraw(double amt) const override {
        return amt > 0 && (rec.balance - amt) >= MIN_BAL;
    }

    bool withdraw(double amt) override {
        if (!canWithdraw(amt)) {
            cout << "\n  [ERROR] Minimum balance Rs.500 must be maintained.\n";
            return false;
        }
        rec.balance -= amt;
        return true;
    }

    double interest(int months) const {
        return rec.balance * RATE * months / 12.0;
    }
};

// ─────────────────────────────────────────────
//  CLASS: CurrentAccount
// ─────────────────────────────────────────────

class CurrentAccount : public Account {
    static constexpr double OVERDRAFT = 5000.0;
public:
    explicit CurrentAccount(const AccountRecord& r) : Account(r) {}

    double minBalance() const override { return 2000.0; }

    bool canWithdraw(double amt) const override {
        return amt > 0 && (rec.balance - amt) >= -OVERDRAFT;
    }

    bool withdraw(double amt) override {
        if (!canWithdraw(amt)) {
            cout << "\n  [ERROR] Overdraft limit (Rs.5000) exceeded.\n";
            return false;
        }
        rec.balance -= amt;
        return true;
    }
};

// ─────────────────────────────────────────────
//  FACTORY: create Account* from record
// ─────────────────────────────────────────────

Account* makeAccount(const AccountRecord& r) {
    if (r.type == AccType::SAVINGS) return new SavingsAccount(r);
    return new CurrentAccount(r);
}

// ─────────────────────────────────────────────
//  FILE NAMES
// ─────────────────────────────────────────────

const string ACC_FILE = "accounts.dat";
const string TXN_FILE = "transactions.dat";

// ─────────────────────────────────────────────
//  FILE HELPERS
// ─────────────────────────────────────────────

struct TxnRecord { long long accNo; Transaction txn; };

void saveTxn(long long accNo, const Transaction& t) {
    ofstream f(TXN_FILE, ios::binary | ios::app);
    TxnRecord r; r.accNo = accNo; r.txn = t;
    f.write(reinterpret_cast<char*>(&r), sizeof(TxnRecord));
}

vector<Transaction> loadTxns(long long accNo) {
    vector<Transaction> out;
    ifstream f(TXN_FILE, ios::binary);
    if (!f) return out;
    TxnRecord r;
    while (f.read(reinterpret_cast<char*>(&r), sizeof(TxnRecord)))
        if (r.accNo == accNo) out.push_back(r.txn);
    return out;
}

vector<AccountRecord> loadAllRecords() {
    vector<AccountRecord> all;
    ifstream f(ACC_FILE, ios::binary);
    if (!f) return all;
    AccountRecord a;
    while (f.read(reinterpret_cast<char*>(&a), sizeof(AccountRecord)))
        all.push_back(a);
    return all;
}

void saveAllRecords(const vector<AccountRecord>& all) {
    ofstream f(ACC_FILE, ios::binary | ios::trunc);
    for (const auto& a : all)
        f.write(reinterpret_cast<const char*>(&a), sizeof(AccountRecord));
}

long long generateAccNo() {
    auto all = loadAllRecords();
    long long mx = 1000000000LL;
    for (auto& a : all) if (a.accNo > mx) mx = a.accNo;
    return mx + 1;
}

// Authenticate: returns index in `all` vector, or -1
int authenticate(vector<AccountRecord>& all, long long accNo) {
    for (int i = 0; i < (int)all.size(); i++) {
        if (all[i].accNo == accNo) {
            if (!all[i].active) { cout << "\n  [ERROR] This account is closed.\n"; return -1; }
            string pin;
            cout << "  Enter PIN : "; cin >> pin;
            if (string(all[i].pin) == pin) return i;
            cout << "\n  [ERROR] Incorrect PIN.\n";
            return -1;
        }
    }
    cout << "\n  [ERROR] Account not found.\n";
    return -1;
}

// ─────────────────────────────────────────────
//  1. CREATE ACCOUNT
// ─────────────────────────────────────────────

void createAccount() {
    printHeader("[ CREATE NEW ACCOUNT ]");
    AccountRecord rec;
    string name, phone, email, address, pin, pinConfirm;
    double initDeposit;
    int    typeChoice;

    cin.ignore();
    cout << "  Full Name       : "; getline(cin, name);
    cout << "  Phone Number    : "; getline(cin, phone);
    cout << "  Email Address   : "; getline(cin, email);
    cout << "  Address         : "; getline(cin, address);

    cout << "\n  Account Type:\n";
    cout << "    1. Savings Account (min. balance Rs.500)\n";
    cout << "    2. Current Account (min. balance Rs.2000, overdraft Rs.5000)\n";
    cout << "  Choice          : ";
    cin >> typeChoice;

    double minInit = (typeChoice == 1) ? 500.0 : 2000.0;
    cout << "  Initial Deposit (min Rs." << minInit << ") : ";
    cin >> initDeposit;
    if (initDeposit < minInit) {
        cout << "\n  [ERROR] Initial deposit below minimum balance.\n";
        pause(); return;
    }

    cin.ignore();
    cout << "  Set 4-digit PIN : "; getline(cin, pin);
    cout << "  Confirm PIN     : "; getline(cin, pinConfirm);
    if (pin != pinConfirm || pin.size() != 4) {
        cout << "\n  [ERROR] PINs do not match or must be exactly 4 digits.\n";
        pause(); return;
    }

    rec.accNo = generateAccNo();
    strncpy(rec.name,    name.c_str(),    59);
    strncpy(rec.phone,   phone.c_str(),   14);
    strncpy(rec.email,   email.c_str(),   59);
    strncpy(rec.address, address.c_str(), 99);
    strncpy(rec.pin,     pin.c_str(),      5);
    rec.balance = initDeposit;
    rec.type    = (typeChoice == 1) ? AccType::SAVINGS : AccType::CURRENT;
    rec.active  = true;
    strncpy(rec.openDate, currentTimestamp().c_str(), 23);

    ofstream f(ACC_FILE, ios::binary | ios::app);
    f.write(reinterpret_cast<char*>(&rec), sizeof(AccountRecord));
    f.close();

    saveTxn(rec.accNo, Transaction("DEPOSIT", initDeposit, initDeposit, "Account opening"));

    cout << "\n"; drawLine();
    cout << "  [SUCCESS] Account created!\n";
    cout << "  Account Number : " << rec.accNo << "\n";
    cout << "  Keep your PIN safe.\n";
    drawLine();
    pause();
}

// ─────────────────────────────────────────────
//  2. DEPOSIT
// ─────────────────────────────────────────────

void deposit() {
    printHeader("[ DEPOSIT ]");
    long long accNo; double amt;
    cout << "  Account Number : "; cin >> accNo;
    auto all = loadAllRecords();
    int idx = authenticate(all, accNo);
    if (idx == -1) { pause(); return; }

    cout << "  Deposit Amount : Rs. "; cin >> amt;
    Account* acc = makeAccount(all[idx]);
    if (acc->deposit(amt)) {
        all[idx] = acc->record();
        saveAllRecords(all);
        saveTxn(accNo, Transaction("DEPOSIT", amt, all[idx].balance, "Cash deposit"));
        cout << "\n  [SUCCESS] Rs." << fixed << setprecision(2) << amt << " deposited.\n";
        cout << "  New Balance  : Rs." << fixed << setprecision(2) << all[idx].balance << "\n";
    }
    delete acc;
    pause();
}

// ─────────────────────────────────────────────
//  3. WITHDRAW
// ─────────────────────────────────────────────

void withdraw() {
    printHeader("[ WITHDRAWAL ]");
    long long accNo; double amt;
    cout << "  Account Number  : "; cin >> accNo;
    auto all = loadAllRecords();
    int idx = authenticate(all, accNo);
    if (idx == -1) { pause(); return; }

    cout << "  Current Balance : Rs." << fixed << setprecision(2) << all[idx].balance << "\n";
    cout << "  Withdraw Amount : Rs. "; cin >> amt;

    Account* acc = makeAccount(all[idx]);
    if (acc->withdraw(amt)) {
        all[idx] = acc->record();
        saveAllRecords(all);
        saveTxn(accNo, Transaction("WITHDRAW", amt, all[idx].balance, "Cash withdrawal"));
        cout << "\n  [SUCCESS] Rs." << fixed << setprecision(2) << amt << " withdrawn.\n";
        cout << "  New Balance  : Rs." << fixed << setprecision(2) << all[idx].balance << "\n";
    }
    delete acc;
    pause();
}

// ─────────────────────────────────────────────
//  4. BALANCE INQUIRY
// ─────────────────────────────────────────────

void balanceCheck() {
    printHeader("[ BALANCE INQUIRY ]");
    long long accNo;
    cout << "  Account Number : "; cin >> accNo;
    auto all = loadAllRecords();
    int idx = authenticate(all, accNo);
    if (idx == -1) { pause(); return; }

    Account* acc = makeAccount(all[idx]);
    cout << "\n"; acc->printSummary();
    delete acc;

    cout << "  Mini Statement (last 5 transactions):\n\n";
    auto txns = loadTxns(accNo);
    int start = max(0, (int)txns.size() - 5);
    drawLine();
    cout << "  | " << setw(19) << left << "Timestamp"
         << " | " << setw(9)  << left << "Type"
         << " | " << setw(11) << left << "Amount"
         << " | " << setw(12) << left << "Balance" << " |\n";
    drawLine();
    for (int i = start; i < (int)txns.size(); i++) txns[i].print();
    drawLine();
    pause();
}

// ─────────────────────────────────────────────
//  5. FUND TRANSFER
// ─────────────────────────────────────────────

void fundTransfer() {
    printHeader("[ FUND TRANSFER ]");
    long long fromAcc, toAcc; double amt;
    cout << "  From Account No : "; cin >> fromAcc;
    auto all = loadAllRecords();
    int fi = authenticate(all, fromAcc);
    if (fi == -1) { pause(); return; }

    cout << "  To Account No   : "; cin >> toAcc;
    int ti = -1;
    for (int i = 0; i < (int)all.size(); i++)
        if (all[i].accNo == toAcc && all[i].active) { ti = i; break; }

    if (ti == -1) { cout << "\n  [ERROR] Beneficiary account not found.\n"; pause(); return; }
    if (fi == ti) { cout << "\n  [ERROR] Cannot transfer to same account.\n"; pause(); return; }

    cout << "  Transfer Amount : Rs. "; cin >> amt;

    Account* from = makeAccount(all[fi]);
    if (!from->canWithdraw(amt)) {
        cout << "\n  [ERROR] Insufficient balance for transfer.\n";
        delete from; pause(); return;
    }
    from->withdraw(amt);
    all[fi] = from->record();
    delete from;

    Account* to = makeAccount(all[ti]);
    to->deposit(amt);
    all[ti] = to->record();
    delete to;

    saveAllRecords(all);
    saveTxn(fromAcc, Transaction("WITHDRAW", amt, all[fi].balance, "Transfer to " + to_string(toAcc)));
    saveTxn(toAcc,   Transaction("DEPOSIT",  amt, all[ti].balance, "Transfer from " + to_string(fromAcc)));

    cout << "\n"; drawLine();
    cout << "  [SUCCESS] Rs." << fixed << setprecision(2) << amt
         << " transferred to Account " << toAcc << "\n";
    cout << "  Your new balance: Rs." << fixed << setprecision(2) << all[fi].balance << "\n";
    drawLine();
    pause();
}

// ─────────────────────────────────────────────
//  6. FULL STATEMENT
// ─────────────────────────────────────────────

void viewStatement() {
    printHeader("[ ACCOUNT STATEMENT ]");
    long long accNo;
    cout << "  Account Number : "; cin >> accNo;
    auto all = loadAllRecords();
    int idx = authenticate(all, accNo);
    if (idx == -1) { pause(); return; }

    cout << "\n  Account: " << all[idx].name
         << "  |  No: "    << accNo
         << "  |  Balance: Rs." << fixed << setprecision(2) << all[idx].balance << "\n\n";

    auto txns = loadTxns(accNo);
    drawLine();
    cout << "  | " << setw(19) << left << "Timestamp"
         << " | " << setw(9)  << left << "Type"
         << " | " << setw(11) << left << "Amount"
         << " | " << setw(12) << left << "Balance" << " |\n";
    drawLine();
    if (txns.empty()) cout << "  No transactions on record.\n";
    else for (auto& t : txns) t.print();
    drawLine();
    pause();
}

// ─────────────────────────────────────────────
//  7. UPDATE CONTACT DETAILS
// ─────────────────────────────────────────────

void updateAccount() {
    printHeader("[ UPDATE CONTACT DETAILS ]");
    long long accNo;
    cout << "  Account Number : "; cin >> accNo;
    auto all = loadAllRecords();
    int idx = authenticate(all, accNo);
    if (idx == -1) { pause(); return; }

    cin.ignore();
    string phone, email;
    cout << "  New Phone (Enter to skip): "; getline(cin, phone);
    cout << "  New Email (Enter to skip): "; getline(cin, email);
    if (!phone.empty()) strncpy(all[idx].phone, phone.c_str(), 14);
    if (!email.empty()) strncpy(all[idx].email, email.c_str(), 59);
    saveAllRecords(all);
    cout << "\n  [SUCCESS] Details updated.\n";
    pause();
}

// ─────────────────────────────────────────────
//  8. CLOSE ACCOUNT
// ─────────────────────────────────────────────

void closeAccount() {
    printHeader("[ CLOSE ACCOUNT ]");
    long long accNo;
    cout << "  Account Number : "; cin >> accNo;
    auto all = loadAllRecords();
    int idx = authenticate(all, accNo);
    if (idx == -1) { pause(); return; }

    double finalBal = all[idx].balance;
    cout << "\n  Balance on closure: Rs." << fixed << setprecision(2) << finalBal << "\n";
    cout << "  Confirm closure? (y/n): ";
    char c; cin >> c;
    if (c != 'y' && c != 'Y') { cout << "  Cancelled.\n"; pause(); return; }

    all[idx].active  = false;
    all[idx].balance = 0.0;
    saveAllRecords(all);
    saveTxn(accNo, Transaction("WITHDRAW", finalBal, 0, "Account closure — full payout"));
    cout << "\n  [SUCCESS] Account closed. Final payout: Rs."
         << fixed << setprecision(2) << finalBal << "\n";
    pause();
}

// ─────────────────────────────────────────────
//  9. DISPLAY ALL ACCOUNTS
// ─────────────────────────────────────────────

void displayAll() {
    printHeader("[ ALL ACCOUNTS ]");
    auto all = loadAllRecords();
    drawLine();
    cout << "  | " << setw(13) << left << "Account No"
         << " | " << setw(22) << left << "Name"
         << " | " << setw(9)  << left << "Type"
         << " | " << setw(16) << left << "Balance"
         << " | Status |\n";
    drawLine();
    if (all.empty()) cout << "  No accounts found.\n";
    else for (auto& r : all) { Account* a = makeAccount(r); a->printRow(); delete a; }
    drawLine();
    pause();
}

// ─────────────────────────────────────────────
//  10. INTEREST CALCULATOR
// ─────────────────────────────────────────────

void interestCalculator() {
    printHeader("[ INTEREST CALCULATOR ]");
    long long accNo;
    cout << "  Account Number : "; cin >> accNo;
    auto all = loadAllRecords();
    int idx = authenticate(all, accNo);
    if (idx == -1) { pause(); return; }

    if (all[idx].type != AccType::SAVINGS) {
        cout << "\n  [INFO] Interest calculation is for Savings accounts only.\n";
        pause(); return;
    }

    int months;
    cout << "  Number of months : "; cin >> months;
    SavingsAccount sa(all[idx]);
    double inter  = sa.interest(months);
    double principal = all[idx].balance;

    cout << "\n"; drawLine();
    cout << "  Principal Balance : Rs." << fixed << setprecision(2) << principal << "\n";
    cout << "  Rate of Interest  : 4.0% per annum\n";
    cout << "  Period            : " << months << " month(s)\n";
    cout << "  Interest Earned   : Rs." << fixed << setprecision(2) << inter << "\n";
    cout << "  Maturity Amount   : Rs." << fixed << setprecision(2) << principal + inter << "\n";
    drawLine();
    pause();
}

// ─────────────────────────────────────────────
//  MAIN MENU
// ─────────────────────────────────────────────

void showMenu() {
    printHeader("[ MAIN MENU ]");
    cout << "  ── Account Operations ──────────────────────\n";
    cout << "  1.  Create New Account\n";
    cout << "  2.  Deposit\n";
    cout << "  3.  Withdraw\n";
    cout << "  4.  Balance Inquiry\n";
    cout << "  5.  Fund Transfer\n\n";
    cout << "  ── Account Management ──────────────────────\n";
    cout << "  6.  View Full Statement\n";
    cout << "  7.  Update Contact Details\n";
    cout << "  8.  Close Account\n\n";
    cout << "  ── Reports & Tools ─────────────────────────\n";
    cout << "  9.  Display All Accounts\n";
    cout << "  10. Interest Calculator\n\n";
    cout << "  0.  Exit\n\n";
    drawLine();
    cout << "  Enter your choice: ";
}

int main() {
    int choice;
    do {
        showMenu();
        cin >> choice;
        switch (choice) {
            case 1:  createAccount();      break;
            case 2:  deposit();            break;
            case 3:  withdraw();           break;
            case 4:  balanceCheck();       break;
            case 5:  fundTransfer();       break;
            case 6:  viewStatement();      break;
            case 7:  updateAccount();      break;
            case 8:  closeAccount();       break;
            case 9:  displayAll();         break;
            case 10: interestCalculator(); break;
            case 0:
                clearScreen();
                cout << "\n  Thank you for banking with us. Goodbye!\n\n";
                break;
            default:
                cout << "\n  [INVALID] Please enter a valid option.\n";
                pause();
        }
    } while (choice != 0);
    return 0;
}
