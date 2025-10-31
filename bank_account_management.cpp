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
string getCustomerName(){
    return CustomerName;
}
int getCustomerID(){
    return CustomerID ;
}
float getBalance(){
    return Balance;
}
};

class SavingAccount : public BankAccount
{
private:
public:
    float Amount;

    void credit(float Amount)
    {
        Balance = Balance + Amount;
        cout<<" Amount credited successfully.\n";
    }
    void Debit(float Amount)
    {
        if (Amount > Balance)
        {
            cout << "Insufficient Balance !!! " << endl;
        }
        else
        {
            Balance = Balance - Amount;
        cout<<" Amount Withdrawal successfully.\n";

        }
    }
    void setData(){
        cout << "\n===== Create Saving Account =====\n";
        cout<<"Enter your name :\n";
        cin.ignore(1000,'\n');

        getline(cin,CustomerName);
        cout<<"Generate your ID :\n";
        cin>>CustomerID;
        cout<<"enter your balance :\n";
        cin>>Balance;
        cout << "Account created successfully!\n";
    }
 };
class CurrentAccount : public BankAccount 
{
    int OverDraftAmount;
    float CurrentAmount ;
    public:
        void credit(float CurrentAmount)
    {
        Balance = Balance +CurrentAmount;
        cout<<" Amount credited successfully.\n";

    }
    void Debit(float OverDraftAmount)
    {
        if (OverDraftAmount > Balance)
        {
            cout << "Insufficient Balance !!! " << endl;
        }
        else
        {
            Balance = Balance - OverDraftAmount;
        cout<<" Amount Withdrawal successfully.\n";

        }
    }
    void setData(){
        cout << "\n===== Create Current Account =====\n";
        cin.ignore(1000,'\n');
        cout<<"Enter your name :\n";
        getline(cin,CustomerName);
        cout<<"Generate your ID :\n";
        cin>>CustomerID;
        cout<<"enter your balance :\n";
        cin>>Balance;
         cout << "Account created successfully!\n";
    }
};
int main()
{
    float amount;
    int id;
    int choice;
     vector <SavingAccount> SAccount;
     vector <CurrentAccount> CAccount;
    while (true)
    { 
    cout<<"======= Bank Account Menu =========\n";
    cout<<"1. Creat saving bank account.\n";
    cout<<"2. Creat current bank account.\n";
    cout<<"3. Withdraw amount.\n";
    cout<<"4. Credit amount.\n";
    cout<<"5. Display  balance.\n";
    cout<<"6. Exit menu.\n";
    cout<<"Enter your choice (1 to 6 ).\n";
    cin>>choice;
    if(cin.fail()){
        cin.clear();
        cin.ignore();
        cout<<"Enter valid input :\n";
    }
    else{
        switch (choice)
        {
        case 1:
        if(SAccount.size()==4){
            cout<<"saving account storage is full.\n";
        }
        else
        {
            SavingAccount s;
            s.setData(); 
            SAccount.push_back(s);
         }
            break;
        case 2:
        if(CAccount.size()==4){
            cout<<"current account storage is full.\n";
        }
        else
        {
            CurrentAccount c;
            c.setData(); 
            CAccount.push_back(c);
         }
            break;
        case 3:
        
        {bool found = false;
        cout<<"enter your ID.\n";
        cin>>id;
        for(int i=0;i<SAccount.size();i++){
            if(SAccount[i].getCustomerID()==id){
        cout<<"Enter the amount to withdraw :\n";
         cin>>amount;
         SAccount[i].Debit(amount);
         found = true;
            }
        }
        for(int i=0;i<CAccount.size();i++){
            if(CAccount[i].getCustomerID()==id){
        cout<<"Enter the amount to withdraw :\n";
         cin>>amount;
         CAccount[i].Debit(amount);
         found = true;
            }
        }
         if(!found){
            cout<<"invalid ID : NOT MATCH \n";
         }}

            break;
        case 4:
         
       { bool found = false;
        cout<<"enter your ID.\n";
        cin>>id;

        for(int i=0;i<SAccount.size();i++){
            if(SAccount[i].getCustomerID()==id){
        cout<<"Enter the amount to deposit :\n";
         cin>>amount;
         SAccount[i].credit(amount);
         found = true;
            }
        }
        for(int i=0;i<CAccount.size();i++){
            if(CAccount[i].getCustomerID()==id){
        cout<<"Enter the amount to deposit :\n";
         cin>>amount;
         CAccount[i].credit(amount);
         found = true;
            }
        }
         if(!found){
            cout<<"ID NOT MATCH> \n";
         }
}
            break;
        case 5:
        if(SAccount.size()==0 && CAccount.size()==0 ){
            cout<<" There was no any account add.\n";
        }
        else
       {  
        {bool found = false;
        cout<<"enter your ID.\n";
        cin>>id;

        for(int i=0;i<SAccount.size();i++){
            if(SAccount[i].getCustomerID()==id){
         cout<<"Account holder name : "<<SAccount[i].getCustomerName()<<" \n";
         cout<<"Account ID : "<<SAccount[i].getCustomerID()<<" \n";
         cout<<"Account balance : "<<SAccount[i].getBalance()<<" \n";
         found = true;
            }
        }
        for(int i=0;i<CAccount.size();i++){
            if(CAccount[i].getCustomerID()==id){
         cout<<"Account holder name : "<<CAccount[i].getCustomerName()<<" \n";
         cout<<"Account ID : "<<CAccount[i].getCustomerID()<<" \n";
         cout<<"Account balance : "<<CAccount[i].getBalance()<<" \n";
         found = true;
            }
        }
         if(!found){
            cout<<"ID NOT MATCH> \n";
         }}}

            break;
               
        case 6:
             cout<<"Sussenfully add details and exiting programm !!!!\n";
           return 0;
        default:
        cout<<"Enter valid input :\n";
            break;
        }
    }
    }
    
    return 0;
}