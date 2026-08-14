// manage.cpp

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <cstdlib>
#include <cctype>

#include "database.cpp"

using namespace std;

vector <string> Tables;

struct Column
{
    string name;
    string type;
};

struct TableInfo
{
    string name;
    vector <Column> columns;
    vector <vector<string> > records;
};

vector <TableInfo> TableData;

void initialize();
void saveDatabase();
void showRecords(int QTable);
void createTable();
void dropTable();
void alterTable();
void insertData();
void updateData();
void deleteData();
void describeTable();
void Select();
void compileDatabase();
void generateShowRecords(int QTable);

int findTable(string name);
int findColumn(int table,string name);
int findColumnTemp(TableInfo t,string name);
string getLine(string message);
string trim(string s);
string lower(string s);
bool validName(string s);
bool validType(string s);
bool validValue(string type,string value);

void initialize()
{
    ifstream db("database.cpp");
    string line;

    if (!db)
    {
        cerr << "Initialization Failed!" << endl;
        return;
    }

    Tables.clear();
    TableData.clear();

    TableInfo current;
    bool insideTable=false;
    bool readingRecords=false;

    while (getline(db,line))
    {
        string x=trim(line);

        if (x.size()>8 && x.substr(0,8)=="//Table ")
        {
            if (insideTable)
                TableData.push_back(current);

            current=TableInfo();
            current.name=trim(x.substr(8));
            Tables.push_back(current.name);
            insideTable=true;
            readingRecords=false;
            continue;
        }

        if (!insideTable)
            continue;

        if (x=="public:")
            continue;

        if (x.find("vector <"+current.name+">") == 0 && x.find("Records") != string::npos)
        {
            readingRecords=true;
            continue;
        }

        if (readingRecords)
        {
            if (x=="};")
            {
                readingRecords=false;
                continue;
            }

            if (x.size()==0 || x[0]!='{')
                continue;

            if (x[x.size()-1]==',')
                x.erase(x.size()-1);
            if (x[x.size()-1]=='}')
                x.erase(x.size()-1);
            if (x[0]=='{')
                x.erase(0,1);

            vector <string> row;
            string value="";
            bool quote=false;
            char quoteChar=0;

            for (int i=0; i<x.size(); i++)
            {
                char ch=x[i];

                if ((ch=='"' || ch=='\'') && !quote)
                {
                    quote=true;
                    quoteChar=ch;
                    continue;
                }

                if (ch==quoteChar && quote)
                {
                    quote=false;
                    continue;
                }

                if (ch==',' && !quote)
                {
                    row.push_back(trim(value));
                    value="";
                }
                else
                    value+=ch;
            }

            if (value.size()>0 || row.size()>0)
                row.push_back(trim(value));

            current.records.push_back(row);
            continue;
        }

        if (x=="};")
            continue;

        string type,name;
        stringstream ss(x);
        ss >> type >> name;

        if (name.size()>0 && name[name.size()-1]==';')
            name.erase(name.size()-1);

        if (validType(type) && validName(name))
            current.columns.push_back({name,type});
    }

    if (insideTable)
        TableData.push_back(current);

    db.close();
}

string trim(string s)
{
    while (!s.empty() && isspace((unsigned char)s[0]))
        s.erase(0,1);

    while (!s.empty() && isspace((unsigned char)s[s.size()-1]))
        s.erase(s.size()-1,1);

    return s;
}

string lower(string s)
{
    for (int i=0; i<s.size(); i++)
        s[i]=tolower((unsigned char)s[i]);
    return s;
}

string getLine(string message)
{
    cout << message;
    string x;
    getline(cin,x);
    return trim(x);
}

bool validName(string s)
{
    if (s.size()==0)
        return false;

    if (!(isalpha((unsigned char)s[0]) || s[0]=='_'))
        return false;

    for (int i=1; i<s.size(); i++)
    {
        if (!(isalnum((unsigned char)s[i]) || s[i]=='_'))
            return false;
    }

    return true;
}

bool validType(string s)
{
    s=lower(s);

    if (s=="int" || s=="long" || s=="float" || s=="double" ||
        s=="char" || s=="bool" || s=="string")
        return true;

    return false;
}

bool validValue(string type,string value)
{
    try
    {
        if (type=="int")
            stoi(value);
        else if (type=="long")
            stol(value);
        else if (type=="float" || type=="double")
            stod(value);
        else if (type=="char" && value.size()!=1)
            return false;
        else if (type=="bool" && value!="0" && value!="1" && value!="true" && value!="false")
            return false;
    }
    catch (...)
    {
        return false;
    }

    return true;
}

