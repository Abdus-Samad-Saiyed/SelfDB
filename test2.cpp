#include <iostream>
#include "database.cpp"

int main()
{
    cout << "Testing generated database" << endl;
    cout << "Student Records: " << studentRecords.size() << endl;

    for (int i=0; i<studentRecords.size(); i++)
    {
        cout << studentRecords[i].Name << " ";
        cout << studentRecords[i].Roll_No << " ";
        cout << studentRecords[i].Gender << endl;
    }

    return 0;
}
