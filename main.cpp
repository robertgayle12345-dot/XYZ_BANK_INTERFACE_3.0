
#include <iostream>
#include <iomanip>
#include <limits>
#include <fstream>
#include <stdexcept>
#include <string>

#include "account.h"

using namespace std;

// ==========================================
// SAVE TRANSACTION REPORTS TO FILE
// ==========================================

void saveTransactionReports(const SavingsAccount& savings,
                            const ChequingAccount& chequing)
{
    string report =
        "XYZ BANK TRANSACTION REPORT\n"
        "===========================\n\n"
        "SAVINGS ACCOUNT\n"
        "---------------\n" + savings.report() +
        "\nCHEQUING ACCOUNT\n"
        "----------------\n" + chequing.report();

    bool saved = false;

    // First attempt: Save to C:\ drive
    try
    {
        ofstream output("C:\\transactions.txt");

        if (!output)
        {
            throw runtime_error(
                "Unable to open C:\\transactions.txt");
        }

        output << report;

        if (!output)
        {
            throw runtime_error(
                "Failed to write transaction report.");
        }

        output.close();

        if (!output)
        {
            throw runtime_error(
                "Failed to close transaction report.");
        }

        cout << "\nTransaction report successfully saved to "
             << "C:\\transactions.txt\n";

        saved = true;
    }
    catch (const exception& error)
    {
        cerr << "\nUnable to save report to C:\\ drive: "
             << error.what() << endl;
    }

    // Second attempt: Save to project folder
    if (!saved)
    {
        try
        {
            ofstream fallback("transactions.txt");

            if (!fallback)
            {
                throw runtime_error(
                    "Unable to open local transactions.txt");
            }

            fallback << report;

            if (!fallback)
            {
                throw runtime_error(
                    "Failed to write local transaction report.");
            }

            fallback.close();

            if (!fallback)
            {
                throw runtime_error(
                    "Failed to close local transaction report.");
            }

            cout << "\nTransaction report successfully saved "
                 << "in the project folder as transactions.txt\n";
        }
        catch (const exception& error)
        {
            cerr << "\nUnable to save local fallback report: "
                 << error.what() << endl;
        }
    }
}

// ==========================================
// DISPLAY ATM MENU
// ==========================================

void displayMenu(const Account* activeAccount,
                 const SavingsAccount& savings,
                 const ChequingAccount& chequing)
{
    string accountLabel = (activeAccount == &savings)
        ? "Savings Account"
        : (activeAccount == &chequing
            ? "Chequing Account" : "None");

    cout << "\n============================================\n";
    cout << "             XYZ BANK ATM SYSTEM            \n";
    cout << " Active Account: " << accountLabel << "\n";
    cout << "============================================\n";

    cout << " 1. Check Account Balance\n";
    cout << " 2. Deposit Money\n";
    cout << " 3. Withdraw Money (Chequing applies fee)\n";
    cout << " 4. Calculate & Apply Interest (Savings)\n";
    cout << " 5. View & Save Transaction Reports\n";
    cout << " 6. Exit Program\n";

    cout << "============================================\n";
    cout << "Select your transaction type (1-6): ";
}

// ==========================================
// PAUSE PROGRAM
// ==========================================

