#include <iostream>
#include <string>
#include <vector>
#include <fstream>
using namespace std;

class BankAccount
{
protected:
    string CustomerName;
    int CustomerID;
    float Balance;

public:
    virtual void Debit(float amount) = 0;
    virtual void credit(float amount) = 0;
    virtual void setData()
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
    virtual ~BankAccount() {};
};

class SavingAccount : public BankAccount
{
private:
public:
    float Amount;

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
     void setData()override{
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
class CurrentAccount : public BankAccount
{
    int OverDraftAmount;
    float CurrentAmount;

public:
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
     void setData()override{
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
    vector<BankAccount *> Account;

    while (true)
    {
        cout << "======= Bank Account Menu =========\n";
        cout << "1. Creat saving bank account.\n";
        cout << "2. Creat current bank account.\n";
        cout << "3. Withdraw amount.\n";
        cout << "4. Credit amount.\n";
        cout << "5. Display  balance.\n";
        cout << "6. Exit menu.\n";
        cout << "Enter your choice (1 to 6 ).\n";
        cin >> choice;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore();
            cout << "Enter valid input :\n";
        }
        else
        {
            switch (choice)
            {
            case 1:
                {BankAccount *s = new SavingAccount();
                s->setData();
                Account.push_back(s);

                file.open("BANK_DETAILS.txt", ios::app);
                file << "====== SAVING ACCOUNT ======\n";
                file << "Account holder name : " << s->getCustomerName() << " \n";
                file << "Account ID : " << s->getCustomerID() << " \n";
                file << "Account balance : " << s->getBalance() << " \n";
                file << "======--------======\n";
                file.close();}

                break;
            case 2:
                {BankAccount *c = new CurrentAccount();
                c->setData();
                Account.push_back(c);
                file.open("BANK_DETAILS.txt", ios::app);
                file << "====== CURRENT ACCOUNT ======\n";
                file << "Account holder name : " << c->getCustomerName() << " \n";
                file << "Account ID : " << c->getCustomerID() << " \n";
                file << "Account balance : " << c->getBalance() << " \n";
                file << "======--------======\n";
                file.close();
}
                break;
            case 3:

            {
                bool found = false;
                cout << "enter your ID.\n";
                cin >> id;
                for (int i = 0; i < Account.size(); i++)
                {
                    if (Account[i]->getCustomerID() == id)
                    {
                        cout << "Enter the amount to withdraw :\n";
                        cin >> amount;
                        Account[i]->Debit(amount);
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

                for (int i = 0; i < Account.size(); i++)
                {
                    if (Account[i]->getCustomerID() == id)
                    {
                        cout << "Enter the amount to deposit :\n";
                        cin >> amount;
                        Account[i]->credit(amount);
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

                        for (int i = 0; i < Account.size(); i++)
                        {
                            if (Account[i]->getCustomerID() == id)
                            {
                                cout << "Account holder name : " << Account[i]->getCustomerName() << " \n";
                                cout << "Account ID : " << Account[i]->getCustomerID() << " \n";
                                cout << "Account balance : " << Account[i]->getBalance() << " \n";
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
              for (int i = 0; i < Account.size(); i++)
                {
                    delete Account[i];
                }
                cout << "Sussenfully add details and exiting programm !!!!\n";
                return 0;
            default:
                cout << "Enter valid input :\n";
                break;
            }
        }
    }

    return 0;
}