int findTable(string name)
{
    for (int i=0; i<TableData.size(); i++)
    {
        if (TableData[i].name==name)
            return i;
    }

    return -1;
}

int findColumn(int table,string name)
{
    for (int i=0; i<TableData[table].columns.size(); i++)
    {
        if (TableData[table].columns[i].name==name)
            return i;
    }

    return -1;
}

int findColumnTemp(TableInfo t,string name)
{
    for (int i=0; i<t.columns.size(); i++)
    {
        if (t.columns[i].name==name)
            return i;
    }

    return -1;
}

void saveDatabase()
{
    ofstream db("database_new.cpp");

    if (!db)
    {
        cerr << "Failed to create database file!" << endl;
        return;
    }

    db << "#include <iostream>" << endl;
    db << "#include <string>" << endl;
    db << "#include <vector>" << endl;
    db << "using namespace std;" << endl << endl;

    for (int i=0; i<TableData.size(); i++)
    {
        TableInfo &t=TableData[i];

        db << "//Table " << t.name << endl;
        db << "class " << t.name << endl;
        db << "{" << endl;
        db << "public:" << endl;

        for (int j=0; j<t.columns.size(); j++)
        {
            db << "    " << t.columns[j].type << " " << t.columns[j].name << ";" << endl;
        }

        db << "};" << endl << endl;

        db << "vector <" << t.name << "> " << t.name << "Records = {" << endl;

        for (int r=0; r<t.records.size(); r++)
        {
            db << "    {";

            for (int c=0; c<t.columns.size(); c++)
            {
                if (c>0)
                    db << ", ";

                string value="";
                if (c<t.records[r].size())
                    value=t.records[r][c];

                if (t.columns[c].type=="string")
                    db << "\"" << value << "\"";
                else if (t.columns[c].type=="char")
                    db << "'" << (value.size()>0 ? value[0] : ' ') << "'";
                else if (value=="")
                    db << "0";
                else
                    db << value;
            }

            db << "}";

            if (r+1<t.records.size())
                db << ",";

            db << endl;
        }

        db << "};" << endl << endl;
    }

    db.close();

    remove("database.cpp");
    rename("database_new.cpp","database.cpp");

    cout << "Database source updated." << endl;
}

void compileDatabase()
{
    cout << "Compiling database.cpp..." << endl;

    int result=system("g++ -std=c++17 -c database.cpp -o database.o");

    if (result==0)
    {
        cout << "Compilation successful." << endl;
        remove("database.o");
    }
    else
        cout << "Compilation failed." << endl;
}

void generateShowRecords(int QTable)
{
    ofstream temp("showRecords.cpp");

    if (!temp)
        return;

    temp << "#include <iostream>" << endl;
    temp << "#include \"database.cpp\"" << endl << endl;
    temp << "using namespace std;" << endl << endl;
    temp << "int main()" << endl;
    temp << "{" << endl;
    temp << "    cout << \"Displaying records for table: " << TableData[QTable].name << "\" << endl;" << endl;
    temp << "    for (int i=0; i<" << TableData[QTable].name << "Records.size(); i++)" << endl;
    temp << "    {" << endl;

    for (int i=0; i<TableData[QTable].columns.size(); i++)
    {
        temp << "        cout << " << TableData[QTable].name << "Records[i].";
        temp << TableData[QTable].columns[i].name;
        temp << " << \"\\t\";" << endl;
    }

    temp << "        cout << endl;" << endl;
    temp << "    }" << endl;
    temp << "    return 0;" << endl;
    temp << "}" << endl;
    temp.close();
}

void showRecords(int QTable)
{
    initialize();

    if (QTable<0 || QTable>=TableData.size())
    {
        cout << "Invalid Table Selection!" << endl;
        return;
    }

    generateShowRecords(QTable);

    cout << "\nDisplaying records for table: " << TableData[QTable].name << endl;

    for (int i=0; i<TableData[QTable].columns.size(); i++)
        cout << TableData[QTable].columns[i].name << "\t";

    cout << endl;

    if (TableData[QTable].records.size()==0)
    {
        cout << "No records." << endl;
        return;
    }

    for (int i=0; i<TableData[QTable].records.size(); i++)
    {
        cout << i+1 << ". ";

        for (int j=0; j<TableData[QTable].records[i].size(); j++)
            cout << TableData[QTable].records[i][j] << "\t";

        cout << endl;
    }
}

