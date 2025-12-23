#include<iostream>
#include<string>
#include<iomanip>
#include<vector>
#include<fstream>

using namespace std;

string FileName = "clientsdata";
string delma = "#//#";

enum enMainMenu {QWithdraw = 1, NWithdraw = 2, Deposit = 3, CheckBalance = 4, ChangePincode = 5, LogOut = 6};
enum enQwithdraw {twenty = 1, fifty = 2, OneHundred = 3, TwoHundred = 4, FourHundred = 5, SixHundred = 6, EightHundred = 7, OneThousand = 8};

struct stClient{

 string Name;
 string AccountNumber;
 string PinCode;
 string Phone;
 double Balance;
} CurrentClient;

void Login();
void GoToMainMenu();
void GoBackToMainMenu();

stClient ClientLineToRecord(string line){

     stClient c;

     short pos = line.find(delma);
     c.AccountNumber = line.substr(0, pos);

     line.erase(0, pos + delma.length());

     pos = line.find(delma);
     c.PinCode = line.substr(0, pos);

     line.erase(0, pos + delma.length());

     pos = line.find(delma);
     c.Name = line.substr(0, pos);

     line.erase(0, pos + delma.length());

     pos = line.find(delma);
     c.Phone = line.substr(0, pos);

     line.erase(0, pos + delma.length());

     c.Balance = stod(line);

     return c;
}


vector <stClient> LoadDataFromFile(){

  vector <stClient> vClient;
  stClient c;

  fstream MyFile;
  MyFile.open(FileName, ios::in);

  if(MyFile.is_open()){

    string line;
    while(getline(MyFile, line)){

    c = ClientLineToRecord(line);
    vClient.push_back(c);
    }
  }

  MyFile.close();

  return vClient;
}
string ClientRecordToLine(stClient c){

   string line = "";

   line = line + c.AccountNumber + delma;
   line = line + c.PinCode + delma;
   line = line + c.Name + delma;
   line = line + c.Phone + delma;
   return (line + to_string(c.Balance));
}

void SaveDataToFile(){

  vector <stClient> vClient;
  vClient = LoadDataFromFile();

  fstream MyFile;
  MyFile.open(FileName, ios::out);

  if(MyFile.is_open()){

    string line;
    for(stClient &c : vClient){

      if(c.AccountNumber==CurrentClient.AccountNumber)
         c = CurrentClient;

      line = ClientRecordToLine(c);
      MyFile << line << endl;
    }
  }

  MyFile.close();
}


bool CheckLogin(string AccN, string Pincode){

  vector <stClient> vClient;
  vClient = LoadDataFromFile();

  for(stClient &c : vClient){

    if(c.AccountNumber==AccN && c.PinCode==Pincode){
       CurrentClient = c;
       return true;
    }
  }
  return false;
}

int WithdrawQuickAmount(short choice){

  switch(choice){

   case enQwithdraw::twenty:
       return 20;

   case enQwithdraw::fifty:
       return 50;

   case enQwithdraw::OneHundred:
       return 100;

   case enQwithdraw::TwoHundred:
       return 200;

   case enQwithdraw::FourHundred:
       return 400;

   case enQwithdraw::SixHundred:
       return 600;

   case enQwithdraw::EightHundred:
       return 800;

   case enQwithdraw::OneThousand:
       return 1000;

   default:
    GoToMainMenu();
  }
}

void PerformTransaction(int Amount){

  char Answer;

  cout << "\nAre you sure you want to perform this transaction? (y/n)? ";
  cin >> Answer;

  if(tolower(Answer)=='y'){

    CurrentClient.Balance = CurrentClient.Balance + Amount;
    SaveDataToFile();
    cout << "\nDone Successfully. New balance is " << CurrentClient.Balance;
    return;
  }
}

void QuickWithdrawMenue(){

  short choice;
  int Amount;

  do{
  system("cls");
  cout << "==============================================\n";
  cout << "              ATM Main Menu Screen\n";
  cout << "==============================================\n";
  cout << "           [1] 20              [2] 50\n";
  cout << "           [3] 100             [4] 200\n";
  cout << "           [5] 400             [6] 600\n";
  cout << "           [7] 800             [8] 1000\n";
  cout << "           [9] Exit\n";
  cout << "==============================================\n";
  cout << "Your Balance is: " << CurrentClient.Balance << endl;
  cout << "choose what to withdraw [1 to 8]? ";
  cin >> choice;

  Amount = WithdrawQuickAmount(choice);

  if(Amount>CurrentClient.Balance){

    cout << "\nThe amount exceeds your balance, Make another choice.";
    cout << "\n\nPress any key to continue...";
    system("Pause>0");
  }

 }while(Amount>CurrentClient.Balance);

  PerformTransaction(Amount*(-1));
}


