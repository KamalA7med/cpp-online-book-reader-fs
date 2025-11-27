// Read_Book.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include<vector>
#include<map>
#include<fstream>
#include<string>
#include<chrono>
#include<iomanip>
#include<sstream>

using namespace std;
class Users_Manager;
class Books_Manager;
class File_Manager
    {
    public:
        static string getCurrentDateTime12HourFormat() {
            auto now = chrono::system_clock::now();
            time_t now_time_t = chrono::system_clock::to_time_t(now);
            tm now_tm = *localtime(&now_time_t);
            ostringstream oss;
            string period = (now_tm.tm_hour >= 12) ? "PM" : "AM";
            int hour12 = now_tm.tm_hour % 12;
            if (hour12 == 0) hour12 = 12;
            oss << put_time(&now_tm, "%Y-%m-%d ")
                << setfill('0') << setw(2) << hour12 << ":"
                << setw(2) << now_tm.tm_min << " " << period;
            return oss.str();
        }
        static int Get_User_Choice(string Message,int From,int To)
        {
            int Num;
            do
            {
                cout << Message;
                cin >> Num;
            } while (Num<From || Num>To);
            return Num;
        }
      static  vector<string> Split(string & S1, string Delim = "#//#")
        {

            vector<string> vString;

            short pos = 0;
            string sWord; // define a string variable  

            // use find() function to get the position of the delimiters  
            while ((pos = S1.find(Delim)) != std::string::npos)
            {
                sWord = S1.substr(0, pos); // store the word   
                if (sWord != "")
                {
                    vString.push_back(sWord);
                }

                S1.erase(0, pos + Delim.length());  /* erase() until positon and move to next word. */
            }

           // if(S1!="")
            vString.push_back(S1); // it adds last word of the string.


            return vString;

        }
        static vector<string> Read_Data_From_File(const string & FileName)
        {
            fstream MyFile;
            vector<string> V_string;
            MyFile.open(FileName, ios::in);
            if (MyFile.is_open())
            {
                string Line;
                while (getline(MyFile, Line))
                {
                    V_string.push_back(Line);
                }
                MyFile.close();
            }
            return V_string;
        }
       static void Write_Line_In_File(const string FileName, const string Line, bool append = true)
        {
            fstream MyFile;
            if (append)
                MyFile.open(FileName, ios::out | ios::app);
            else
                MyFile.open(FileName, ios::out);
            if (MyFile.is_open())
            {
                MyFile << Line << endl;

                MyFile.close();
            }

        }
       static void Update_Data_In_File(const string & FileName, const vector<string>&v_String)
        {
            fstream MyFile;

            MyFile.open(FileName, ios::out);
            if (MyFile.is_open())
            {
                for (int i = 0; i < v_String.size(); i++)
                    MyFile << v_String[i] << '\n';

                MyFile.close();
            }
        }

    };
class Book
{
protected:
    string Book_Name;
    string Author_Name;
    int Number_Of_Pajes;
    float Price;
    
public:
    Book() :Book_Name(""), Author_Name(""), Number_Of_Pajes(0), Price(0)
    {

    }
    Book(string Name,string Author,int Pajes,float price) :Book_Name(Name), Author_Name(Author), Number_Of_Pajes(Pajes), Price(price)
    {

    }
    Book(string& Line)
    {
        vector<string>V_string = File_Manager::Split(Line);
        Book_Name = V_string[0];
        Author_Name = V_string[1];
        Number_Of_Pajes = stoi(V_string[2]);
        Price = stod(V_string[3]);

    }
    void Set_Book_Name(const string& str)
    {
        Book_Name = str;
    }
    void Set_Author_Name(const string& str)
    {
        Author_Name = str;
    }
    void Set_Book_Price(const double& Num)
    {
        Price = Num;
    }
    void Set_Number_Of_Pajes(const int& Num)
    {
        Number_Of_Pajes = Num;
    }
    string Get_Book_Name()const
    {
        return Book_Name;
    }
    string Get_Author_Name()const
    {
        return Author_Name;
    }
    int Get_Number_Of_Pajes()const
    {
        return Number_Of_Pajes;
    }
    double Get_Price()const
    {
        return Price;
    }
    string To_string()const
    {
        return Book_Name + "#//#" + Author_Name + "#//#" + to_string(Number_Of_Pajes) + "#//#" +to_string( Price);
    }

    
};
class User_Book_Version:public Book
{
private:
    int Last_Paje;
    string Last_Open;
    public :
        User_Book_Version() :
            Book(),Last_Paje(1),Last_Open("")
        {

    }

