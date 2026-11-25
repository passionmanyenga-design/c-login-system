
#include "hash_table.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Initialise the hash table by setting every bucket to NULL.
   This means that the table starts off empty. */
void initialise_hash_table(HashTable *ht)
{
    if (ht == NULL)
        return;

    for (int i = 0; i < HASH_TABLE_SIZE; i++)
    {
        ht->buckets[i] = NULL;
    }
}

/* Calculate which bucket a user belongs to using the
   hash function: user ID % HASH_TABLE_SIZE. */
int get_bucket_for_user(int user_id)
{
    /* Only accept user IDs within the permitted range. */
    if (user_id < 1 || user_id > 2139)
        return -1;

    return user_id % HASH_TABLE_SIZE;
}

/* Search for a user with the given ID.
   Return a pointer to the user if found, otherwise return NULL. */
User *find_user(const HashTable *ht, int user_id)
{
    if (ht == NULL)
        return NULL;

    /* Calculate the bucket where this user should be stored. */
    int bucket = get_bucket_for_user(user_id);

    if (bucket == -1)
        return NULL;

    /* Start searching at the first user in the bucket. */
    User *current = ht->buckets[bucket];

    /* Move through the linked list until the user is found
       or the end of the list is reached. */
    while (current != NULL)
    {
        if (current->user_id == user_id)
            return current;

        current = current->next;
    }

    return NULL;
}

/* Register a new user or update the password of an existing user. */
int register_user(HashTable *ht, int user_id, char password[])
{
    if (ht == NULL || password == NULL)
        return ERROR;

    /* Find the correct bucket for the user ID. */
    int bucket = get_bucket_for_user(user_id);

    if (bucket == -1)
        return ERROR;

    /* Check that the password does not exceed the maximum length. */
    size_t length = strlen(password);

    if (length > MAX_PASSWORD_LEN)
        return ERROR;

    /* If the user already exists, update their password. */
    User *existing = find_user(ht, user_id);

    if (existing != NULL)
    {
        strcpy(existing->password, password);
        return SUCCESS;
    }

    /* Create space in memory for a new user. */
    User *new_user = malloc(sizeof(User));

    /* Return an error if memory allocation fails. */
    if (new_user == NULL)
        return ERROR;

    /* Store the user's ID and password. */
    new_user->user_id = user_id;
    strcpy(new_user->password, password);

    /* Insert the new user at the beginning (head) of the bucket's list. */
    new_user->next = ht->buckets[bucket];
    ht->buckets[bucket] = new_user;

    return SUCCESS;
}

/* Check whether the supplied password matches the password
   stored for the specified user ID. */
int is_valid_password(const HashTable *ht, int user_id, char password[])
{
    if (ht == NULL || password == NULL)
        return ERROR;

    /* Reject passwords that exceed the permitted length. */
    if (strlen(password) > MAX_PASSWORD_LEN)
        return ERROR;

    /* Find the user before checking their password. */
    User *user = find_user(ht, user_id);

    /* The user does not exist. */
    if (user == NULL)
        return ERROR;

    /* Compare the supplied password with the stored password. */
    if (strcmp(user->password, password) == 0)
        return SUCCESS;

    return ERROR;
}

/* Free all dynamically allocated users and reset the hash table. */
void free_buckets(HashTable *ht)
{
    if (ht == NULL)
        return;

    /* Visit every bucket in the hash table. */
    for (int i = 0; i < HASH_TABLE_SIZE; i++)
    {
        User *current = ht->buckets[i];

        /* Free each user in the bucket's linked list. */
        while (current != NULL)
        {
            User *next_user = current->next;

            free(current);

            /* Move to the next user before continuing. */
            current = next_user;
        }

        /* Mark the bucket as empty after freeing its users. */
        ht->buckets[i] = NULL;
    }
}

/* Read user IDs and passwords from a file and add them
   to the hash table. */
int load_users_from_file(HashTable *ht, char filename[])
{
    if (ht == NULL || filename == NULL || filename[0] == '\0')
        return ERROR;

    /* Open the file in read mode. */
    FILE *file = fopen(filename, "r");

    if (file == NULL)
        return ERROR;

    /* Load into a temporary table first. This prevents the actual
       table from being partially filled if an error occurs. */
    HashTable temporary;

    initialise_hash_table(&temporary);

    int user_id;
    char password[MAX_PASSWORD_LEN + 2];

    int result = SUCCESS;

    /* Read each user ID and password from the file. */
    while (1)
    {
        int scan_result = fscanf(file, "%d %41s",
                                 &user_id, password);

        /* Stop when the end of the file is reached. */
        if (scan_result == EOF)
            break;

        /* Each record must contain both a user ID and password. */
        if (scan_result != 2)
        {
            result = ERROR;
            break;
        }

        /* Check that the password is within the allowed length. */
        if (strlen(password) > MAX_PASSWORD_LEN)
        {
            result = ERROR;
            break;
        }

        /* Check that the user ID is valid. */
        if (get_bucket_for_user(user_id) == -1)
        {
            result = ERROR;
            break;
        }

        /* Register users in the order they appear in the file. */
        if (register_user(&temporary, user_id, password) != SUCCESS)
        {
            result = ERROR;
            break;
        }
    }

    /* Check whether an error occurred while reading the file. */
    if (ferror(file))
        result = ERROR;

    /* Close the file after reading. */
    if (fclose(file) != 0)
        result = ERROR;

    /* If loading failed, free the temporary table and return an error. */
    if (result != SUCCESS)
    {
        free_buckets(&temporary);
        return ERROR;
    }

    /* Copy the successfully loaded users into the actual hash table. */
    for (int i = 0; i < HASH_TABLE_SIZE; i++)
    {
        ht->buckets[i] = temporary.buckets[i];
        temporary.buckets[i] = NULL;
    }

    return SUCCESS;
}
