

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

enum enatmchoices { Quickwithdraw = 1, Normalwithdraw = 2, Deposit = 3, Checkbalance = 4,showallclientsdate = 5, Logout = 6 };

enum enquickwithdraw{first = 20 , second = 50 , third = 100 , fourth = 200 , fifth = 400 , sixth = 600 , seventh = 800,  eighth = 1000 , nine = 0};


const string Fileclientsname = "clients.txt";

struct stclient {

    string accountnumber;
    string pincode;
    string name;
    string phone;
    string accountbalance;
    bool markfordelete = false;
    bool markforupdate = false;
    bool markfordeposit = false;
    bool maarkforwithdraw = false;

};
vector<stclient> vclients;
stclient currentclientlogin;

void login();
void GoBackToMainMenue();
void mainmenuescreen();
void quickwithdrawscreen();
void normalwithdrawscreen();
vector<stclient> saveclientdatetofile(string);
void DepositBalanceToClientByAccountNumber(string,int);

vector <string> spliit(string name, string delim) {
    vector<string> n;
    string sword;
    int pos = 0;
    while ((pos = name.find(delim)) != std::string::npos) {
        sword = name.substr(0, pos);
        if (sword != "") {
            n.push_back(sword);
        }
        name.erase(0, pos + delim.length());
    }
    if (name != "") {
        n.push_back(name);
    }
    return n;

}

stclient ConvertLinetoRecord(string Line, string Seperator = "//")
{

    stclient Client;
    vector<string> vClientData;

    vClientData = spliit(Line, Seperator);

    Client.accountnumber = vClientData[0];
    Client.pincode = vClientData[1];
    Client.name = vClientData[2];
    Client.phone = vClientData[3];
    Client.accountbalance = (vClientData[4]);


    return Client;

}
string joinvectorstring(vector<string> v, string sperator) {
    string tot = "";
    for (string& b : v) {
        tot = tot + b + sperator;
    }
    return tot.substr(0, tot.length() - sperator.length());
}
string clientrecord(stclient client) {
    vector<string> v;
    v.push_back(client.accountnumber);
    v.push_back(client.pincode);
    v.push_back(client.name);
    v.push_back(client.phone);
    v.push_back(client.accountbalance);
    string recordline = joinvectorstring(v, "//");

    return recordline;

}


stclient convertlinetorecord(string line, string sperator = "//") {
    vector <string> v = spliit(line, sperator);
    stclient client;
    client.accountnumber = v[0];
    client.pincode = v[1];
    client.name = v[2];
    client.phone = v[3];
    client.accountbalance = v[4];
    return client;
}
vector<stclient> loadclientdatafromfile(string filename = Fileclientsname) {
    vclients.clear();
    fstream MyFile;
    MyFile.open(filename, ios::in);
    if (MyFile.is_open()) {
        string line;
        stclient client;
        while (getline(MyFile, line)) {
            client = convertlinetorecord(line, "//");
            vclients.push_back(client);
        }
        MyFile.close();
    }
    return vclients;
}

bool checkclientfound(string accountnumber, string pincode) {


    for (int i = 0; i < vclients.size(); i++) {


        if (vclients[i].accountnumber == accountnumber && vclients[i].pincode == pincode) {

            currentclientlogin = vclients[i];
            return true;

        }

    }

    return false;
}

enquickwithdraw readyourquickwithdraw() {

    cout << "\nChoose what do you want to do? [1 to 9] : ";
    int num = 0;
    cin >> num;
    return (enquickwithdraw)num;
}


bool checkisamountwithdrawvalid(int ammountwithdraw) {


    return (stoi(currentclientlogin.accountbalance) >= ammountwithdraw);

}


