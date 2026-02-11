#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <cctype>
#include <windows.h>

using namespace std;

const int MAX_USERS = 100;

// ===================================================================================
//                             FUNCTION PROTOTYPES
//====================================================================================

void welcomeScreen();
void mainHeader();

int pause_screen();

int loadUsers(string usernames[], string passwords[], string roles[]);
int saveUsers(string usernames[], string passwords[], string roles[], int userCount);
int checkUser(string name, string pass, string&outrole, string usernames[], string passwords[], string roles[], int userCount);

int signupUser(string usernames[], string passwords[], string roles[], int&userCount);
int createreceptionist(string usernames[], string passwords[], string roles[], int &userCount);
int removereceptionist(string usernames[], string passwords[], string roles[], int &userCount);

int ReceptionistMenu(string usernames[],string passwords[],string roles[],int &usercount);
int doctorMenu();

//PATIENT MANAGEMENT
int addPatients();
int viewPatients();
int Updatepatients();
int deletePatients();

//DOCTOR MANAGEMENT
int addDoctors();
int viewdoctors();
int updatedoctors();
int deletedoctors();

void thankYouScreen();

//-----------Coloring-------------

void setColor(int color)
{
SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),color);
}
// ================= MAIN =================
int main()
{
    string usernames[MAX_USERS];
    string passwords[MAX_USERS];
    string roles[MAX_USERS];

    welcomeScreen();

    int userCount = loadUsers(usernames, passwords, roles);

    // ---------------------------------- admin
    if (userCount == 0)
    {
        usernames[0] = "admin";
        passwords[0] = "admin1";
        roles[0] = "admin";
        userCount = 1;
        saveUsers(usernames, passwords, roles, userCount);
    }

    while (true)
    {
        mainHeader();
        setColor(11);
        //light aqua
        system("cls");
        cout << "===== WARD OF CARDIOLOGY =====\n";
        cout << "1. Sign Up\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Choice: ";
        setColor(7); //reset

        string ch;
        cin >> ch;

        if (ch == "1")
        {
            signupUser(usernames, passwords, roles, userCount);
        }
        else if (ch == "2")
        {
            string u, p, role;
            setColor(3);
            //aqua
            cout << "Username: ";
            cin >> u;
            cout << "Password: ";
            cin >> p;
            setColor(7);  //reset

            if (checkUser(u, p, role, usernames, passwords, roles, userCount))
            {
                if (role == "Receptionist") 
                ReceptionistMenu(usernames, passwords, roles, userCount);
                else 
                doctorMenu();
            }
            else
            {
                setColor(4); //red
                cout << "Wrong username or password!\n";
                pause_screen();
            }
        }
        else if (ch == "3")
        {
            setColor(2);
            //green
            cout << "Program closed.\n";
            setColor(7);  //reset
            thankYouScreen();
            break;
        }
        else
        {
            setColor(4);
            //red
            cout << "Invalid option!\n";
            setColor(7);   //reset
            pause_screen();
        }
    }

    return 0;
}
//===================Welcome Screen=====================
void welcomeScreen()
{
    setColor(12);
    cout << "===============================================\n";
    setColor(7);
    cout << "         WELCOME TO CARDIOLOGY WARD            \n";
    setColor(12);
    cout << "===============================================\n";
    setColor(7);
}
void mainHeader()
{
    setColor(10);
    cout<<" _      _                                                           \n";
    cout<<" II      II  IIIIIII  IIIIII   IIIIII         IIIIII  IIIIII          \n";
    cout<<" II  II  II  II___II  IIIIII   II  II         II  II  IIIIII          \n";
    cout<<" II//  \\II  II   II  II\\     IIIIII         IIIIII  II              \n";
    cout<<"                                                                            \n";
    setColor(7);
    cout<<"           _             _   _             _          _   \n";
    cout<<"    IIIIII  IIIIII  IIIIII  IIIIII   IIIIII  IIIIIII  II     IIIIII   IIIIII   II   II      \n";
    cout<<"    II      II_II  IIIIII  II   II    II    II   II  II     II  II   II ___  IIIIIII       \n";
    cout<<"    IIIIII  II  II  II\\    IIIII    IIIIII  IIIIIII  IIIIII IIIIII   IIIIII     II           \n";
    cout<<"                                                                                             \n";
    setColor(7);   
}