        User_Book_Version(string& Line)
        {
            
                vector<string>V_string = File_Manager::Split(Line);
                Book_Name = V_string[0];
                Author_Name = V_string[1];
                Number_Of_Pajes = stoi(V_string[2]);
                Price = stod(V_string[3]);
                Last_Paje = stoi(V_string[4]);
                Last_Open = V_string[5];
            
            
        }
      string  To_string()const
        {
          return Book_Name + "#//#" + Author_Name 
              + "#//#" + to_string(Number_Of_Pajes)
              + "#//#" + to_string(Price)+"#//#" 
              + to_string(Last_Paje)+"#//#"+Last_Open;
        }
        void Set_Last_Paje(const int& Paje)
        {
            Last_Paje = Paje;
        }
        void Set_Last_Open(const string& Date)
        {
            Last_Open = Date;
        }
        int Get_Last_Paje()const
        {
            return Last_Paje;
        }
        string Get_Last_Open()const
        {
            return Last_Open;
        }




};
class Pirson
{
protected:

    string User_Name;
    string Password;
    string Name;
public:
    Pirson():User_Name(""),Password(""),Name("") {

    }
    Pirson(string UserName,string Pass,string name) :User_Name(UserName), Password(Pass), Name(name) {

    }


    void Set_Name(const string &str)
    {
        Name = str;
    }
    void Set_Password(const string& str)
    {
        Password = str;
    }
    void Set_User_Name(const string& str)
    {
        User_Name = str;
    }
    string Get_User_Name()const
    {
        return User_Name;

    }
    string Get_Name()const
    {
        return Name;

    }
    string Get_Password()const
    {
        return Password;

    }

};
 class Admin :public Pirson
{
public:
    string To_string()const
    {
        return User_Name + "#//#" + Password + "#//#" + Name;
    }
    Admin() :Pirson()
    {

    }
    Admin(string &UserName, string &Pass, string &name) :Pirson(UserName,Pass,name) {

    }
    Admin(string& Line)
    {
        vector<string>V_string = File_Manager::Split(Line);
        User_Name = V_string[0];
        Password = V_string[1];
        Name = V_string[2];

    }
};
class User :public Pirson
{
private:
    float Account_balance;
    

    void Load_User_Books()
    {
        string User_Books = (User_Name + ".txt");
        if (User_Books != ".txt")
        {
            vector<string>V_string = File_Manager::Read_Data_From_File(User_Books);
            for (string& Line : V_string)
            {
                User_Book_Version Book(Line);
                Mp_User_Books[Book.Get_Book_Name()] = Book;
            }
        }
        
    }
    void Save_book_In_File(User_Book_Version& Book)
    {
        File_Manager::Write_Line_In_File(User_Name + ".txt", Book.To_string());
    }
  void  UpDate_All_User_Books()
    {
      vector<string>V_string;
      for (auto& B : Mp_User_Books)
      {
          V_string.push_back(B.second.To_string());

      }
      File_Manager::Update_Data_In_File(User_Name + ".txt", V_string);

    }

public:
    User() :Pirson()
    {
        //Load_User_Books();
    }
    User(string User_Name, string Password, string Name, float Balance) :Pirson(User_Name, Password, Name), Account_balance(Balance)
    {
        
    }
    map<string, User_Book_Version>Mp_User_Books;
    User(string& Line)
    {
        vector<string>V_string = File_Manager::Split(Line);
        User_Name = V_string[0];
        Password = V_string[1];
        Name = V_string[2];
       Account_balance = stof(V_string[3]);
        Load_User_Books();
    }

    string To_string()
    {
        return User_Name + "#//#" + Password + "#//#" + Name+"#//#"+to_string(Account_balance);
   }

