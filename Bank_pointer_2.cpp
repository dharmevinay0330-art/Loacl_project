#include <iostream>
#include <string>
#include <vector>
#include <fstream>
using namespace std;
// BASE CLASS
class BankAccount
{
protected:
    string CustomerName;
    int CustomerID;
    float Balance;
    string Type;

public:
    virtual void Debit(float amount) = 0;
    virtual void credit(float amount) = 0; // ABSTACT FUNCTION
    virtual void setData()
    {
        cout << "Enter your name :\n";
        cin.ignore(1000, '\n');
        getline(cin, CustomerName);
        cout << "Generate your ID :\n"; // GET DATA FROM USER
        cin >> CustomerID;
        cout << "enter your balance :\n";
        cin >> Balance;
        cout << "Account created successfully!\n";
    }
    void setOldDataFromFile(string name, int id, string type, float balance)
    {
        CustomerName = name;
        CustomerID = id;
        Balance = balance; // GET OLD DATA FROM TXT FILE FOR RELOAD OLD DATA IN CODE
        Type = type;
    }
    string getCustomerName()
    {
        return CustomerName;
    }
    int getCustomerID()
    {
        return CustomerID;
    }
    float getBalance()
    {
        return Balance;
    }
    virtual string getAccountType() = 0;
    virtual ~BankAccount() {}; // DISTRUCTOR FOR ERASE DINAMICALLY DATA FROM SYSTEM
};
// DERIVED CLASS

class SavingAccount : public BankAccount
{
private:
public:
    string Type = "SAVING";
    string getAccountType() override
    {
        return Type;
    };
    void credit(float Amount) override
    {
        Balance = Balance + Amount;
        cout << " Amount credited successfully.\n";
    }
    void Debit(float Amount) override
    {
        if (Amount > Balance)
        {
            cout << "Insufficient Balance !!! " << endl;
        }
        else
        {
            Balance = Balance - Amount;
            cout << " Amount Withdrawal successfully.\n";
        }
    }
    void setData() override
    {
        cout << "\n===== Create Saving Account =====\n";
        cout << "Enter your name :\n";
        cin.ignore(1000, '\n');
        getline(cin, CustomerName);
        cout << "Generate your ID :\n";
        cin >> CustomerID;
        cout << "enter your balance :\n";
        cin >> Balance;
        cout << "Account created successfully!\n";
    }
};
// DERIVED CLASS

