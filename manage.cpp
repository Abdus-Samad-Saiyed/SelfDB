#include <iostream>
#include <fstream>
#include <string>
#include <vector>

#include "database.cpp"

using namespace std;

// int displayTables();
// int queryData(string &tableName);

int Menu()
{
    cout << "Menu Options:" << endl;
    cout << "1. Data Definition Language" << endl;
    cout << "2. Data Manipulation Language" << endl;
    cout << "3. Data Query Language" << endl;
    cout << "4. Exit" << endl;
    cout << "Enter your choice: ";
    int choice;
    cin >> choice;
    return choice;
}

int Menu1()
{
    cout << "Data Definition Language Options:" << endl;
    cout << "1. Create Table" << endl;
    cout << "2. Drop Table" << endl;
    cout << "3. Alter Table" << endl;
    cout << "4. Back to Main Menu" << endl;
    cout << "Enter your choice: ";
    int choice;
    cin >> choice;
    return choice;
}

int Menu2()
{
    cout << "Data Manipulation Language Options:" << endl;
    cout << "1. Insert Data" << endl;
    cout << "2. Update Data" << endl;
    cout << "3. Delete Data" << endl;
    cout << "4. Back to Main Menu" << endl;
    cout << "Enter your choice: ";
    int choice;
    cin >> choice;
    return choice;
}

int Select()
{
    cout << "Displaying Tables..." << endl;
    // displayTables();
    cout << "Enter table name to query: ";
    string tableName;
    cin >> tableName;
    cout << "Querying data from table: " << tableName << endl;
    // queryData(tableName);
    return 0;
}

void displayTables()
{
    
}

int main()
{
    while (true)
    {
        int ch=Menu();
        if (ch==1)
        {
            Menu1();
        }
        else if (ch==2)
        {
            Menu2();
        }
        else if (ch==3)
        {
            Select();
        }
        else
        {
            cout << "Exiting the program...";
            exit(1);
        }
    }
}
