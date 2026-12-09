
#include "account.h"

#include <cmath>
#include <iomanip>
#include <limits>
#include <new>
#include <sstream>

// ==========================================
// TRANSACTION CLASS IMPLEMENTATION
// ==========================================

Transaction::Transaction(double transactionAmount,
                         const std::string& transactionType)
    : amount(transactionAmount), type(transactionType)
{
    if (!std::isfinite(amount) || amount < 0.0)
    {
        throw std::invalid_argument(
            "Transaction amount must be a valid non-negative number.");
    }

    if (type.empty())
    {
        throw std::invalid_argument(
            "Transaction type cannot be empty.");
    }
}

double Transaction::getAmount() const
{
    return amount;
}

std::string Transaction::getType() const
{
    return type;
}

std::string Transaction::report() const
{
    std::ostringstream output;

    output << std::fixed << std::setprecision(2);
    output << type << ": $" << amount;

    return output.str();
}

// ==========================================
// ACCOUNT CLASS IMPLEMENTATION
// ==========================================

Account::Account(double initialBalance)
{
    if (!std::isfinite(initialBalance) || initialBalance < 0.0)
    {
        throw std::invalid_argument(
            "Initial balance must be a valid non-negative amount.");
    }

    balance = initialBalance;
}

void Account::setBalance(double b)
{
    if (!std::isfinite(b) || b < 0.0)
    {
        throw std::invalid_argument(
            "Balance must be a valid non-negative amount.");
    }

    balance = b;
}

double Account::getBalance() const
{
    return balance;
}

// Add transaction to the transaction log
void Account::addTransaction(const Transaction& transaction)
{
    if (transaction.getType().empty())
    {
        throw std::invalid_argument(
            "Transaction type cannot be empty.");
    }

    try
    {
        log.push_back(transaction);
    }
    catch (const std::bad_alloc&)
    {
        throw std::runtime_error(
            "Unable to allocate memory for transaction log.");
    }
}

// Generate complete transaction report
std::string Account::report() const
{
    std::ostringstream output;

    output << "Transaction History\n";
    output << "--------------------\n";

    if (log.empty())
    {
        output << "No transactions recorded.\n";
    }
    else
    {
        for (std::size_t i = 0; i < log.size(); ++i)
        {
            output << (i + 1) << ". "
                   << log[i].report() << "\n";
        }
    }

    output << "--------------------\n";

    output << "Current Balance: $"
           << std::fixed << std::setprecision(2)
           << balance << "\n";

    return output.str();
}

// ==========================================
// DEPOSIT FUNCTION
// ==========================================

bool Account::deposit(double amount)
{
    if (!std::isfinite(amount) || amount < 1000.0)
    {
        throw std::invalid_argument(
            "Deposit amount must be at least $1000.");
    }

    // Prevent account balance overflow
    if (amount > std::numeric_limits<double>::max() - balance)
    {
        throw std::overflow_error(
            "Deposit would exceed the maximum account balance.");
    }

    // Record transaction before changing balance
    addTransaction(Transaction(amount, "Deposit"));

    balance += amount;

    return true;
}

// ==========================================
// WITHDRAW FUNCTION
// ==========================================

bool Account::withdraw(double amount)
{
    if (!std::isfinite(amount) || amount < 1000.0)
    {
        throw std::invalid_argument(
            "Withdrawal amount must be at least $1000.");
    }

    if (amount > balance)
    {
        return false;
    }

    // Record transaction before changing balance
    addTransaction(Transaction(amount, "Withdrawal"));

    balance -= amount;

    return true;
}

// ==========================================
// SAVINGS ACCOUNT IMPLEMENTATION
// ==========================================

SavingsAccount::SavingsAccount(double init_balance, float rate)
    : Account(init_balance), interestRate(rate)
{
    if (!std::isfinite(rate) || rate < 0.0f)
    {
        throw std::invalid_argument(
            "Interest rate must be a valid non-negative number.");
    }
}

// Calculate savings interest
double SavingsAccount::calcInterest() const
{
    return getBalance() * static_cast<double>(interestRate);
}

// Apply interest to savings account
bool SavingsAccount::applyInterest()
{
    double interest = calcInterest();

    if (!std::isfinite(interest))
    {
        throw std::overflow_error(
            "Calculated interest exceeds the valid amount.");
    }

    if (interest <= 0.0)
    {
        return false;
    }

    if (interest > std::numeric_limits<double>::max() - balance)
    {
        throw std::overflow_error(
            "Applying interest would exceed the maximum balance.");
    }

    // Record interest before changing balance
    addTransaction(Transaction(interest, "Interest Earned"));

    balance += interest;

    return true;
}

// ==========================================
// CHEQUING ACCOUNT IMPLEMENTATION
// ==========================================

ChequingAccount::ChequingAccount(double init_balance, double fee)
    : Account(init_balance), transactionFee(fee)
{
    if (!std::isfinite(fee) || fee < 0.0)
    {
        throw std::invalid_argument(
            "Transaction fee must be a valid non-negative amount.");
    }
}

// Withdraw money including transaction fee
bool ChequingAccount::withdraw(double amount)
{
    if (!std::isfinite(amount) || amount < 1000.0)
    {
        throw std::invalid_argument(
            "Withdrawal amount must be at least $1000.");
    }

    double totalRequired = amount + transactionFee;

    if (!std::isfinite(totalRequired))
    {
        throw std::overflow_error(
            "Total withdrawal amount is too large.");
    }

    if (totalRequired > getBalance())
    {
        return false;
    }

    // Record both transactions before changing balance
    addTransaction(Transaction(amount, "Withdrawal"));

    addTransaction(Transaction(transactionFee,
                               "Chequing Transaction Fee"));

    setBalance(getBalance() - totalRequired);

    return true;
}
