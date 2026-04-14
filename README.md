# CSV to SQL Compiler 🚀

A lightweight, purely scratch-built C++ command-line tool that parses `.csv` files and translates them into deployable `.sql` queries.

This compiler takes a simple comma-separated database format and builds out exactly what you need: `CREATE TABLE` and dynamically escaped `INSERT INTO` declarations.

## Project Architecture

This project strictly follows basic compiler design and segregates logic across three core, distinct phases (each written in less than 100 lines for ultimate readability!):

1. **The Lexer** (`lexer.h` / `lexer.cpp`): 
   Iterates through raw bytes one by one and turns strings separated by commas and newlines into cleanly identified `Token` fragments, while automatically managing text wrapped in `"quotes"`.

2. **The Parser** (`parser.h` / `parser.cpp`):
   Sits behind the Lexer and bundles all raw tokens into a formatted 2-dimensional string array representing predictable Columns and Rows without complex abstractions.

3. **The Code Generator** (`codegen.h` / `codegen.cpp`):
   Takes the parsed 2D array, infers underlying data types based on characters (differentiating numbers from string values), outputs a full `CREATE TABLE` setup, and loops through the array printing out structured `INSERT` queries.

## Requirements
* Visual Studio (with C++ Desktop development tools) or Minimum MSVC Compiler (on Windows) / GCC
* CMake 3.10+

## Step-By-Step Execution / Compilation Guide

This project is built using native **CMake**. Here is how to compile and run it from your terminal:

### 1. Build the Executable
Open Windows PowerShell, navigate to the `csv-2-sql` directory, and sequentially execute these statements:

```powershell
# Create a fresh directory for build files
mkdir build
cd build

# Use CMake to configure the environment
cmake ..

# Run compiling commands for an optimized release binary
cmake --build . --config Release
```

### 2. View your Executable
If you successfully compiled the app, head inside your `/Release` folder. You will now see `csv_to_sql.exe`.

### 3. Run the App!
Execute the program via command line. It requires three arguments:
- Target Input CSV file
- Named Reference Table you wish to deploy over
- The Target SQL output filepath

```powershell
# Typical format: 
./Release/csv_to_sql.exe <my_input_file.csv> <MyNewSQLTableName> <my_output_script.sql>

# For example testing against the test.csv:
./Release/csv_to_sql.exe ../test.csv EnhancedUsers ../output.sql
```

## Features Demo
- Automatic **Quote-Unwrapping**: A value containing raw commas like `"Smith, Dan"` will cleanly translate out to `Smith, Dan`.
- **Dynamic Type Definition**: 
  - If it checks all numeric characters down a sample column... `CREATE TABLE` declares it as `INT` resulting in a strict `VALUES (12)` parameter. 
  - If alphanumeric, it falls back to `VARCHAR`, declaring out dynamically wrapped string values like `VALUES ('hello')`.
- **Clean Fallbacks**: Single quotes passed inside string properties automatically convert to standard `''` bypass queries guaranteeing zero syntax corruption inside SQL viewers.