int chooseTable()
{
    initialize();

    cout << "\nDisplaying Tables..." << endl;

    for (int i=0; i<Tables.size(); i++)
        cout << i << ". " << Tables[i] << endl;

    if (Tables.size()==0)
    {
        cout << "No tables found." << endl;
        return -1;
    }

    cout << "\nChoose Table: ";
    int QTable;
    cin >> QTable;
    cin.ignore(10000,'\n');

    if (QTable<0 || QTable>=Tables.size())
    {
        cout << "Invalid Table Selection!" << endl;
        return -1;
    }

    return QTable;
}

void createTable()
{
    initialize();

    cout << "Enter Table Name: ";
    string Tname;
    cin >> Tname;

    if (!validName(Tname) || findTable(Tname)!=-1)
    {
        cout << "Invalid or Existing Table Name!" << endl;
        return;
    }

    cout << "Enter No. of Columns: ";
    int cols;
    cin >> cols;

    if (cols<=0)
    {
        cout << "Invalid number of columns." << endl;
        return;
    }

    TableInfo t;
    t.name=Tname;

    for (int i=0; i<cols; i++)
    {
        string name,type;

        cout << "Enter name of column " << i+1 << ": ";
        cin >> name;

        cout << "Enter datatype of column " << i+1 << ": ";
        cin >> type;

        type=lower(type);

        if (!validName(name) || !validType(type) || findColumnTemp(t,name)!=-1)
        {
            cout << "Invalid column." << endl;
            return;
        }

        t.columns.push_back({name,type});
    }

    TableData.push_back(t);
    Tables.push_back(Tname);

    saveDatabase();
    compileDatabase();
}

void dropTable()
{
    initialize();

    int table=chooseTable();
    if (table==-1)
        return;

    cout << "Enter YES to confirm deleting this table: ";
    string confirm;
    cin >> confirm;

    if (confirm!="YES")
    {
        cout << "Cancelled." << endl;
        return;
    }

    TableData.erase(TableData.begin()+table);
    Tables.erase(Tables.begin()+table);

    saveDatabase();
    compileDatabase();
}

void alterTable()
{
    initialize();

    int table=chooseTable();
    if (table==-1)
        return;

    cout << "\nAlter Table Options:" << endl;
    cout << "1. Add Column" << endl;
    cout << "2. Rename Column" << endl;
    cout << "3. Drop Column" << endl;
    cout << "4. Back" << endl;
    cout << "Enter choice: ";

    int choice;
    cin >> choice;

    if (choice==1)
    {
        string name,type;

        cout << "Enter column name: ";
        cin >> name;
        cout << "Enter datatype: ";
        cin >> type;
        type=lower(type);

        if (!validName(name) || !validType(type) || findColumn(table,name)!=-1)
        {
            cout << "Invalid column." << endl;
            return;
        }

        TableData[table].columns.push_back({name,type});

        for (int i=0; i<TableData[table].records.size(); i++)
        {
            if (type=="string")
                TableData[table].records[i].push_back("");
            else if (type=="char")
                TableData[table].records[i].push_back(" ");
            else
                TableData[table].records[i].push_back("0");
        }

        saveDatabase();
        compileDatabase();
    }
    else if (choice==2)
    {
        string oldName,newName;

        cout << "Enter old column name: ";
        cin >> oldName;
        cout << "Enter new column name: ";
        cin >> newName;

        int col=findColumn(table,oldName);

        if (col==-1 || !validName(newName) || findColumn(table,newName)!=-1)
        {
            cout << "Invalid column." << endl;
            return;
        }

        TableData[table].columns[col].name=newName;
        saveDatabase();
        compileDatabase();
    }
    else if (choice==3)
    {
        string name;
        cout << "Enter column name: ";
        cin >> name;

        int col=findColumn(table,name);

        if (col==-1)
        {
            cout << "Column not found." << endl;
            return;
        }

        if (TableData[table].columns.size()==1)
        {
            cout << "Cannot remove the only column." << endl;
            return;
        }

        TableData[table].columns.erase(TableData[table].columns.begin()+col);

        for (int i=0; i<TableData[table].records.size(); i++)
        {
            if (col<TableData[table].records[i].size())
                TableData[table].records[i].erase(TableData[table].records[i].begin()+col);
        }

        saveDatabase();
        compileDatabase();
    }
}

