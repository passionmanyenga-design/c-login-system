# User Login System in C

## Project Overview

This project is a C-based login system that demonstrates how user information can be managed using structures, file handling and a hash table data structure.

The system is designed to support user registration and login. It stores user information in a file and uses a hash table to organise and retrieve account records. Instead of searching through every stored user sequentially, the program uses a hashing approach to determine where a particular user record should be stored or searched for.

A key part of the project is the implementation of **separate chaining** to handle hash collisions. A collision occurs when two different user identifiers produce the same hash-table bucket. Separate chaining addresses this by allowing multiple records to be stored in a linked structure at the same bucket.

The project demonstrates how fundamental data structures can be applied to a practical programming problem.

## How the System Works

### 1. Storing User Information

The program uses C structures to organise user information into records. This makes it possible to manage related information together rather than handling every value independently.

File handling is used to read and write account information, allowing records to be retained between program executions.

### 2. Hash Table Initialisation

Before user records can be managed, the hash table is initialised. This prepares the table's buckets so that records can be inserted and retrieved.
<img width="800" height="400" alt="login" src="https://github.com/user-attachments/assets/75cf3182-9819-403e-a43b-76932cf3d9d6" />

### 3. Calculating the Hash Bucket

When a user record needs to be stored or located, a hashing function determines which bucket corresponds to the relevant key.

The calculated bucket provides the starting point for searching or inserting the record.

### 4. Handling Collisions with Separate Chaining

Different keys can sometimes produce the same bucket index. The system handles this through separate chaining.

Each bucket can maintain a linked chain of records. If another record maps to an occupied bucket, it can be added to that chain rather than overwriting the existing record.

This allows the program to manage collisions while keeping records organised.

### 5. Finding and Updating Records

The system includes operations for finding existing records and updating information.

A search begins at the calculated bucket and checks the records in its chain until the required entry is located or the chain has been exhausted.

### 6. Login Process

During login, the program uses the supplied account details to search for a matching stored user record. It then determines whether the provided details correspond to an existing account.

The system therefore combines file-based storage with hash-table lookup to support account management.
<img width="936" height="424" alt="logiiin" src="https://github.com/user-attachments/assets/57199569-5bd8-4ed4-9fd4-f773273104a5" />

## Key Features

- **User registration:** Supports adding user records to the system.
- **User login:** Checks supplied login details against stored account information.
- **File handling:** Reads and writes user records so that information can persist between executions.
- **Hash table implementation:** Organises user records using a hash-based lookup structure.
- **Separate chaining:** Handles hash collisions by maintaining linked chains within buckets.
- **Record searching:** Locates stored user records using the hashing mechanism.
- **Record updating:** Provides functionality for updating existing entries.
- **Structured programming:** Uses C structures and separate functions to organise the implementation.

## Main Technical Components

The implementation includes functions responsible for:

- Initialising the hash table.
- Calculating the appropriate bucket.
- Finding a user record.
- Inserting new records.
- Updating existing records.
- Processing login attempts.

These functions divide the system into smaller operations, making the code easier to organise, test and maintain.

## Technologies Used

- C
- Structures
- File handling
- Hash tables
- Linked lists / separate chaining
- Dynamic memory management

## Skills Demonstrated

C programming, data structures, algorithms, file handling, memory management, debugging, logical reasoning and problem-solving.

## Running the Project

Compile the source files using a C compiler such as GCC. The exact compilation command depends on the source files included in the repository and which file contains the `main()` function.

## Author

**Passion Manyenga**  
BSc Data Science and AI | University of Dundee
