
#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <stdexcept>
#include <string>
#include <vector>

// ==========================================
// TRANSACTION CLASS
// ==========================================

class Transaction
{
private:
    double amount;
    std::string type;

public:
    // Parameterized constructor
    Transaction(double transactionAmount,
                const std::string& transactionType);

    // Accessor functions
    double getAmount() const;
    std::string getType() const;

    // Build transaction report
    std::string report() const;
};

// ==========================================
// BASE CLASS: ACCOUNT
// ==========================================

class Account
{
protected:
    double balance;

private:
    // Stores all account transactions
    std::vector<Transaction> log;

public:
    // Constructor
    explicit Account(double initialBalance = 0.0);

    // Virtual destructor
    virtual ~Account() = default;

    // Add and report transactions
    void addTransaction(const Transaction& transaction);
    std::string report() const;

    // Set and Get Balance
    void setBalance(double b);
    double getBalance() const;

    // Deposit and Withdraw Functions
    virtual bool deposit(double amount);
    virtual bool withdraw(double amount);
};

// ==========================================
// DERIVED CLASS: SAVINGS ACCOUNT
// ==========================================

class SavingsAccount : public Account
{
private:
    float interestRate;

public:
    // Constructor
    SavingsAccount(double init_balance, float rate);

    // Calculate and Apply Interest
    double calcInterest() const;
    bool applyInterest();
};

// ==========================================
// DERIVED CLASS: CHEQUING ACCOUNT
// ==========================================

class ChequingAccount : public Account
{
private:
    double transactionFee;

public:
    // Constructor
    ChequingAccount(double init_balance, double fee);

    // Withdraw Including Transaction Fee
    bool withdraw(double amount) override;
};

#endif