    void Set_Account_Balance(const float& Num)
    {
        Account_balance = Num;
    }
    void Set_Mp_User_Books(map<string, User_Book_Version>&User_Books)
    {
       Mp_User_Books=User_Books;
    }
    float Get_Account_Balance()const
    {
        return Account_balance;
    }
    map<string, User_Book_Version> Get_User_Books()const
    {
        return Mp_User_Books;
    }
    void Add_New_Book_In_User_File(User_Book_Version& Book)
    {
        Mp_User_Books.insert({ Book.Get_Book_Name(), Book });
        Save_book_In_File(Book);
    }
    void Delete_Book(string& Book_Name)
    {
        Mp_User_Books.erase(Book_Name);
        UpDate_All_User_Books();
    }
    void Save_UpDates(User_Book_Version&Book)
    {
        Mp_User_Books[Book.Get_Book_Name()] = Book;
        UpDate_All_User_Books();
    }

};

class Users_Manager
{
    User Current_User;
     
    void  Load_ALL_Users()
    {
        
        vector<string>V_string = File_Manager::Read_Data_From_File("Users_File.txt");
        for (string& Line : V_string)
        {
            User U(Line);
            Mp_Users.insert({ U.Get_User_Name(), U });
        }
       

    }
    void Save_New_User_In_File(User& A)
    {
        File_Manager::Write_Line_In_File("Users_File.txt", A.To_string());
    }
public:
      map<string, User>Mp_Users;
   
    Users_Manager()
    {
        Load_ALL_Users();
    }
    void Set_All_Users(map<string, User>& Users)
    {
        Mp_Users = Users;
        
    }
    void Set_Current_User(string& user)
    {
        Current_User = Mp_Users[user];
    }
    User Get_Current_User()const
    {
        return Current_User;
    }
    map<string, User> Get_All_Users()const
    {
        return Mp_Users;
    }
    bool IS_User_Name_Exist(string& Name)const
    {
        return Mp_Users.count(Name);
    }
    void Save_New_User(User& U)
    {
        Mp_Users.insert({ U.Get_User_Name(),U });
        Save_New_User_In_File(U);
    }
    void Add_New_Book_To_Current_User(Book& B)
    {
        User_Book_Version User_Book;
        User_Book.Set_Book_Name(B.Get_Book_Name());
        User_Book.Set_Author_Name(B.Get_Author_Name());
        User_Book.Set_Number_Of_Pajes(B.Get_Number_Of_Pajes());
        User_Book.Set_Book_Price(B.Get_Price());
        User_Book.Set_Last_Open("");
        User_Book.Set_Last_Paje(1);


        Current_User.Add_New_Book_In_User_File(User_Book);
        Mp_Users[Current_User.Get_User_Name()].Mp_User_Books
            = Current_User.Get_User_Books();

    }
    void Delete_Book(string& Book_Name)
    {
        Current_User.Delete_Book(Book_Name);
        Mp_Users[Current_User.Get_User_Name()].Mp_User_Books
            = Current_User.Get_User_Books();
    }
    void Update_User_Book(User_Book_Version& Book)
    {
        Current_User.Save_UpDates(Book);

        Mp_Users[Current_User.Get_User_Name()].Mp_User_Books
            = Current_User.Get_User_Books();
    }

};
//map<string, User> Users_Manager::Mp_Users = Users_Manager::Load_ALL_Users(); 
class Books_Manager
{
private:
   // map<string, Book>Mp_Books;
    void Load_All_BooKs()
    {
        //map<string, Book>Books;
        vector<string>V_string = File_Manager::Read_Data_From_File("Books.txt");
        for (string& Line : V_string)
        {
            Book B(Line);
            Mp_Books[B.Get_Book_Name()] = B;
        }
        
    }
    void Save_Book_In_File( Book &B)
    {
        File_Manager::Write_Line_In_File("Books.txt", B.To_string());
    }
    void UpDate_All_Books_In_File()
    {
        vector<string>V_string;
        for (auto& B :Mp_Books)
        {
            V_string.push_back(B.second.To_string());

        }
        File_Manager::Update_Data_In_File("Books.txt",V_string);
   }
public:
   map<string, Book>Mp_Books;
    Books_Manager()
    {
         Load_All_BooKs();
    }
    map<string, Book>Get_All_Books()const
    {
        return Mp_Books;
    }
    void Add_BooK(Book& B)
    {
        Mp_Books[B.Get_Book_Name()] = B;
        Save_Book_In_File(B);
    }
    void Delete_Book(string& Book_name)
    {
        Mp_Books.erase(Book_name);
        UpDate_All_Books_In_File();
       // Users_Manager Manager;
        Users_Manager Users;
        for (auto &User : Users.Mp_Users)
        {
            if(User.second.Mp_User_Books.count(Book_name))
            User.second.Delete_Book(Book_name);
        }
        
        
        
    }
    bool Is_Book_Name_Exist(string & Name)const
    {
        return Mp_Books.count(Name);
    }
    
};
//map<string, Book>Books_Manager::Mp_Books = Books_Manager::Load_All_BooKs();
class Admins_Manager
{
    