void quickwithdrawamount(int amountwithdraw) {
    char c;

    if (checkisamountwithdrawvalid(amountwithdraw)) {


        cout << "\nare you sure to perform this transcation ? [y/n] : ";
        cin >> c;

        if (toupper(c) == 'Y') {
            vclients = loadclientdatafromfile();
            DepositBalanceToClientByAccountNumber(currentclientlogin.accountnumber, amountwithdraw * -1);
            currentclientlogin.accountbalance = to_string(stoi(currentclientlogin.accountbalance) - amountwithdraw);
    
        }

  

    }
    else {

        cout << "the amount exceeds your balance , make another choice.\n";
        cout << "press Anykey to continue...\n";
        system("pause>0");
        quickwithdrawscreen();

    }


}

void perfomquickwithdrawoperations(enquickwithdraw choice) {




    switch (choice)
    {

    case 1:

        quickwithdrawamount(enquickwithdraw::first);
        break;

    case 2:
        quickwithdrawamount(enquickwithdraw::second);
        break;


    case 3:
        quickwithdrawamount(enquickwithdraw::third);
        break;



    case 4:
        quickwithdrawamount(enquickwithdraw::fourth);
        break;

    case 5:
        quickwithdrawamount(enquickwithdraw::fifth);
        break;

    case 6:
        quickwithdrawamount(enquickwithdraw::sixth);
        break;

    case 7:
        quickwithdrawamount(enquickwithdraw::seventh);
        break;


    case 8:
        quickwithdrawamount(enquickwithdraw::eighth);
        break;

    case 9:

        mainmenuescreen();
        break;
    }



}


void quickwithdrawscreen() {

    system("cls");
    cout << "------------------------------------------------\n";
    cout << "            Quick withdraw screen               \n";
    cout << "------------------------------------------------\n";

    cout << "\t\t [1] 20  \t\t  [2] 50 \n";
    cout << "\t\t [3] 100 \t\t  [4] 200 \n";
    cout << "\t\t [5] 400 \t\t  [6] 600 \n";
    cout << "\t\t [7] 800 \t\t  [8] 1000 \n";
    cout << "\t\t [9] exit \n";
    cout << "------------------------------------------------\n";
    cout << "\nYour Balance is " << currentclientlogin.accountbalance << endl;

    perfomquickwithdrawoperations(readyourquickwithdraw());
   




}


void performnormalwithdraw(int amountwithdraw) {


    if (checkisamountwithdrawvalid(amountwithdraw)) {

        char c;

        cout << "are you sure to perform this transcation ? [y/n] : ";
        cin >> c;

        if (toupper(c) == 'Y') {

            vclients = loadclientdatafromfile();
            DepositBalanceToClientByAccountNumber(currentclientlogin.accountnumber, amountwithdraw * -1);
            currentclientlogin.accountbalance = to_string(stoi(currentclientlogin.accountbalance) - (amountwithdraw));
           
        }



    }
    else {

        cout << "the amount exceeds your balance , make another choice.\n";
        cout << "\npress Anykey to continue...\n";
        system("pause>0");
        normalwithdrawscreen();

    }
}

void normalwithdrawscreen() {

    system("cls");
    cout << "------------------------------------------------ \n";
    cout << "            Normal withdraw screen               \n";
    cout << "------------------------------------------------ \n";


    int amount = 0;
    do {
        cout << "\nEnter an amount multiple of 5's ? ";
        cin >> amount;
        cout << endl;
    } while (amount % 5 != 0);


    performnormalwithdraw(amount);
   


}

void checkbalanceclient() {

    system("cls");
    cout << "------------------------------------------------\n";
    cout << "               Check Balance screen             \n";
    cout << "------------------------------------------------\n";

    cout << "\nYour Balance is " << currentclientlogin.accountbalance << endl << endl;

   


}

void depositscreen() {

    system("cls");
    cout << "------------------------------------------------\n";
    cout << "               deposit screen                   \n";
    cout << "------------------------------------------------\n";

}
void DepositBalanceToClientByAccountNumber(string AccountNumber, int Amount)
{


        for (stclient& C : vclients)
        {
            if (C.accountnumber == AccountNumber)
            {
                C.accountbalance = to_string(stoi(C.accountbalance) + Amount);
                cout << "\n\nDone Successfully. New balance is: " << (C.accountbalance) <<endl;
                vclients = saveclientdatetofile(Fileclientsname); 
            }

        }


        


}
void Depositchoice() {

    depositscreen();

    int amount = 0;
    cout << "\nEnter a positive Deposit Amount? ";
    cin >> amount;

    char c;

    cout << "\nare you sure to perform this transcation ? [y/n] : ";
    cin >> c;

    if (toupper(c) == 'Y') {
   
        DepositBalanceToClientByAccountNumber(currentclientlogin.accountnumber, amount);
        currentclientlogin.accountbalance = to_string(stoi(currentclientlogin.accountbalance) + amount);
    }

   

}