// ================= USER FUNCTIONS =================
int loadUsers(string usernames[], string passwords[], string roles[])
{
    fstream file("users.txt", ios::in);
    int count = 0;

    if (!file) return 0;

    while (file >> usernames[count] >> passwords[count] >> roles[count])
        count++;

    file.close();
    return count;
}

int saveUsers(string usernames[], string passwords[], string roles[], int userCount)
{
    fstream file("users.txt", ios::out);
    for (int i = 0; i < userCount; i++)
        file << usernames[i] << " " << passwords[i] << " " << roles[i] << endl;
    file.close();
    return 0;
}

int checkUser(string name, string pass, string &outRole,
              string usernames[], string passwords[], string roles[], int userCount)
{
    for (int i = 0; i < userCount; i++)
    {
        if (usernames[i] == name && passwords[i] == pass)
        {
            outRole = roles[i];
            return 1;
        }
    }
    return 0;
}


int signupUser(string usernames[], string passwords[], string roles[], int &userCount)
{
    system("cls");
    setColor(11);
    cout << "===== SIGN UP =====\n";

    if(userCount>=MAX_USERS)
    {
        setColor(12);
        cout<<"User limit reached"<<endl;
        setColor(7);
        pause_screen();
        return 0;
    }

    string username, password;
    bool exists;
    // ================= USERNAME VALIDATION =================
    while (true)
    {
        cout << "Enter Username: ";
        getline(cin, username);

        // empty check
        if (username.length() == 0)
        {
            cout << "Username cannot be empty!\n";
            continue;
        }

        // space check
        if (username.find(' ') != string::npos)
        {
            cout << "Username cannot contain spaces!\n";
            continue;
        }

        // minimum length check
        if (username.length() < 5)
        {
            cout << "Username must be at least 5 characters long!\n";
            continue;
        }

        // duplicate check
        exists = false;
        for (int i = 0; i < userCount; i++)
        {
            if (usernames[i] == username)
            {
                exists = true;
                break;
            }
        }

        if (exists)
        {
            cout << "Username already exists!\n";
            continue;
        }

        break; // username valid
    }
     // ================= PASSWORD VALIDATION =================
    while (true)
    {
        cout << "Enter Password: ";
        getline(cin, password);

        // empty check
        if (password.length() == 0)
        {
            cout << "Password cannot be empty!\n";
            continue;
        }

        // space check
        if (password.find(' ') != string::npos)
        {
            cout << "Password cannot contain spaces!\n";
            continue;
        }

        // minimum length check (greater than 8 is ALLOWED)
        if (password.length() < 8)
        {
            cout << "Password must be at least 8 characters long!\n";
            continue;
        }

        bool hasDigit = false;
        bool hasAlpha = false;

        for (char c : password)
        {
            if (isdigit((unsigned char)c)) hasDigit = true;
            if (isalpha((unsigned char)c)) hasAlpha = true;
        }

        if (!hasDigit || !hasAlpha)
        {
            cout << "Password must contain at least one letter and one digit!\n";
            continue;
        }

        break; // password valid
    }

    // ================= SAVE USER =================
    usernames[userCount] = username;
    passwords[userCount] = password;
    roles[userCount] = "user";
    userCount++;

    saveUsers(usernames, passwords, roles, userCount);

    cout << "Signup successful!\n";
    pause_screen();
    return 0;
}
int createreceptionist(string usernames[], string passwords[], string roles[], int &userCount)
{
    system("cls");
    setColor(10);
    cout<<"=======Create receptionist========"<<endl;

    if (userCount >= MAX_USERS)
    {
        setColor(4);
        cout << "User limit reached\n";
        setColor(7);
        pause_screen();
        return 0;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string username, password;

    // -----------------username validation--------------------
    while (true)
    {
        setColor(2);
        cout << "Enter admin username (no spaces, min 6 chars): ";
        setColor(7);
        getline(cin, username);

        if (username.length() == 0)
        {
            setColor(13);
            cout << "Username cannot be empty\n";
            setColor(7);
            continue;
        }
        if (username.find(' ') != string::npos)
        {
            setColor(14);
            cout << "No spaces allowed in username\n";
            setColor(7);
            continue;
        }
        if (username.length() < 6)
        {
            setColor(14);
            cout << "Username must be at least 6 characters\n";
            setColor(7);
            continue;
        }

        bool exists = false;
        for (int i = 0; i < userCount; i++)
        {
            if (usernames[i] == username)
            {
                exists = true;
                break;
            }
        }

        if (exists)
        {
            setColor(4);
            cout << "Username already exists\n";
            setColor(7);
            continue;
        }
        break;
    }

    // ---------------password validation-----------------
    while (true)
    {
        setColor(15);
        cout << "Enter admin password (no spaces, 1 digit, 1 letter, max 6 chars): ";
        setColor(7);
        getline(cin, password);

        if (password.length() == 0)
        {
            setColor(6);
            cout << "Password cannot be empty\n";
            setColor(7);
            continue;
        }
        if (password.find(' ') != string::npos)
        {
            setColor(8);
            cout << "No spaces allowed in password\n";
            setColor(7);
            continue;
        }
        if (password.length() > 6)
        {
            setColor(4);
            cout << "Password should be max 6 characters\n";
            setColor(7);
            continue;
        }

        bool has_digit = false;
        bool has_alpha = false;
        for (char c : password)
        {
            if (isdigit((unsigned char)c)) has_digit = true;
            if (isalpha((unsigned char)c)) has_alpha = true;
        }

        if (!has_digit || !has_alpha)
        {
            setColor(4);
            cout << "Password must contain at least 1 letter and 1 digit\n";
            continue;
        }
        break;
    }

    usernames[userCount] = username;
    passwords[userCount] = password;
    roles[userCount] = "Receptionist";
    userCount++;

    saveUsers(usernames, passwords, roles, userCount);

    cout << "Receptionist created successfully\n";
    pause_screen();
    return 0;
}

int removereceptionist(string usernames[], string passwords[], string roles[], int &userCount)
{
    system("cls");
    cout<<"===========Remove Receptionist==========="<<endl;

    //clear buffer
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string username, password;

    //-----------username validation------------
    while (true)
    {
        cout << "Enter admin username: ";
        getline(cin, username);
        if (username.length() == 0 || username.find(' ') != string::npos)
        {
            cout << "Invalid username\n";
            continue;
        }
        break;
    }
    //---------password validation----------
    while (true)
    {
        cout << "Enter admin password: ";
        getline(cin, password);
        if (password.length() == 0 || password.find(' ') != string::npos)
        {
            cout << "Invalid password\n";
            continue;
        }
        break;
    }

    int index = -1;
    for (int i = 0; i < userCount; i++)
    {
        if (usernames[i] == username && passwords[i] == password && roles[i] == "admin")
        {
            index = i;
            break;
        }
    }
 if (index == -1)
    {
        cout << "Admin not found\n";
        pause_screen();
        return 0;
    }
    //Shift left to delete
    for (int i = index; i < userCount - 1; i++)
    {
        usernames[i] = usernames[i + 1];
        passwords[i] = passwords[i + 1];
        roles[i] = roles[i + 1];
    }

    userCount--;
    saveUsers(usernames, passwords, roles, userCount);

    cout << "receptionist removed successfully\n";
    pause_screen();
    return 0;
}
// ================= receptionist MENU =================
int ReceptionistMenu(string usernames[],string passwords[],string roles[],int &usercount)
{
    while (true)
    {
        system("cls");
        setColor(15);
        cout << "===== Receptionist MENU =====\n";
        cout << "1. Add Patients\n";
        cout << "2. View Patients\n";
        cout << "3. Update Patients\n";
        cout << "4. Delete Patients\n";
        cout << "4.  create receptionist\n";
        cout << "5. remove receptionist\n";
        cout << "6. Logout\n";
        cout << "Choice: ";

        string ch;
        cin >> ch;

        if (ch == "1") addPatients();
        else if (ch == "2") viewPatients();
        else if (ch == "3") Updatepatients();
        else if (ch =="4")  deletePatients();
        else if (ch =="5")  createreceptionist(usernames,passwords,roles,usercount);
        else if (ch =="6")  removereceptionist(usernames,passwords,roles,usercount);
        
        else if (ch == "7") break;
        else
        {
            setColor(4);
            cout << "Invalid option!\n";
            pause_screen();
        }
    }
    return 0;
}
// ================= DOCTOR MENU =================
int doctorMenu()
{
    while (true)
    {
        system("cls");
        setColor(11);
        cout << "===== doctor MENU =====\n";
        cout << "1. add doctor\n";
        cout << "2. View doctor\n";
        cout << "3. update doctor\n";
        cout << "4. delete doctor\n";
        cout << "5. Logout\n";
        cout << "Choice: ";
        setColor(7);

        string ch;
        cin >> ch;

        if (ch == "1") addDoctors();
        else if (ch == "2") viewdoctors();
        else if (ch == "2") updatedoctors();
        else if (ch == "2") deletedoctors();
        else if (ch == "3") break;
        else
        {
            cout << "Invalid option!\n";
            pause_screen();
        }
    }
    return 0;
}
// ================= patients FUNCTIONS =================
int addPatients()
{
    fstream file("patients.txt", ios::app);
    string name, disease;
    int age;

    cout << "Patient name: ";
    cin >> name;

    while (true)
    {
        cout << "disease: ";
        cin >> disease;
        if (cin.fail() ||  disease<= "fever")
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "minor disease!\n";
        }
        else break;
    }

    while (true)
    {
        cout << ": ";
        cin >> age;
        if (cin.fail() || age <= 5)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "admit patient!\n";
        }
        else break;
    }

    file << name << " " << disease << " " << age << endl;
    file.close();
    setColor(13);
    cout << "Patient added successfully!\n";
    setColor(7);
    pause_screen();
    return 0;
}