void NormalWithdrawMenue(){

   double Amount;

  do{

   system("cls");
   cout << "==============================================\n";
   cout << "              Normal Withdraw Screen\n";
   cout << "==============================================\n";
   cout << "\nEnter an amount multiple of 5's ? ";
   cin >> Amount;

   if(Amount>CurrentClient.Balance)
   {
      cout << "\nThe amount exceeds your balance, Make another choice.";
      cout << "\n\nPress any key to continue...";
      system("Pause>0");
   }

  } while(int(Amount)%5!=0 || Amount>CurrentClient.Balance);

   PerformTransaction(Amount*(-1));
}

void DepositMenue(){

   double Amount;

   system("cls");
   cout << "==============================================\n";
   cout << "              Check Balance Screen\n";
   cout << "==============================================\n";

   do{

   cout << "\nEnter a positive Deposit Amount? ";
   cin >> Amount;
   } while(Amount<0);

   PerformTransaction(Amount);
}


void CheckBalanceMenue(){

   system("cls");
   cout << "==============================================\n";
   cout << "              Check Balance Screen\n";
   cout << "==============================================\n";
   cout << "Your Balance is " << CurrentClient.Balance;
}

string ReadNewPinCode(){

  string pincode;
  bool IsRepeat = false;
  vector <stClient> vClient;
  vClient = LoadDataFromFile();

  do{
    cout << "\nEnter new PinCode? ";
    cin >> pincode;

    for(stClient &c : vClient){

        if(CurrentClient.PinCode==pincode)
           return pincode;

        if(c.PinCode==pincode)
        {
          IsRepeat = true;
          cout << "\nThe PinCode [" << pincode << "] already exists, Enter another one.";
        }
    }

    if(!IsRepeat)
        return pincode;

  } while(IsRepeat);
}

void ChangePincodeMenu(){

   string PinCode;

   system("cls");
   cout << "==============================================\n";
   cout << "              Change Pincode Screen\n";
   cout << "==============================================\n";
   cout << "Please Enter your current Pincode? ";
   cin >>PinCode;

   if(PinCode==CurrentClient.PinCode)
   {
     CurrentClient.PinCode = ReadNewPinCode();
     SaveDataToFile();
     cout << "\n\nPassword changed successfully...";
   }

   else
    cout << "Invalide PinCode!";
}


void ReadMainMenuOption(short choice){


 switch(choice){

   case enMainMenu::QWithdraw:
        QuickWithdrawMenue();
        GoBackToMainMenu();
        break;

   case enMainMenu::NWithdraw:
        NormalWithdrawMenue();
        GoBackToMainMenu();
        break;

   case enMainMenu::Deposit:
        DepositMenue();
        GoBackToMainMenu();
        break;

   case enMainMenu::CheckBalance:
        CheckBalanceMenue();
        GoBackToMainMenu();
        break;

   case enMainMenu::ChangePincode:
        ChangePincodeMenu();
        GoBackToMainMenu();
        break;

   case enMainMenu::LogOut:
        Login();
        break;

   default:
    GoToMainMenu();
 }
}

void GoBackToMainMenu(){

  cout << "\n\nPress any key to go back to main menu...";
  system("pause>0");

  GoToMainMenu();
}

void GoToMainMenu(){

  short choice;
  system("cls");
  cout << "==============================================\n";
  cout << "              ATM Main Menu Screen\n";
  cout << "==============================================\n";
  cout << "         [1] Quick Withdraw\n";
  cout << "         [2] Normal Withdraw\n";
  cout << "         [3] Deposit\n";
  cout << "         [4] Check Balance\n";
  cout << "         [5] Change PinCode\n";
  cout << "         [6] Logout\n";
  cout << "==============================================\n";
  cout << "choose what do you want to do? [1 to 6]? ";
  cin >> choice;

  ReadMainMenuOption(choice);
}


void Login(){

  string AccN, PinCode;
  bool DefaultLogin = true;
  do{
    system("cls");
    cout << "---------------------------------------\n";
    cout << "                 Login Screen\n";
    cout << "---------------------------------------\n";

    if(!DefaultLogin)
      cout << "Invalide Account Number/PinCode!" <<endl;

    cout << "Enter Account Number? ";
    getline(cin>>ws, AccN);
    cout << "\nEnter PinCode? ";
    getline(cin>>ws, PinCode);
    DefaultLogin = CheckLogin(AccN, PinCode);

  } while(!DefaultLogin);

   GoToMainMenu();
}

int main(){

    Login();

    system("pause>0");
}