vector <stclient> saveclientdatetofile(string filename) {

    fstream myfile;
    myfile.open(filename, ios::out);
    string dataline;
    if (myfile.is_open()) {
        for (stclient& c : vclients) {
            if (c.markfordelete == false) {
                dataline = clientrecord(c);
                myfile << dataline << endl;
            }
        }
        myfile.close();
    }
    return vclients;

}

void PrintClientRecord(stclient client) {
    cout << "| " << setw(15) << left << client.accountnumber;
    cout << "| " << setw(14) << left << client.pincode;
    cout << "| " << setw(14) << left << client.name;
    cout << "| " << setw(14) << left << client.phone;
    cout << "| " << setw(14) << left << client.accountbalance;
}
void Printallclientsdata() {

    system("cls");

    cout << "\n\t\t\t\t\tClient List (" << vclients.size() << ")Client(s).";
    cout <<
        "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(14) << "Pin Code";
    cout << "| " << left << setw(14) << "Client Name";
    cout << "| " << left << setw(14) << "Phone";
    cout << "| " << left << setw(14) << "Balance";
    cout <<
        "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    for (stclient& Client : vclients) {
        PrintClientRecord(Client);
        cout << endl;
    }
    cout <<
        "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;



}



void PerformATMChoices(enatmchoices choice) {



    switch (choice)
    {

    case enatmchoices::Quickwithdraw:
        
        quickwithdrawscreen();
        GoBackToMainMenue();
        break;
    case enatmchoices::Normalwithdraw:

        normalwithdrawscreen();
        GoBackToMainMenue();
        break;

    case enatmchoices::Deposit:

        Depositchoice();
        GoBackToMainMenue();
        break;

    case enatmchoices::Checkbalance:

        checkbalanceclient();
        GoBackToMainMenue();
        break;

    case enatmchoices::showallclientsdate:
        Printallclientsdata();
        GoBackToMainMenue();
        break;

    case enatmchoices::Logout:

        login();

    }



}

enatmchoices readyourchoice() {
    cout << "Choose what do you want to do? [1 to 6] : ";
    int num = 0;
    cin >> num;
    return (enatmchoices)num;
}
void GoBackToMainMenue() {
    cout << "\n\nPress any key to go back to Main Menue...";
    system("pause>0");
    mainmenuescreen();
}
void mainmenuescreen() {


    system("cls");
    cout << "===========================================\n";
    cout << "\tATM Main Menue Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] Quick Withdraw.\n";
    cout << "\t[2] Normal Withdraw.\n";
    cout << "\t[3] Deposit.\n";
    cout << "\t[4] Check Balance.\n";
    cout << "\t[5] Show Client List.\n";
    cout << "\t[6] Logout.  \n";
    cout << "===========================================\n";
    PerformATMChoices(readyourchoice());

}
void login() {



    system("cls");
    cout << "-----------------------------\n";
    cout << "         login screen        \n";
    cout << "_____________________________\n";

    string accountnumber;
    string pincode;

    cout << "\nenter accountnumber ? ";
    cin >> accountnumber;
    cout << "\nenter pincode ? ";
    cin >> pincode;

    while (!checkclientfound(accountnumber, pincode)) {

        cout << "\ninvalid accountnumber or pincode \n\n";
        cout << "enter accountnumber ? ";
        cin >> accountnumber;
        cout << "\nenter pincode ? ";
        cin >> pincode;

    }

    mainmenuescreen();
}

int main()
{

    vclients = loadclientdatafromfile();

    login();
    


}






