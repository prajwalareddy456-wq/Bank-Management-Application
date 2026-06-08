#include <iostream>
#include <fstream>
#include <string>
using namespace std;


// Base Class
class Account{
protected:
    int accountNumber;
    string name;
    double balance;

public:

    // Constructor
    Account(){
        accountNumber = 0;
        name = "";
        balance = 0;
    }


    Account(int acc, string n, double b){
        accountNumber = acc;
        name = n;
        balance = b;
    }


    // Virtual Function (Polymorphism)
    virtual void display(){
        cout << "\nAccount Number : " << accountNumber;
        cout << "\nCustomer Name   : " << name;
        cout << "\nBalance         : " << balance << endl;
    }


    int getAccount(){
        return accountNumber;
    }


    double getBalance(){
        return balance;
    }


    string getName(){
        return name;
    }


    virtual void deposit(double amount){
        balance += amount;
        cout << "\nAmount Deposited Successfully";
    }


    virtual void withdraw(double amount){
        if(amount <= balance)
        {
            balance -= amount;
            cout << "\nWithdrawal Successful";
        }

        else
        {
            cout << "\nInsufficient Balance";
        }
    }


    // Destructor
    virtual ~Account(){
        cout << "\nAccount object destroyed";
    }

};



// Derived Class
class BankAccount : public Account{

public:

    BankAccount()
    {

    }


    BankAccount(int acc,string n,double b)
        :Account(acc,n,b)
    {

    }


    void display() override{
        cout << "\n----- Customer Details -----";
        Account::display();
    }


};




// File Management Class
class Bank{

private:

    BankAccount customer;


public:


    void createAccount(){
        int acc;
        string name;
        double bal;


        cout<<"\nEnter Account Number : ";
        cin>>acc;


        cin.ignore();

        cout<<"Enter Customer Name : ";
        getline(cin,name);


        cout<<"Enter Initial Deposit : ";
        cin>>bal;



        customer = BankAccount(acc,name,bal);



        saveData();


        cout<<"\nAccount Created Successfully";

    }





    void saveData(){

        ofstream file("customer.txt");


        if(file)
        {

            file<<customer.getAccount()<<endl;
            file<<customer.getName()<<endl;
            file<<customer.getBalance()<<endl;


            file.close();

        }

    }





    void loadData(){

        ifstream file("customer.txt");


        int acc;
        string name;
        double bal;



        if(file)
        {

            file>>acc;

            file.ignore();

            getline(file,name);

            file>>bal;


            customer = BankAccount(acc,name,bal);

            file.close();

        }

    }





    void depositMoney(){

        double amount;

        cout<<"\nEnter Deposit Amount : ";
        cin>>amount;


        customer.deposit(amount);


        saveData();

    }





    void withdrawMoney(){

        double amount;


        cout<<"\nEnter Withdrawal Amount : ";
        cin>>amount;



        customer.withdraw(amount);


        saveData();

    }





    void showBalance(){

        customer.display();

    }



};





int main(){

    Bank bank;


    bank.loadData();


    int choice;



    do{

        cout<<"\n\n===== BANK MANAGEMENT SYSTEM =====";

        cout<<"\n1. Create Account";

        cout<<"\n2. Deposit Money";

        cout<<"\n3. Withdraw Money";

        cout<<"\n4. Balance Enquiry";

        cout<<"\n5. Exit";


        cout<<"\nEnter Choice : ";

        cin>>choice;



        switch(choice){


        case 1:

            bank.createAccount();

            break;



        case 2:

            bank.depositMoney();

            break;



        case 3:

            bank.withdrawMoney();

            break;



        case 4:

            bank.showBalance();

            break;



        case 5:

            cout<<"\nThank You For Using Banking System";

            break;



        default:

            cout<<"\nInvalid Choice";

        }



    }while(choice!=5);



    return 0;

}
