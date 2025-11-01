#include <iostream>
#include <fstream>
#include <chrono>
#include <string>
#include <thread>

//function declaration
void printsms();
void studdets();
void credits();
void mainmenu();
void timer();
void delete_rec();
void view_rec();
void exit_rec();
void search_data();

bool loop = 1;
struct student_id{ //struct
private:           //private member variables
    int r_id;
    char full_name[20];
    char level[20];
    char address[50];
    char email[20];
    int phone_no;
public:         //public methods
    void show_data();
    int get_r_id();
    void new_record();



}s1;



int main()         //main loop
{
    while (loop)
    {
        studdets();
        return 0;
    }
}

void printsms() // function prints header to the std output
{
    std::cout << std::endl << std::endl << "      ";
    for (int i = 0; i <= 26; i++)
        std::cout << "*";

    std::cout << std::endl << "      |STUDENT MANAGEMENT SYSTEM|" << std::endl;

    std::cout << "      ";
    for (int i = 0; i <= 26; i++)
        std::cout << "*";
        std::cout << "\n\n\n";

}
void credits()          // function prints credits to the std output
{
    printsms();
    std::cout << std::endl << std::endl << std::endl;
    std::cout << "    Prepared By  :  Adelowo Daniel." << std::endl;
    std::cout << "    Project    :  Student Management System." << std::endl << std::endl;
    std::cout << "    ";
    std::system("pause");
    


}


void studdets()
{
    credits();
    std::system("cls");
    using namespace std;
    std::string username = "admin", usern = "";             //sets default username to admin
    std::string password = "password", passw = "";          //sets default password to password

    std::cout << "  Username  :  ";
    getline(cin, usern);
    cout << std::endl;
    std::cout << "  Password  :  ";
    getline(cin, passw);
    cout << std::endl;


    if (usern == "admin" && passw == "password")            //authenticates user input
    {
        std::cout << "  LOGIN SUCCESSFUL ";
        for (int i = 0; i <= 5; i++)
        {
            timer();
            std::cout << ".";
        }
        mainmenu();
    }
    else
    {
        std::cout << "\n*Invalid Crecidentials*\n";
        std::system("pause");
        studdets();
    }

}

void mainmenu()
{
    std::system("cls");
    printsms();         //prints main body to the std output

    std::cout << "    " << "Choose an option from 1 to 5: \n\n";
    std::cout << "    " << "1. Enter new Records.\n";
    std::cout << "    " << "2. View All Records.\n";
    std::cout << "    " << "3. Search Records.\n";
    std::cout << "    " << "4. Delete Records.\n";
    std::cout << "    " << "5. Exit.\n";
  

    int choice ;
    std::cin >> choice;
    switch (choice)         //switch statement for options 
    {
    case 1 :
        s1.new_record();
        break;
    case 2:
        view_rec();
        break;
    case 3:
        search_data();
        break;
    case 4:
        delete_rec();
        break;
    case 5:
        exit_rec();
        break;
    default:
        std::cout << "\nInvalid input. Please choose an option from 1-6.\n";
        std::system("pause");
        mainmenu();
        
    }
}

void timer()            //timer function
{
    using namespace std::literals::chrono_literals;
    std::this_thread::sleep_for(500ms);
}

void student_id::new_record() //function takes user input and prints it to the data text file
{   
   
    std::system("cls");
    printsms();

   

    std::ofstream fout; // creates file output stream
    fout.open("data.txt", std::ios::out|std::ios::app);
    

    std::cout << "    " << "Enter Student ID\t: \n";
    std::cin >> s1.r_id;
    std::cout << "    " << "Enter Full Name\t: \n";
    std::cin.ignore();
    std::cin.getline(s1.full_name, 20);
    std::cout << "    " << "Enter Class\t: \n";
    std::cin.getline(s1.level, 20);
    std::cout << "    " << "Enter Address\t: \n";
    std::cin.getline(s1.address, 50);
    std::cout << "    " << "Enter Email Address\t: \n";
    std::cin >> s1.email;
    std::cout << "    " << "Enter Phone No.\t: \n";
    std::cin >> s1.phone_no; 

    fout.write((char*)&s1, sizeof(s1));
    fout.close();
    std::cout << "\n File saved successfully\n\n";
    std::system("pause");
    mainmenu();



}


void delete_rec() //deletes a record from the file
{
    int search = 0, flag = 0;
    std::ifstream fin;
    std::ofstream fout, tout;

    fin.open("data.txt", std::ios::in);
    fout.open("temp.txt", std::ios::out | std::ios::app );
    tout.open("trash.txt", std::ios::out | std::ios::app);

    std::cout << "\nInput the Roll Number of the student you would like to delete: ";
    std::cin >> search;

    while (fin.read((char*) &s1, sizeof(s1))) 
    {

        if (search == s1.get_r_id())
        {
            
            s1.show_data();
            std::cout << "\n\tFile successfully moved to trash.\n";
            std::system("pause");
            tout.write((char*) &s1, sizeof(s1));
            flag++;
        }
        else
        {
            fout.write((char*) &s1, sizeof(s1));
        }
    }

    fout.close();
    tout.close();
    fin.close();

    if (flag == 0)
    {
        std::cout << "\nNo file with the Roll ID " << search << " was found.\n";
    }

    remove("data.txt");//removes the old file 
    rename("temp.txt", "data.txt");//renames the new file data.txt
  

    mainmenu();
}
void view_rec() //prints all the records stored in data.txt to the std output
{
    std::ifstream fin;
    fin.open("data.txt", std::ios::in);
    if (!fin)
    {
        std::cout << "\n\tNo student file exists yet";
        mainmenu();
    }
    while (fin.read((char*)&s1, sizeof(s1)))
        s1.show_data();
    fin.close();
    std::system("pause");
    mainmenu();
}
static void exit_rec()
{
    std::cout << "\n\t\tClosing application";
    for (int i = 0; i <= 6; i++)
    {
        timer();
        std::cout << ".";
    }

    loop = 0;
}

void search_data()//finds a particular record in the data.txt file and prints it to the std output
{
    int search=0, flag=0;
    std::cout << "\nInput the Roll Number of the student you would like to find: ";
    std::cin >> search;

    std::ifstream fin;
    fin.open("data.txt", std::ios::in);
    while (fin.read((char*)&s1, sizeof(s1)))
    {
        if (search == s1.get_r_id())
        {
            s1.show_data();
            flag++;
        }
    }
    fin.close();
    if (flag == 0)
        std::cout << "\n No file record with Roll Id " << s1.get_r_id() << " was found.\n";
    std::system("pause");
    mainmenu();
    
}

void student_id::show_data()
{

    std::cout << "    " << ".....Student Details...... \n\n";
    std::cout << "    " << " Roll No : " << s1.r_id << "\n";
    std::cout << "    " << " Full Name : " << s1.full_name<<"\n";
    std::cout << "    " << " Class : " << s1.level << "\n";
    std::cout << "    " << " Address : " << s1.address << "\n";
    std::cout << "    " << " Email : " << s1.email << "\n";
    std::cout << "    " << " Phone No : " << s1.phone_no << "\n";

}

int student_id::get_r_id()
{
    return r_id;
}