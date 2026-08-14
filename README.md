# SelfDB

This is my small DBMS project in C++.

The main idea is that the database is also a C++ program. Tables are stored as classes in `database.cpp` and records are stored in vectors.

The manager program reads `database.cpp`, changes it when a database operation is performed and then compiles the new file.

## Things implemented

- Create Table
- Drop Table
- Alter Table
  - Add Column
  - Rename Column
  - Drop Column
- Insert Data
- Update Data
- Delete Data
- Select / Display Data
- Describe Table
- Generate `showRecords.cpp`
- Compile the generated database after changes

## Compile

```text
g++ -std=c++17 manage1.cpp -o manage1
./manage1
```

There is also a small `test2.cpp` file which includes `database.cpp` directly and checks the generated classes and records.

The project is intentionally based around source code generation rather than using an existing database library. The database schema is therefore represented by C++ classes and changing the schema changes the source file itself.