void insertData()
{
    initialize();

    int table=chooseTable();
    if (table==-1)
        return;

    vector <string> values;

    cout << "\nEnter Data:" << endl;

    for (int i=0; i<TableData[table].columns.size(); i++)
    {
        string value;

        cout << TableData[table].columns[i].name << " (" << TableData[table].columns[i].type << "): ";
        cin >> value;

        if (!validValue(TableData[table].columns[i].type,value))
        {
            cout << "Invalid value." << endl;
            return;
        }

        values.push_back(value);
    }

    TableData[table].records.push_back(values);

    saveDatabase();
    cout << "Data Inserted." << endl;
    compileDatabase();
}

void updateData()
{
    initialize();

    int table=chooseTable();
    if (table==-1)
        return;

    showRecords(table);

    cout << "Enter record number to update: ";
    int record;
    cin >> record;
    cin.ignore(10000,'\n');

    if (record<1 || record>TableData[table].records.size())
    {
        cout << "Invalid record." << endl;
        return;
    }

    for (int i=0; i<TableData[table].columns.size(); i++)
    {
        string value=getLine("Enter new value for "+TableData[table].columns[i].name+" (blank=keep): ");

        if (value!="")
        {
            if (!validValue(TableData[table].columns[i].type,value))
            {
                cout << "Invalid value." << endl;
                return;
            }

            TableData[table].records[record-1][i]=value;
        }
    }

    saveDatabase();
    cout << "Data Updated." << endl;
    compileDatabase();
}

void deleteData()
{
    initialize();

    int table=chooseTable();
    if (table==-1)
        return;

    showRecords(table);

    cout << "Enter record number to delete: ";
    int record;
    cin >> record;

    if (record<1 || record>TableData[table].records.size())
    {
        cout << "Invalid record." << endl;
        return;
    }

    TableData[table].records.erase(TableData[table].records.begin()+record-1);

    saveDatabase();
    cout << "Data Deleted." << endl;
    compileDatabase();
}

void describeTable()
{
    initialize();

    int table=chooseTable();
    if (table==-1)
        return;

    cout << "\nTable: " << TableData[table].name << endl;
    cout << "Columns: " << TableData[table].columns.size() << endl;

    for (int i=0; i<TableData[table].columns.size(); i++)
    {
        cout << i+1 << ". " << TableData[table].columns[i].name;
        cout << " - " << TableData[table].columns[i].type << endl;
    }

    cout << "Records: " << TableData[table].records.size() << endl;
}

int Menu()
{
    cout << "\nMenu Options:" << endl;
    cout << "1. Data Definition Language" << endl;
    cout << "2. Data Manipulation Language" << endl;
    cout << "3. Data Query Language" << endl;
    cout << "4. Describe Table" << endl;
    cout << "5. Exit" << endl;
    cout << "Enter your choice: ";

    int choice;
    cin >> choice;
    cin.ignore(10000,'\n');
    return choice;
}

int Menu1()
{
    cout << "\nData Definition Language Options:" << endl;
    cout << "1. Create Table" << endl;
    cout << "2. Drop Table" << endl;
    cout << "3. Alter Table" << endl;
    cout << "4. Back to Main Menu" << endl;
    cout << "Enter your choice: ";

    int choice;
    cin >> choice;
    cin.ignore(10000,'\n');
    return choice;
}

int Menu2()
{
    cout << "\nData Manipulation Language Options:" << endl;
    cout << "1. Insert Data" << endl;
    cout << "2. Update Data" << endl;
    cout << "3. Delete Data" << endl;
    cout << "4. Back to Main Menu" << endl;
    cout << "Enter your choice: ";

    int choice;
    cin >> choice;
    cin.ignore(10000,'\n');
    return choice;
}

void Select()
{
    int QTable=chooseTable();

    if (QTable!=-1)
        showRecords(QTable);
}

int main()
{
    initialize();

    while (true)
    {
        int ch=Menu();

        if (ch==1)
        {
            while (true)
            {
                int op=Menu1();

                if (op==1)
                    createTable();
                else if (op==2)
                    dropTable();
                else if (op==3)
                    alterTable();
                else if (op==4)
                    break;
            }
        }
        else if (ch==2)
        {
            while (true)
            {
                int op=Menu2();

                if (op==1)
                    insertData();
                else if (op==2)
                    updateData();
                else if (op==3)
                    deleteData();
                else if (op==4)
                    break;
            }
        }
        else if (ch==3)
        {
            Select();
        }
        else if (ch==4)
        {
            describeTable();
        }
        else if (ch==5)
        {
            cout << "Exiting the program...";
            exit(0);
        }
    }
}