class CurrentAccount : public BankAccount
{
    int OverDraftAmount;
    float CurrentAmount;

public:
    string Type = "CURRENT";
    string getAccountType() override
    {
        return Type;
    };
    void credit(float CurrentAmount) override
    {
        Balance = Balance + CurrentAmount;
        cout << " Amount credited successfully.\n";
    }
    void Debit(float OverDraftAmount) override
    {
        if (OverDraftAmount > Balance)
        {
            cout << "Insufficient Balance !!! " << endl;
        }
        else
        {
            Balance = Balance - OverDraftAmount;
            cout << " Amount Withdrawal successfully.\n";
        }
    }
    void setData() override
    {
        cout << "\n===== Create current Account =====\n";
        cout << "Enter your name :\n";
        cin.ignore(1000, '\n');
        getline(cin, CustomerName);
        cout << "Generate your ID :\n";
        cin >> CustomerID;
        cout << "enter your balance :\n";
        cin >> Balance;
        cout << "Account created successfully!\n";
    }
};
int main()
{
    ofstream file;
    float amount;
    int id;
    int choice;
    string Header;
    vector<BankAccount *> Account;        // DECLEAR VECTOR POINTER FOE BASE CLASS
    ifstream OldFile("BANK_DETAILS.txt"); // GET HEADER FROM OLD FILE AND SET TXT POINTER IN NEXT LINE
    getline(OldFile, Header);
    if (!OldFile)
    {
        cout << "File NOT Found\n";
    }
    else
    {
        string name, type;
        int id;
        float balance;
        cin.ignore(1000, '\n');
        while (getline(OldFile, name, '\t') && OldFile >> id >> type >> balance)// GET ACCOUNT DETAIL FROM OLD FILE SAVE IN VECTOR
        { 
            if (type == "SAVING")
            {
                BankAccount *acc = new SavingAccount;
                acc->setOldDataFromFile(name, id, type, balance); // CHECK ACCOUNT IS SAVING OR CURRENT AND STORE IN VECTOR
                Account.push_back(acc);
            }
            else
            {
                BankAccount *acc = new CurrentAccount;
                acc->setOldDataFromFile(name, id, type, balance);
                Account.push_back(acc);
            }
        }
    };

    while (true)
    {
        cout << "======= Bank Account Menu =========\n";
        cout << "1. Create saving bank account.\n";
        cout << "2. Create current bank account.\n";
        cout << "3. Withdraw amount.\n";
        cout << "4. Credit amount.\n";
        cout << "5. Display  balance.\n";
        cout << "6. Exit menu.\n";
        cout << "Enter your choice (1 to 6 ).\n";
        cin >> choice;
        if (cin.fail())
        {
            cin.clear(); // INPUT EROR HANDLING
            cin.ignore();
            cout << "Enter valid input :\n";
        }
        else
        {
            switch (choice)
            {
            case 1:
            {
                BankAccount *s = new SavingAccount();
                s->setData();
                Account.push_back(s);
            }

            break;
            case 2:
            {
                BankAccount *c = new CurrentAccount();
                c->setData();
                Account.push_back(c);
            }
            break;
            case 3:

            {
                bool found = false;
                cout << "enter your ID.\n";
                cin >> id;
                for (auto acc : Account)
                {
                    if (acc->getCustomerID() == id)
                    {
                        cout << "Enter the amount to withdraw :\n";
                        cin >> amount;
                        acc->Debit(amount);
                        found = true;
                    }
                }
                if (!found)
                {
                    cout << "invalid ID : NOT MATCH \n";
                }
            }

            break;
            case 4:

            {
                bool found = false;
                cout << "enter your ID.\n";
                cin >> id;

                for (auto acc : Account)
                {
                    if (acc->getCustomerID() == id)
                    {
                        cout << "Enter the amount to deposit :\n";
                        cin >> amount;
                        acc->credit(amount);
                        found = true;
                    }
                }

                if (!found)
                {
                    cout << "ID NOT MATCH> \n";
                }
            }
            break;
            case 5:
                if (Account.empty())
                {
                    cout << " There was no any account add.\n";
                }
                else
                {
                    {
                        bool found = false;
                        cout << "enter your ID.\n";
                        cin >> id;

                        for (auto acc : Account)
                        {
                            if (acc->getCustomerID() == id)
                            {
                                cout << "Account holder name : " << acc->getCustomerName() << "\n";
                                cout << "Account ID : " << acc->getCustomerID() << "\n";
                                cout << "Account balance : " << acc->getBalance() << " \n";
                                found = true;
                            }
                        }

                        if (!found)
                        {
                            cout << "ID NOT MATCH> \n";
                        }
                    }
                }

                break;

            case 6:

            {
                fstream file("BANK_DETAILS.txt", ios::out); // ERASE OLD TXT FILE  DATA AND ADDING UPDATED DATA
                file << "NAME\tID\tTYPE\tBALANCE\n";
                BankAccount *acc;
                for (auto acc : Account)
                {
                    file << acc->getCustomerName() << "\t";
                    file << acc->getCustomerID() << "\t"; // ADD UPDATED DATA IN TXT FILE
                    file << acc->getAccountType() << "\t";
                    file << acc->getBalance() << " \n";
                }
                file.close();
                for (auto acc : Account)
                {
                    delete acc;
                }
                Account.clear();
                cout << "Successfully saved details and exiting programm !!!!\n";
                return 0;
            }
            default:
                cout << "Enter valid input :\n";
                break;
            }
        }
    }

    return 0;
}