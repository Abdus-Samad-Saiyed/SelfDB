#include <iostream>
#include "database.cpp"

using namespace std;

int main()
{
    cout << "Displaying records for table: testtable" << endl;
    for (int i=0; i<testtableRecords.size(); i++)
    {
        cout << testtableRecords[i].Name << "\t";
        cout << testtableRecords[i].Age << "\t";
        cout << testtableRecords[i].Gender << "\t";
        cout << endl;
    }
    return 0;
}
