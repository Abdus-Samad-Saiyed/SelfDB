# SelfDB
A lightweight C++17 DBMS that represents tables as C++ classes and persists schema/data through generated source code.


# SelfDB

SelfDB is a lightweight database management system written in C++17.

The main idea behind the project is to represent database tables as C++ classes and records as typed `vector` collections. Instead of storing the schema separately in a conventional database format, SelfDB persists the database structure through generated C++ source code.

## Features

- Create and drop tables
- Add, rename and remove columns
- Insert, update and delete records
- Select and display records
- Describe table schemas
- Schema and value validation
- Schema migration while preserving existing records
- Automatic source generation and rewriting
- Recompilation and validation of generated database source
- Dynamic generation of C++ query programs

## How it works

A table is represented internally as a C++ class, while its columns and records are represented using typed C++ structures and collections.

When a schema or data operation changes the database, SelfDB:

1. Parses the existing database source.
2. Applies the requested change.
3. Generates the updated C++ source.
4. Writes the new source to disk.
5. Recompiles the generated source.
6. Validates the resulting database representation.

Query operations can also generate a separate `showRecords.cpp` program for displaying table contents.

```text
Database Operation
        |
        v
 Parse Existing Source
        |
        v
 Modify Schema / Data
        |
        v
 Generate C++ Source
        |
        v
 Write database.cpp
        |
        v
 Compile
        |
        v
 Validate