int viewPatients()
{
    fstream file("patients.txt", ios::in);
    string name , disease;
    int age, wardno;

    cout << "Name\tdisease\tage\twardno\n";
    cout << "---------------------\n";

    while (file >> name >> disease >> age >> wardno)
        cout << name << "\t" << disease << "\t" << age << "\t" << wardno<< endl;

    file.close();
    pause_screen();
    return 0;
}

int deletePatients()
{
    string delName;
    cout << "Enter product name to delete: ";
    cin >> delName;

    fstream file("patients.txt", ios::in);
    fstream temp("temp.txt", ios::out);

    string name,disease;
    int age, wardno;
    bool found = false;

    while (file >> name >> disease >> age >>wardno)
    {
        if (name == delName)
        {
            found = true;
            continue;
        }
        temp << name << " " << disease << " " << age << " "<< wardno << endl;
    }

    file.close();
    temp.close();

    remove("patients.txt");
    rename("temp.txt", "patients.txt");
    if (found)
        cout << "patient deleted successfully!\n";
    else
        cout << "Patient not found!\n";

    pause_screen();
    return 0;
}
int Updatepatients()
{
    system("cls");
    setColor(12);
    cout << "===== UPDATE PATIENT =====\n";
    setColor(7);

    int patientID;
    cout << "Enter Patient ID to update: ";
    cin >> patientID;

    fstream file("patients.txt", ios::in);
    fstream temp("temp.txt", ios::out);

    int id, age;
    string name, disease;
    bool found = false;

    while (file >> id >> name >> age >> disease)
    {
        if (id == patientID)
        {
            found = true;

            setColor(14);
            cout << "\nEnter New Name: ";
            cin >> name;

            cout << "Enter New Age: ";
            cin >> age;

            cout << "Enter New Disease: ";
            cin >> disease;
            setColor(7);

            temp << id << " " << name << " " << age << " " << disease << endl;
        }
        else
        {
            temp << id << " " << name << " " << age << " " << disease << endl;
        }
    }

    file.close();
    temp.close();

    remove("patients.txt");
    rename("temp.txt", "patients.txt");

    if (found)
    {
        setColor(10);
        cout << "\nPatient updated successfully!\n";
    }
    else
    {
        setColor(12);
        cout << "\nPatient not found!\n";
    }

    setColor(7);
    pause_screen();
    return 0;
}
int addDoctors()
{
    string name , specialization;
    int id , fee;

    cout << "doctor name: ";
    cin >> name;

    cout << "id: ";
    cin >> id;

    cout << "doctor specialization: ";
    cin >> specialization;

    cout << "fee: ";
    cin >> fee;

    fstream file("patients.txt", ios::in);
    fstream temp("temp.txt", ios::out);
    bool found = false;

    file << id << " " << name << " " << specialization << " " << fee << endl;
    
    file.close();
    temp.close();

}
int viewdoctors()
{
    system("cls");
    setColor(12);
    cout << "===== DOCTORS LIST =====\n";
    setColor(7);

    fstream file("doctors.txt", ios::in);

    int id, fee;
    string name, specialization;

    cout << "ID\tName\tSpecialization\tFee\n";
    cout << "--------------------------------------\n";

    while (file >> id >> name >> specialization >> fee)
    {
        cout << id << "\t" << name << "\t" 
             << specialization << "\t\t" << fee << endl;
    }

    file.close();
    pause_screen();
    return 0;
}
int updatedoctors()
{
    system("cls");
    setColor(12);
    cout << "===== UPDATE DOCTOR =====\n";
    setColor(7);

    int searchId;
    cout << "Enter Doctor ID to update: ";
    cin >> searchId;

    fstream file("doctors.txt", ios::in);
    fstream temp("temp.txt", ios::out);

    int id, fee;
    string name, specialization;
    bool found = false;

    while (file >> id >> name >> specialization >> fee)
    {
        if (id == searchId)
        {
            found = true;

            setColor(14);
            cout << "New Name: ";
            cin >> name;
            cout << "New Specialization: ";
            cin >> specialization;
            cout << "New Fee: ";
            cin >> fee;
            setColor(7);

            temp << id << " " << name << " "
                 << specialization << " " << fee << endl;
        }
        else
        {
            temp << id << " " << name << " "
                 << specialization << " " << fee << endl;
        }
    }

    file.close();
    temp.close();

    remove("doctors.txt");
    rename("temp.txt", "doctors.txt");

    if (found)
        cout << "Doctor updated successfully!\n";
    else
        cout << "Doctor not found!\n";

    pause_screen();
    return 0;
}
int deletedoctors()
{
    system("cls");
    setColor(12);
    cout << "===== DELETE DOCTOR =====\n";
    setColor(7);

    int delId;
    cout << "Enter Doctor ID to delete: ";
    cin >> delId;

    fstream file("doctors.txt", ios::in);
    fstream temp("temp.txt", ios::out);

    int id, fee;
    string name, specialization;
    bool found = false;

    while (file >> id >> name >> specialization >> fee)
    {
        if (id == delId)
        {
            found = true;
            continue;
        }
        temp << id << " " << name << " "
             << specialization << " " << fee << endl;
    }

    file.close();
    temp.close();

    remove("doctors.txt");
    rename("temp.txt", "doctors.txt");

    if (found)
        cout << "Doctor deleted successfully!\n";
    else
        cout << "Doctor not found!\n";

    pause_screen();
    return 0;
}
void thankYouScreen()
{
    setColor(7);
    cout << "\n=================================\n";
    setColor(11);
    cout << "     THANK YOU FOR USING THIS SYSTEM    \n";
    setColor(7);
    cout << "  =================================\n";
}

// ================= PAUSE =================
int pause_screen()
{
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
    return 0;
}