    Admin Current_Admin;
   void Load_All_Admins()
    {
       //map<string, Admin>Admins;
       vector<string>V_string = File_Manager::Read_Data_From_File("Admins.txt");
       for (string& Line : V_string)
       {
           Admin A(Line);
           Mp_Admins[A.Get_User_Name()] = A;
       }
      
    }
   void Save_New_Admin_In_File(Admin& A)
   {
       File_Manager::Write_Line_In_File("Admins.txt", A.To_string());
   }
public:
    map<string, Admin>Mp_Admins;
    Admins_Manager()
    {
        Load_All_Admins();

    }
    void Set_Current_Admin(string & A)
    {
        Current_Admin = Mp_Admins[A];
    }
    Admin Get_Current_Admin()const
    {
        return Current_Admin;
    }
    void Set_All_Admins(map<string, Admin>& Admins)
    {
        Mp_Admins = Admins;
    }
    map<string, Admin> Get_All_Admins()const
    {
        return Mp_Admins;
    }
    void Save_New_Admin(Admin& A)
    {
        Mp_Admins[A.Get_User_Name()] = A;
        Save_New_Admin_In_File(A);
   }
    bool Is_User_Name_Exist(string& Name)const
    {
        return Mp_Admins.count(Name);
    }

};
//map<string, Admin>Admins_Manager::Mp_Admins = Admins_Manager::Load_All_Admins();
class Admin_Ui
{

    
    Books_Manager Books;
    void Print_Book_Info(Book& B)
    {
        cout << "----------------------------------\n";
        cout << "Book Name : " << B.Get_Book_Name();
        cout << "\nAuthor    : " << B.Get_Author_Name();
        cout << "\nPrice    : " << B.Get_Number_Of_Pajes();
        cout << "\nPrice    : " << B.Get_Price();
        cout << "\n----------------------------------\n";

    }
    void Back_To_Admin_main_Menu_Scrreen()
    {
        cout << " \n\n\n\nEntre Any Key To Back To main Screen .....\n";
        system("Pause");
        system("cls");
        print_Admin_Main_Menu_Screen();
    }
    void Show_Add_New_Book_Screen()
    {
        string Book_Name, Author;
        float Price;
        int Number_OF_Pajes;
        cout << "Entre Book Name       : ";
        cin >> Book_Name;
        while (Books.Mp_Books.count(Book_Name))
        {
            cout << "\n\nBook Name Was Already Used Please Try Again \n\n      : ";
            cout << "Entre Book Name       : ";
            cin >> Book_Name;
        }
        cout << "Entre Author Name     : ";
        cin >> Author;
        cout << "Entre Number Of Pajes : ";
        cin >> Number_OF_Pajes;
        cout << "Entre  Price          : ";
        cin >> Price;
        Book New_Book(Book_Name, Author, Number_OF_Pajes, Price);
        Books.Add_BooK(New_Book);
        
    }
    void Show_Delete_Book_Screen()
    {
        string Book_Name;
        char Answer;
        cout << "Entre Book Name       : ";
        cin >> Book_Name;
        while (!Books.Mp_Books.count(Book_Name))
        {
            cout << "\n\nBook Name Was Not Found Please Try Again \n\n      : ";
            cout << "Entre Book Name       : ";
            cin >> Book_Name;
        }
        Book B = Books.Mp_Books[Book_Name];
        Print_Book_Info(B);
        cout << "\nAre You Sure (Y/N) : ";
        cin >> Answer;
        if (toupper(Answer) == 'Y')
            Books.Delete_Book(Book_Name);
        else
            cout << "\nTheOperation Was Canceled \n\n ";
        
    }
    void Show_Add_New_Admin_Screen()
    {
        string User_Name,Passowrd,Password,Name;

        cout << "User Name :";
        cin >> User_Name;
        while (Admins.Mp_Admins.count(User_Name))
        {
            cout << "\n\nUser Name Was Already Used \n Try Again";
            cout << "User Name :";
            cin >> User_Name;
        }
        cout << "Password :";
        cin >> Passowrd;
        cout << "Name :";
        cin >> Name;
        Admin New_Admin(User_Name, Passowrd, Name);
        Admins.Save_New_Admin(New_Admin);

    }
   void Show_list_system_Books_Screen()
    {
       if (Books.Mp_Books.size() != 0)
       {
           for (auto& B : Books.Mp_Books)
           {

               cout << "Book Name : " << left << setw(20) << B.second.Get_Book_Name() << "  " << "Author : " << left << setw(20) << B.second.Get_Author_Name() << '\n';

           }
       }
       else
       {
           cout << "\n\nThere Are No Books Here \n";
       }

    }
public:
    Admins_Manager Admins;
    void print_Admin_Main_Menu_Screen()
    {
        
        system("cls");
        cout << "\t\t[1] Add New Book \n";
        cout << "\t\t[2] Add New Admin \n";
        cout << "\t\t[3] Delete Book \n";
        cout << "\t\t[4] List System Books \n";
        cout << "\t\t[5] Log Out \n";
        cout << "----------------------------------\n";
        
        int Choice = File_Manager::Get_User_Choice(" Enter Your Choice : ", 1,5);
       
        system("cls");
        switch (Choice)
        {
        case 1:
        {
            Show_Add_New_Book_Screen();
            Back_To_Admin_main_Menu_Scrreen();
            break;
        }
        case 2:
        {
            Show_Add_New_Admin_Screen();
            
            Back_To_Admin_main_Menu_Scrreen();
            break;
        }
        case 3:
        {
            Show_Delete_Book_Screen();
            Back_To_Admin_main_Menu_Scrreen();
            break;
        }
        case 4:
        {
            Show_list_system_Books_Screen();
            Back_To_Admin_main_Menu_Scrreen();
            break;
        }
        case 5:
        {

        }


        
        }
}

};
class Users_Ui
{
    Books_Manager Books;
    string Get_Book_Name()
    {
        string BookName;
        cout << "Entre Book Name : ";
        cin >> BookName;
        while (!Books.Mp_Books.count(BookName))
        {
            cout << "You Entered a Wrong Book Name \n\n Try Again please \n ";
            cout << "Entre Book Name : ";
            cin >> BookName;
        }
        return BookName;
    }
   void Print_Book_Info(Book & B)
    {
       cout << "----------------------------------\n";
       cout << "Book Name : " << B.Get_Book_Name();
       cout << "\nAuthor    : " << B.Get_Author_Name();
       cout << "\nPrice    : " << B.Get_Number_Of_Pajes();
       cout << "\nPrice    : " << B.Get_Price();
       cout << "\n----------------------------------\n";

     }
    void Back_To_Users_main_Menu_Scrreen()
    {
        cout << " \n\n\n\nEntre Any Key To Back To main Screen .....\n";
        system("Pause");
        system("cls");
        Show_User_Menu_Screen();
    }
    void Show_Buy_New_Book_Screen()
    {
        string BookName=Get_Book_Name();
        
        while (Manger.Get_Current_User().Mp_User_Books.count(BookName))
        {
            cout << "You ALReady Have this Book \n\n Try Again please \n ";
            cout << "Entre Book Name : ";
            cin >> BookName;
        }
        Book B = Books.Mp_Books[BookName];
        Print_Book_Info(B);
        cout << "Are You You Want To Buy This Book ?(Y\N) :";
        char Answer;
        cin >> Answer;
        if (toupper(Answer) == 'Y')
        {
            Manger.Add_New_Book_To_Current_User(B);
            cout << "\n\nDone Suceessfully";
        }
        else
        {
            cout << "\n\n The Operation Was Canceled \n\n";
        }
    }
    void Show_list_User_Books_Screen()
    {
        int I = 1;
        if (Manger.Get_Current_User().Mp_User_Books.size() != 0)
        {
            for (auto& B : Manger.Get_Current_User().Mp_User_Books)
            {
                cout << "[" << I << "]Book Name : " << left << setw(20) << B.second.Get_Book_Name() << "  " << "Author : " << left << setw(20) << B.second.Get_Author_Name()<<"Last Open : " << left << setw(20) << B.second.Get_Last_Open() << '\n';
                I++;
            }
        }
        else
        {
            cout << "\n\nThere Are No Books Here \n";
        }

    }
    void  Show_list_system_Books_Screen()
    {
        if (Books.Mp_Books.size() != 0)
        {
            int I = 1;
            for (auto& B : Books.Mp_Books)
            {
                
                cout <<"["<<I<< "] Book Name : " << left << setw(20) << B.second.Get_Book_Name() << "  " << "Author : " << left << setw(20) << B.second.Get_Author_Name() ;
                if (Manger.Get_Current_User().Mp_User_Books.count(B.second.Get_Book_Name()))
                    cout << "     Already Bought";
                cout << '\n';
                I++;
            }
        }
        else
        {
            cout << "\n\nThere Are No Books Here \n";
        }

    }
    void  Show_Delete_Book_Screen()
    {
        string BookName = Get_Book_Name();
        Book B = Books.Mp_Books[BookName];
        Print_Book_Info(B);
        cout << "Are You You Want To Delete This Book ?(Y\N) :";
        char Answer;
        cin >> Answer;
        if (toupper(Answer )== 'Y')
        {
            Manger.Delete_Book(BookName);
            cout << "\n\nDone Suceessfully";
        }
        else
        {
            cout << "\n\n The Operation Was Canceled \n\n";
        }


   }
    void  Print_Page(User_Book_Version& Book)
    {
        cout << Book.Get_Book_Name() << "            " << Book.Get_Author_Name() << '\n';
        cout << "--------------------------------------------------------\n";

        if (Book.Get_Last_Paje() == Book.Get_Number_Of_Pajes())
            cout << "End Of The Book \n\n";
        else if (Book.Get_Last_Paje() == 1)
            cout << "Start  Of The Book \n\n";
        else
        {
            cout << "************************************************\n";
            cout << "*******************************\n";
            cout << "***************************\n";
            cout << "*******************************************\n";
            cout << "******************************\n";
            cout << "************************************************\n";
            cout << "*******************************\n";
            cout << "***************************\n";
            cout << "*******************************************\n";
            cout << "******************************\n";
        }




        cout << "--------------------------------------------   Paje Number :"<<Book.Get_Last_Paje()<<"\n";

    }
   
