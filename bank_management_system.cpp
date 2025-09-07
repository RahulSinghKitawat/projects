#include<iostream>
#include<fstream>
#include<vector>
using namespace std;
// creating an class of name bank
class bank{
    int account_no = 0;
    string name = "";
    int balance = 0;
    int password = 0;

    int pincode = 0;
    string gender = "";
    string phone_No = "";
    string email = "";
    int day=0,month=0,year=0;

    public:
        void create(){
            cin.ignore();
            cout<<"enter your Name: "<<endl;
            getline(cin,name);

            cout<<"enter your birth Date: day - ";
            cin>>day;
            cout<<"month - ";
            cin>>month;
            cout<<"year - ";
            cin>>year;
            cout<<"enter your gender: "<<endl;
            cin>>gender;
            cout<<"enter your pincode: "<<endl;
            cin>>pincode;
            cout<<"enter your phone no: "<<endl;
            cin>>phone_No;
            cout<<"enter your email: "<<endl;
            cin>>email;
        
            account_no = (rand()%1000000) +1;
            cout<<"\nyour account no is "<<account_no;
            
            create_pass();
        }
        void create_pass(){
            cout<<"\ncreate a pin : ";
            cin>>password;
        }
        void Current_bal(){
            cout<<"current balance : "<<balance<<endl;
        }
        void withdraw(){
            if(balance == 0){
                cout<<"this account has not sufficient balance to withdraw!"<<endl;
                return;
            }
            int withdraw;
            cout<<"enter money that you want to withdraw : "<<endl;
            cin>>withdraw;
            if(withdraw<0){
                cout<<"withdrawal amount must be positive!"<<endl;
            }else
            if(withdraw>balance){
                cout<<"insufficient balance!"<<endl;
            }else{
            balance -= withdraw;
            cout<<"withdrawed balance : "<<withdraw<<endl;
            }
            
        }

        void deposit(){
            int Deposit;
            cout<<"enter money that you want to deposit : "<<endl;
            cin>>Deposit;
            if(Deposit<=0){
                cout<<"deposit amount should be positive!"<<endl;
            }else{
            balance+=Deposit;
            Current_bal();
            }
        }
        void modify_account(){
            int val;
            cout<<"1.change email \n2.change phone no\n3.change address\n4.change name"<<endl;
            cout<<"enter your choice : ";
            cin>>val;
            switch (val)
            {
            case 1:
                cout<<"change email : ";
                cin>>email;
                break;
            case 2:
                cout<<"change phone no : ";
                cin>>phone_No;
                break;
            case 3:
                cout<<"change pincode : ";
                cin>>pincode;
                break;
            case 4:
                cout<<"change name : ";
                cin.ignore();
                getline(cin,name);
                break;
            
            default:
                cout<<"invalid choice"<<endl;
                break;
            }
        }
        void delete_acc(){
            account_no = 0;
            name = "";
            gender = "";
            pincode = 0;
            phone_No = "";
            email = "";
            balance = 0;
        }
        void display(){
            cout<<"account no. :"<<account_no<<endl;
            cout<<"name: "<<name<<endl;
            cout<<"birthdate: "<<day<<"/"<<month<<"/"<<year<<endl;
            cout<<"gender: "<<gender<<endl;
            cout<<"pincode: "<<pincode<<endl;
            cout<<"email: "<<email<<endl;
            cout<<"phone no: "<<phone_No<<endl;
        }
        bool verification(){
            int pin;
            cout<<"enter pin: "<<endl;
            cin>>pin;
            if(pin==password){
                return true;
            }else{
                cout<<"wrong pin!"<<endl;
                return false;
            }

        }
        void SaveToFile(ofstream &save){
            save <<account_no<<'\n'<<name<<'\n'<<gender<<' '<<day<<' '<<month<<' ';
            save <<year<<'\n'<<pincode<<'\n'<<password<<'\n'<<email<<'\n'<<phone_No<<'\n'<<balance<<'\n'; 
        }

        void LoadFromFile(ifstream &save){
            save >>account_no;
            save.ignore();
            getline(save,name);
            save >>gender;
            save >>day>>month>>year;
            save >>pincode>>password;
            save.ignore();
            getline(save,email);
            getline(save,phone_No);
            save >>balance;
        }
        void SaveAllAccounts(vector<bank> &accounts,string filename){
            ofstream save(filename);
            save << accounts.size()<<"\n";

            for (int i = 0; i < accounts.size(); i++)
            {
                accounts[i].SaveToFile(save);
            }
            save.close();
            
        }
        bool LoadAllAccounts(vector<bank> &accounts,string filename){
            ifstream Load(filename);
            if(!Load){
                return false;
            }
            int total;
            Load >> total;
            Load.ignore();

            for (int i = 0; i < total; i++)
            {
                bank b;
                b.LoadFromFile(Load);
                accounts.push_back(b);
            }
            Load.close();
            return true;
            
        }
        int get_Account_no(){
            return account_no;
        }
        void account_access(vector<bank> &accounts,int index){
            int choice;
        do{
            cout<<"1.check balance\n2.Withdraw money\n3.Deposit money \n4.personal details \n5.Modify Account\n6.save account\n7.exit"<<endl;
            cout<<"enter your choice: "<<endl;
            cin>>choice;
        switch(choice)
        {
        case 1:
            accounts[index].Current_bal();
            break;
            case 2:
            accounts[index].withdraw();
            SaveAllAccounts(accounts,"data_of_accounts.txt");
            break;
            case 3:
            accounts[index].deposit();
            SaveAllAccounts(accounts,"data_of_accounts.txt");
            break;
            case 4:
            accounts[index].display();
            break;
            case 5:
            accounts[index].modify_account();
            SaveAllAccounts(accounts,"data_of_accounts.txt");
            break;
            case 6:{
            SaveAllAccounts(accounts,"data_of_accounts.txt");
            cout<<"all account saved."<<endl;
            break;
            }
        case 7:
            return;
            break;
        default:
            break;
        }
    }while(choice!=7);
    }
};
int findAccount(vector<bank> &accounts,int accountNo){
    for (int i = 0; i < accounts.size(); i++)
    {
        if(accounts[i].get_Account_no()==accountNo){
            return i;
        }
    }
    return -1;
    
}

int main()
{
    srand(time(NULL));

    vector<bank> accounts;

    bank b;
    int acc_no,found;
    int choice;
    do{
        cout<<"=====//menu//=====\n1.create new accounts\n2.login account\n3.save Accounts\n4.exit"<<endl;
        cout<<"enter your choice: "<<endl;
        cin>>choice;
    switch (choice)
    {
    case 1:
        int size;
        cout<<"how many account you want to create : "<<endl;
        cin>>size;
    
        for (int i = 0; i < size; i++)
        {
            b.create();
            accounts.push_back(b);
        }
        break;
    case 2:
        if(b.LoadAllAccounts(accounts,"data_of_accounts.txt")){
        cout<<"account Loaded successfully!"<<endl;

        cout<<"enter your account number : "<<endl;
        cin>>acc_no;

        found = findAccount(accounts,acc_no);
        if(found==-1){
            cout<<"account not found!"<<endl;
            return 0;
        }else{
            cout<<"account found!"<<endl;
        }
        if(accounts[found].verification()){
            b.account_access(accounts,found);
        }else{
        }
    }else{
        cout<<"No Previous Data found!"<<endl;
        return 0;
    }
    break;
    case 3:
        b.SaveAllAccounts(accounts,"data_of_accounts.txt");
        break;
    case 4:
        exit(0);
    default:
        break;
    }
}while(choice!=4);
    return 0;
}
