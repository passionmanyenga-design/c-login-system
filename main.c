

#include <stdio.h>
#include "hash_table.h"

int main()
{
    HashTable ht;

    // Initialise the hash table
    initialise_hash_table(&ht);

    printf("===== HASH TABLE TESTS =====\n\n");

    // TEST 1: Check the hash function
    printf("Test 1: Hash function\n");
    printf("Bucket for user 12: %d\n\n",
           get_bucket_for_user(12));

    // TEST 2: Register a new user
    printf("Test 2: Register a user\n");

    int result = register_user(&ht, 12, "hello123");

    printf("%s\n\n",
           result == SUCCESS ? "User registered successfully."
                             : "User registration failed.");

    // TEST 3: Check the correct password
    printf("Test 3: Correct password\n");

    result = is_valid_password(&ht, 12, "hello123");

    printf("%s\n\n",
           result == SUCCESS ? "Correct password accepted."
                             : "Correct password rejected.");

    // TEST 4: Check an incorrect password
    printf("Test 4: Incorrect password\n");

    result = is_valid_password(&ht, 12, "wrong123");

    printf("%s\n\n",
           result == ERROR ? "Incorrect password rejected, as expected."
                           : "Incorrect password accepted unexpectedly.");

    // TEST 5: Check a user who does not exist
    printf("Test 5: Non-existing user\n");

    result = is_valid_password(&ht, 99, "hello123");

    printf("%s\n\n",
           result == ERROR ? "Non-existing user rejected, as expected."
                           : "Non-existing user accepted unexpectedly.");

    // TEST 6: Update an existing user's password
    printf("Test 6: Update existing user password\n");

    result = register_user(&ht, 12, "newpass456");

    printf("Password update: %s\n",
           result == SUCCESS ? "Successful." : "Failed.");

    result = is_valid_password(&ht, 12, "hello123");

    printf("Old password: %s\n",
           result == ERROR ? "Rejected, as expected."
                           : "Accepted unexpectedly.");

    result = is_valid_password(&ht, 12, "newpass456");

    printf("New password: %s\n\n",
           result == SUCCESS ? "Accepted, as expected."
                             : "Rejected unexpectedly.");

    // TEST 7: Find a registered user
    printf("Test 7: Find user\n");

    User *user = find_user(&ht, 12);

    if (user != NULL)
        printf("User found. ID: %d\n\n", user->user_id);
    else
        printf("User not found.\n\n");

    // TEST 8: Check invalid user ID
    printf("Test 8: Invalid user ID\n");

    result = register_user(&ht, 3000, "password123");

    printf("%s\n\n",
           result == ERROR ? "Invalid user ID rejected, as expected."
                           : "Invalid user ID accepted unexpectedly.");

    // TEST 9: Load users from a file
    printf("Test 9: Load users from file\n");

    // Use a separate, empty hash table for this test
    HashTable file_table;
    initialise_hash_table(&file_table);

    result = load_users_from_file(&file_table, "users.txt");

    if (result == SUCCESS)
        printf("Users loaded from file successfully.\n");
    else
        printf("Failed to load users from file.\n");

    // Check the users and passwords loaded from the file
    printf("\nChecking loaded users:\n");

    printf("User 12: %s\n",
           is_valid_password(&file_table, 12, "hello123") == SUCCESS
           ? "Correct password accepted."
           : "Password check failed.");

    printf("User 23: %s\n",
           is_valid_password(&file_table, 23, "password456") == SUCCESS
           ? "Correct password accepted."
           : "Password check failed.");

    printf("User 34: %s\n",
           is_valid_password(&file_table, 34, "test789") == SUCCESS
           ? "Correct password accepted."
           : "Password check failed.");

    printf("User 45: %s\n",
           is_valid_password(&file_table, 45, "mypass123") == SUCCESS
           ? "Correct password accepted."
           : "Password check failed.");

    // Check an incorrect password for a loaded user
    printf("\nChecking an incorrect loaded password:\n");

    result = is_valid_password(&file_table, 23, "wrongpassword");

    printf("%s\n\n",
           result == ERROR ? "Incorrect password rejected, as expected."
                           : "Incorrect password accepted unexpectedly.");

    // TEST 10: Free both hash tables
    printf("Test 10: Free hash tables\n");

    free_buckets(&ht);
    free_buckets(&file_table);

    if (find_user(&ht, 12) == NULL &&
        find_user(&file_table, 12) == NULL)
    {
        printf("Both hash tables cleared successfully.\n\n");
    }
    else
    {
        printf("A hash table was not cleared correctly.\n\n");
    }

    printf("===== TESTING COMPLETE =====\n");

    return 0;
}