  void  Show_Read_Book_Screen()
    {
      string BookName = Get_Book_Name();
      while (!Manger.Get_Current_User().Mp_User_Books.count(BookName))
      {
          cout << "You donot Have this Book   \n\n Try Again please \n ";
          cout << "Entre Book Name : ";
          cin >> BookName;
      }
      User_Book_Version Book = Manger.Get_Current_User().Mp_User_Books[BookName];
      int Choice = 0;
      system("cls");
      do
      {
          Book.Set_Last_Paje(Book.Get_Last_Paje() + Choice);
          if (Book.Get_Last_Paje() < 1)
              Book.Set_Last_Paje(1);
          else if (Book.Get_Last_Paje() > Book.Get_Number_Of_Pajes())
              Book.Set_Last_Paje(Book.Get_Number_Of_Pajes());
          Print_Page(Book);
          cout << "\n\nEntre  [1] For Next Page , [-1] For Previous Page,[0] For Stop Reading This Book : ";
          cin >> Choice;
      }while (Choice != 0);

      Book.Set_Last_Open(File_Manager::getCurrentDateTime12HourFormat());
      Manger.Update_User_Book(Book);
    }
public :
    Users_Manager Manger;
    void Show_User_Menu_Screen()
    {
        system("cls");
        cout << "\t\t[1] Buy New Book \n";
        cout << "\t\t[2] Read Book \n";
        cout << "\t\t[3] Delete Book \n";
        cout << "\t\t[4] List System Books \n";
        cout << "\t\t[5] List My Books \n";
        cout << "\t\t[6] Log Out \n";
        cout << "----------------------------------\n";
        int Choice = File_Manager::Get_User_Choice(" Enter Your Choice : ", 1, 6);

        system("cls");
        switch (Choice)
        {
        case 1:
        {
            Show_Buy_New_Book_Screen();
            Back_To_Users_main_Menu_Scrreen();
            break;
        }
        case 2:
        {
            Show_Read_Book_Screen();

            Back_To_Users_main_Menu_Scrreen();
            break;
        }
        case 3:
        {
            Show_Delete_Book_Screen();
            Back_To_Users_main_Menu_Scrreen();
            break;
        }
        case 4:
        {
            Show_list_system_Books_Screen();
            Back_To_Users_main_Menu_Scrreen();
            break;
        }
        case 5:
        {
            Show_list_User_Books_Screen();
            Back_To_Users_main_Menu_Scrreen();
            break;
        }
        case 6:
        {

        }


        }
    }
};
class Read_Books_Program
{
    