void pauseAndContinue()
{
    cout << "\nPress Enter to return to main menu...";

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// ==========================================
// MAIN PROGRAM
// ==========================================

int main()
{
    cout << fixed << setprecision(2);

    try
    {
        // Welcome Banner
        cout << "============================================\n";
        cout << "          WELCOME TO XYZ BANK SYSTEM        \n";
        cout << "       Object-Oriented Inheritance ATM      \n";
        cout << "============================================\n\n";

        // ==================================
        // CREATE ACCOUNT OBJECTS
        // ==================================

        SavingsAccount mySavings(2500.00, 0.05);

        ChequingAccount myChequing(1500.00, 2.50);

        // ==================================
        // SELECT ACCOUNT TYPE
        // ==================================

        Account* activeAccount = nullptr;

        int accountType = 0;

        while (true)
        {
            cout << "\nSelect Account Type:\n";
            cout << "1. Savings Account\n";
            cout << "2. Chequing Account\n";
            cout << "Enter choice (1-2): ";

            if (!(cin >> accountType))
            {
                cout << "Invalid input. Please enter 1 or 2.\n";

                cin.clear();

                cin.ignore(
                    numeric_limits<streamsize>::max(), '\n');

                continue;
            }

            if (accountType == 1)
            {
                activeAccount = &mySavings;

                cout << "\nSavings Account selected.\n";

                break;
            }

            if (accountType == 2)
            {
                activeAccount = &myChequing;

                cout << "\nChequing Account selected.\n";

                break;
            }

            cout << "Invalid account type selected.\n";
        }

        int choice = 0;
        double amount = 0.0;

        // ==================================
        // ATM MENU LOOP
        // ==================================

        while (true)
        {
            displayMenu(activeAccount, mySavings, myChequing);

            if (!(cin >> choice))
            {
                cout << "Invalid input. Please enter a number.\n";

                cin.clear();

                cin.ignore(
                    numeric_limits<streamsize>::max(), '\n');

                continue;
            }

            if (choice == 6)
            {
                cout << "\nThank you for banking with XYZ Bank.\n";
                cout << "Goodbye!\n";

                break;
            }

            if (choice < 1 || choice > 6)
            {
                cout << "\nInvalid menu selection.\n";

                pauseAndContinue();

                continue;
            }

            switch (choice)
            {
                // ==================================
                // OPTION 1: CHECK BALANCE
                // ==================================

                case 1:
                {
                    try
                    {
                        double balance = activeAccount->getBalance();

                        // Record balance query
                        activeAccount->addTransaction(
                            Transaction(balance, "Balance Query"));

                        cout << "\nCurrent Account Balance: $"
                             << balance << endl;
                    }
                    catch (const exception& error)
                    {
                        cerr << "\nUnable to check balance: "
                             << error.what() << endl;
                    }

                    pauseAndContinue();

                    break;
                }

                // ==================================
                // OPTION 2: DEPOSIT MONEY
                // ==================================

                case 2:
                {
                    try
                    {
                        cout << "\nEnter amount to deposit: $";

                        if (!(cin >> amount))
                        {
                            cin.clear();

                            cin.ignore(
                                numeric_limits<streamsize>::max(),
                                '\n');

                            throw invalid_argument(
                                "Invalid amount entered.");
                        }

                        if (!activeAccount->deposit(amount))
                        {
                            throw runtime_error(
                                "Deposit could not be completed.");
                        }

                        cout << "Deposit successful!\n";

                        cout << "Updated Balance: $"
                             << activeAccount->getBalance()
                             << endl;
                    }
                    catch (const exception& error)
                    {
                        cerr << "\nTransaction error: "
                             << error.what() << endl;
                    }

                    pauseAndContinue();

                    break;
                }

                // ==================================
                // OPTION 3: WITHDRAW MONEY
                // ==================================

                case 3:
                {
                    try
                    {
                        cout << "\nEnter amount to withdraw: $";

                        if (!(cin >> amount))
                        {
                            cin.clear();

                            cin.ignore(
                                numeric_limits<streamsize>::max(),
                                '\n');

                            throw invalid_argument(
                                "Invalid amount entered.");
                        }

                        if (!activeAccount->withdraw(amount))
                        {
                            throw runtime_error(
                                "Insufficient funds or invalid withdrawal.");
                        }

                        cout << "\nWithdrawal successful!\n";

                        cout << "Updated Balance: $"
                             << activeAccount->getBalance()
                             << endl;
                    }
                    catch (const exception& error)
                    {
                        cerr << "\nTransaction error: "
                             << error.what() << endl;
                    }

                    pauseAndContinue();

                    break;
                }

                // ==================================
                // OPTION 4: CALCULATE INTEREST
                // ==================================

                case 4:
                {
                    try
                    {
                        if (activeAccount != &mySavings)
                        {
                            cout << "\nInterest calculation is only "
                                 << "available for Savings Account.\n";

                            pauseAndContinue();

                            break;
                        }

                        cout << "\n--- SAVINGS ACCOUNT INTEREST ---\n";

                        double interest = mySavings.calcInterest();

                        if (!mySavings.applyInterest())
                        {
                            throw runtime_error(
                                "No interest earned to apply.");
                        }

                        cout << "Interest Earned: $"
                             << interest << endl;

                        cout << "New Savings Balance: $"
                             << mySavings.getBalance() << endl;
                    }
                    catch (const exception& error)
                    {
                        cerr << "\nInterest error: "
                             << error.what() << endl;
                    }

                    pauseAndContinue();

                    break;
                }

                // ==================================
                // OPTION 5: VIEW & SAVE REPORTS
                // ==================================

                case 5:
                {
                    try
                    {
                        // Record report requests
                        mySavings.addTransaction(
                            Transaction(
                                0.0, "Transaction Report Viewed"));

                        myChequing.addTransaction(
                            Transaction(
                                0.0, "Transaction Report Viewed"));

                        cout << "\n--- SAVINGS ACCOUNT REPORT ---\n";

                        cout << mySavings.report();

                        cout << "\n--- CHEQUING ACCOUNT REPORT ---\n";

                        cout << myChequing.report();

                        // Save reports to file
                        saveTransactionReports(
                            mySavings, myChequing);
                    }
                    catch (const exception& error)
                    {
                        cerr << "\nUnable to generate transaction "
                             << "report: " << error.what() << endl;
                    }

                    pauseAndContinue();

                    break;
                }

                default:
                {
                    cout << "Invalid selection.\n";

                    pauseAndContinue();

                    break;
                }
            }
        }
    }
    catch (const exception& error)
    {
        cerr << "\nA serious application error occurred: "
             << error.what() << endl;

        return 1;
    }

    return 0;
}
