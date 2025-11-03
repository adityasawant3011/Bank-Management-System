#include <bits/stdc++.h>
using namespace std;

struct Account {
    int accNo;
    string name;
    double balance;
    string to_csv() const {
        string escaped_name = name;
        replace(escaped_name.begin(), escaped_name.end(), ',', ' ');
        ostringstream oss;
        oss << accNo << ',' << escaped_name << ',' << fixed << setprecision(2) << balance;
        return oss.str();
    }
    static optional<Account> from_csv(const string& line) {
        stringstream ss(line);
        string tok;
        vector<string> parts;
        while (getline(ss, tok, ',')) parts.push_back(tok);
        if (parts.size() != 3) return nullopt;
        try {
            Account a;
            a.accNo = stoi(parts[0]);
            a.name = parts[1];
            a.balance = stod(parts[2]);
            return a;
        } catch (...) {
            return nullopt;
        }
    }
};

static const string DATA_FILE = "accounts.txt";
vector<Account> accounts;

void load_accounts() {
    accounts.clear();
    ifstream in(DATA_FILE);
    if (!in.is_open()) return;
    string line;
    while (getline(in, line)) {
        if (auto a = Account::from_csv(line)) accounts.push_back(*a);
    }
    in.close();
}

void save_accounts() {
    ofstream out(DATA_FILE, ios::trunc);
    if (!out.is_open()) {
        cerr << "Error: cannot open data file for writing.\n";
        return;
    }
    for (const auto &a : accounts) out << a.to_csv() << '\n';
    out.close();
}

int next_account_number() {
    int mx = 1000;
    for (const auto &a : accounts) if (a.accNo > mx) mx = a.accNo;
    return mx + 1;
}

Account* find_account(int accNo) {
    for (auto &a : accounts) if (a.accNo == accNo) return &a;
    return nullptr;
}

void pause() {
    cout << "Press Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void create_account() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Account a;
    a.accNo = next_account_number();
    cout << "Creating new account. Assigned Account No: " << a.accNo << '\n';
    cout << "Enter account holder name: ";
    getline(cin, a.name);
    while (a.name.empty()) {
        cout << "Name cannot be empty. Enter account holder name: ";
        getline(cin, a.name);
    }
    cout << "Enter opening balance: ";
    while (!(cin >> a.balance) || a.balance < 0) {
        cout << "Invalid amount. Enter non-negative number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    accounts.push_back(a);
    save_accounts();
    cout << "Account created: " << a.accNo << " | " << a.name << " | Balance: " << fixed << setprecision(2) << a.balance << '\n';
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void list_accounts() {
    if (accounts.empty()) {
        cout << "No accounts found.\n";
        return;
    }
    cout << left << setw(10) << "AccNo" << setw(30) << "Name" << right << setw(12) << "Balance\n";
    cout << string(54, '-') << '\n';
    for (const auto &a : accounts) {
        cout << left << setw(10) << a.accNo << setw(30) << a.name << right << setw(12) << fixed << setprecision(2) << a.balance << '\n';
    }
}

void show_account() {
    cout << "Enter account number: ";
    int acc; if (!(cin >> acc)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Invalid input.\n"; return; }
    Account* a = find_account(acc);
    if (!a) { cout << "Account not found.\n"; return; }
    cout << "Account: " << a->accNo << '\n';
    cout << "Name   : " << a->name << '\n';
    cout << "Balance: " << fixed << setprecision(2) << a->balance << '\n';
}

void deposit() {
    cout << "Enter account number: ";
    int acc; if (!(cin >> acc)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Invalid input.\n"; return; }
    Account* a = find_account(acc);
    if (!a) { cout << "Account not found.\n"; return; }
    cout << "Enter amount to deposit: ";
    double amt; if (!(cin >> amt) || amt <= 0) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Invalid amount.\n"; return; }
    a->balance += amt;
    save_accounts();
    cout << "Deposited. New balance: " << fixed << setprecision(2) << a->balance << '\n';
}

void withdraw() {
    cout << "Enter account number: ";
    int acc; if (!(cin >> acc)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Invalid input.\n"; return; }
    Account* a = find_account(acc);
    if (!a) { cout << "Account not found.\n"; return; }
    cout << "Enter amount to withdraw: ";
    double amt; if (!(cin >> amt) || amt <= 0) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Invalid amount.\n"; return; }
    if (amt > a->balance) { cout << "Insufficient balance. Current balance: " << fixed << setprecision(2) << a->balance << '\n'; return; }
    a->balance -= amt;
    save_accounts();
    cout << "Withdrawn. New balance: " << fixed << setprecision(2) << a->balance << '\n';
}

void delete_account() {
    cout << "Enter account number to delete: ";
    int acc; if (!(cin >> acc)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Invalid input.\n"; return; }
    auto it = find_if(accounts.begin(), accounts.end(), [&](const Account &a){ return a.accNo == acc; });
    if (it == accounts.end()) { cout << "Account not found.\n"; return; }
    cout << "Are you sure you want to delete account " << it->accNo << " (" << it->name << ")? (y/n): ";
    char c; cin >> c;
    if (c == 'y' || c == 'Y') {
        accounts.erase(it);
        save_accounts();
        cout << "Account deleted.\n";
    } else {
        cout << "Deletion cancelled.\n";
    }
}

void update_account() {
    cout << "Enter account number to update: ";
    int acc; if (!(cin >> acc)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Invalid input.\n"; return; }
    Account* a = find_account(acc);
    if (!a) { cout << "Account not found.\n"; return; }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Current name: " << a->name << '\n';
    cout << "Enter new name (leave blank to keep): ";
    string newname; getline(cin, newname);
    if (!newname.empty()) a->name = newname;
    cout << "Current balance: " << fixed << setprecision(2) << a->balance << '\n';
    cout << "Enter new balance OR press Enter to keep: ";
    string balstr; getline(cin, balstr);
    if (!balstr.empty()) {
        try {
            double nb = stod(balstr);
            if (nb < 0) cout << "Negative balance ignored.\n";
            else a->balance = nb;
        } catch (...) {
            cout << "Invalid balance input. Keeping old balance.\n";
        }
    }
    save_accounts();
    cout << "Account updated.\n";
}

void show_menu() {
    cout << "\n=== BANK MANAGEMENT SYSTEM ===\n";
    cout << "1. Create Account\n";
    cout << "2. List All Accounts\n";
    cout << "3. Show Account Details\n";
    cout << "4. Deposit\n";
    cout << "5. Withdraw\n";
    cout << "6. Update Account\n";
    cout << "7. Delete Account\n";
    cout << "8. Exit\n";
    cout << "Choose an option: ";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    load_accounts();
    while (true) {
        show_menu();
        int choice;
        if (!(cin >> choice)) {
            cout << "Invalid selection. Try again.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        switch (choice) {
            case 1: create_account(); break;
            case 2: list_accounts(); break;
            case 3: show_account(); break;
            case 4: deposit(); break;
            case 5: withdraw(); break;
            case 6: update_account(); break;
            case 7: delete_account(); break;
            case 8: cout << "Goodbye.\n"; return 0;
            default: cout << "Invalid option. Try again.\n";
        }
    }
    return 0;
}