    void Show_Log_In_Screen()
    {
        string UserName = "", Password = "";
        bool Wrong_Info = false;
        Admins_Manager Admin;
        Users_Manager User;
       
        while(true)
        {
            if (Wrong_Info)
            {
                cout << "\n\nWrong Info Plaese Try Again \n\n";
            }

            cout << "Enter User Name : ";
            cin >> UserName;

            cout << "Enter Password  : ";
            cin >> Password;
            if ((User.Mp_Users.count(UserName)
                && User.Mp_Users[UserName].Get_Password() == Password))
            {
                Users_Ui User;
                User.Manger.Set_Current_User(UserName);
                User.Show_User_Menu_Screen();
                break;
            }
            else if((Admin.Mp_Admins.count(UserName)
                && Admin.Mp_Admins[UserName].Get_Password() == Password))
            {
                Admin_Ui Admin_ui;
                Admin_ui.Admins.Set_Current_Admin(UserName);
                Admin_ui.print_Admin_Main_Menu_Screen();
                break;
            }
            Wrong_Info = true;

        } 

    }
    void Show_Sign_Up_Screen()
    {
        string UserName,Name,Password;
        float Account_Balance=0;
        cout << "Enter User Name :";
        cin >> UserName;
        Users_Manager Users;
        while (Users.Mp_Users.count(UserName))
        {
            cout << "\nUser Name Was Already Used Please Try again \n\n ";
            cout << "Enter User Name :";
            cin >> UserName;
        }
        cout << "Enter  Name :";
        cin >> Name;
        cout << "Enter PassWord :";
        cin >> Password;
        cout << "Enter Account Balance :";
        cin >> Account_Balance;
        
        User New_User( UserName, Password,Name,Account_Balance);
        Users_Manager Manager;
        Manager.Save_New_User(New_User);
        cout << "\n\n Saved Succesfully \n";
            system("pause");
    }
public :
   
    Read_Books_Program()
    {

    }
    void Run()
    {
        while (true)
        {
            system("cls");
            cout << "\t\t [1] Log In\n";
            cout << "\t\t [2] Sign Up\n";
            cout << "-------------------------------------\n";
            int Choice=File_Manager::Get_User_Choice( "Enter Your Choice : ",1,2);
           
            
            system("cls");
            
            if (Choice == 1)
                Show_Log_In_Screen();
            else if (Choice == 2)
                Show_Sign_Up_Screen();
            else
            {
                cout << "\n\nWrong Choice Please \n Please Enter True Choice ";
                   system("pause");
            }
            

        }
  }
};

int main()
{
    Read_Books_Program Program;
    Program.Run();
}

