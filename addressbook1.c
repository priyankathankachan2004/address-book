/*
 * Name         : Priyanka Thankachan
 * Date         : 14|08|2026
 * Description  : Address Book Project to create, search, edit, delete and display contacts.
 * Sample Input : Menu choice:Add contact
 * Sample Output: Contact added successfully!
 */



#include <stdio.h>
#include <string.h>
#include <ctype.h>

struct Contact {
    char name[50];
    char phone[20];
    char email[50];
};

struct AddressBook {
    struct Contact c1[100];
    int contactcount;
};

void createContact(struct AddressBook *myBook);
void searchContact(struct AddressBook *myBook);
void editContact(struct AddressBook *myBook);
void deleteContact(struct AddressBook *myBook);
void listContact(struct AddressBook *myBook);
void saveContact(struct AddressBook *myBook);
void loadContacts(struct AddressBook *myBook);

int main()
{
    struct AddressBook myBook;
    myBook.contactcount = 0;

    loadContacts(&myBook);

    int choice;

    do
    {
        printf("\n--- Address Book Menu ---\n");
        printf("1. Create Contact\n");
        printf("2. Search Contact\n");
        printf("3. Edit Contact\n");
        printf("4. Delete Contact\n");
        printf("5. List Contacts\n");
        printf("6. Save Contacts\n");
        printf("7. Exit\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice)
        {
            case 1:
                createContact(&myBook);
                break;

            case 2:
                searchContact(&myBook);
                break;

            case 3:
                editContact(&myBook);
                break;

            case 4:
                deleteContact(&myBook);
                break;

            case 5:
                listContact(&myBook);
                break;

            case 6:
                saveContact(&myBook);
                break;

            case 7:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 7);

    return 0;
}


//1. CREATE CONTACT 

void createContact(struct AddressBook *myBook)
{
    if (myBook->contactcount >= 100)
    {
        printf("Address book full!\n");
        return;
    }

    int idx = myBook->contactcount;
    int valid;
    int i;

    //name validation

    do
    {
        valid = 1;

        printf("Enter the name: ");
        scanf(" %[^\n]", myBook->c1[idx].name);

        for (i = 0; myBook->c1[idx].name[i] != '\0'; i++)
        {
            char ch = myBook->c1[idx].name[i];

            if (!isalpha((unsigned char)ch) && ch != ' ')
            {
                valid = 0;
                printf("Invalid name!\n");
                break;
            }
        }

    } while (!valid);


    //phone validation

    do
    {
        valid = 1;

        printf("Enter the phone number: ");
        scanf("%19s", myBook->c1[idx].phone);

        if (strlen(myBook->c1[idx].phone) != 10)
        {
            valid = 0;
            printf("Invalid phone number!\n");
            continue;
        }

        for (i = 0; myBook->c1[idx].phone[i] != '\0'; i++)
        {
            if (!isdigit((unsigned char)myBook->c1[idx].phone[i]))
            {
                valid = 0;
                printf("Invalid phone number!\n");
                break;
            }
        }

        //duplicate phone check

        if (valid)
        {
            for (int j = 0; j < idx; j++)
            {
                if (strcmp(myBook->c1[j].phone,
                           myBook->c1[idx].phone) == 0)
                {
                    valid = 0;
                    printf("Duplicate phone number found! Enter new phone number.\n");
                    break;
                }
            }
        }

    } while (!valid);


    //email validation

    do
    {
        valid = 1;

        printf("Enter the email: ");
        scanf("%49s", myBook->c1[idx].email);

        int len = strlen(myBook->c1[idx].email);

        //check uppercase and space

        for (i = 0; i < len; i++)
        {
            char ch = myBook->c1[idx].email[i];

            if (isupper((unsigned char)ch) || isspace((unsigned char)ch))
            {
                valid = 0;
                break;
            }
        }

        if (!valid)
        {
            printf("Invalid email!\n");
            continue;
        }

        //email format check

        char *at_ptr = strchr(myBook->c1[idx].email, '@');
        char *dot_com_ptr = strstr(myBook->c1[idx].email, ".com");

        if (at_ptr == NULL ||
            dot_com_ptr == NULL ||
            at_ptr >= dot_com_ptr ||
            *(dot_com_ptr + 4) != '\0')
        {
            valid = 0;
            printf("Invalid email!\n");
            continue;
        }

        //duplicate email check

        for (int j = 0; j < idx; j++)
        {
            if (strcmp(myBook->c1[j].email,
                       myBook->c1[idx].email) == 0)
            {
                valid = 0;
                printf("Duplicate email id found! Enter new email id .\n");
                break;
            }
        }

    } while (!valid);


    myBook->contactcount++;

    printf("Contact added successfully!\n");
}












//2. SEARCH CONTACT 

void searchContact(struct AddressBook *myBook)
{
    if (myBook->contactcount == 0)
    {
        printf("No contacts to search.\n");
        return;
    }

    int searchChoice;
    char searchValue[50];
    int found = 0;

    printf("\nSearch Options:\n");
    printf("1. Search by Name\n");
    printf("2. Search by Phone\n");
    printf("3. Search by Email\n");
    printf("Enter option: ");
    scanf("%d", &searchChoice);

    if (searchChoice < 1 || searchChoice > 3)
    {
        printf("Invalid search option!\n");
        return;
    }

    printf("Enter search Input: ");

    if (searchChoice == 1)
    {
        scanf(" %[^\n]", searchValue);
    }
    else
    {
        scanf("%49s", searchValue);
    }


    for (int i = 0; i < myBook->contactcount; i++)
    {
        char tempSource[50];
        char tempSearch[50];
        int match = 0;

        strcpy(tempSearch, searchValue);

        // Convert search value to lowercase 

        for (int k = 0; tempSearch[k] != '\0'; k++)
        {
            tempSearch[k] =
                tolower((unsigned char)tempSearch[k]);
        }


        if (searchChoice == 1)
        {
            strcpy(tempSource, myBook->c1[i].name);

            for (int k = 0; tempSource[k] != '\0'; k++)
            {
                tempSource[k] =
                    tolower((unsigned char)tempSource[k]);
            }

            if (strstr(tempSource, tempSearch) != NULL)
            {
                match = 1;
            }
        }

        else if (searchChoice == 2)
        {
            if (strcmp(myBook->c1[i].phone, searchValue) == 0)
            {
                match = 1;
            }
        }

        else if (searchChoice == 3)
        {
            if (strcmp(myBook->c1[i].email, searchValue) == 0)
            {
                match = 1;
            }
        }


        if (match)
        {
            if (!found)
            {
                printf("\nContact Found:\n");
                found = 1;
            }

            printf("Name: %s | Phone: %s | Email: %s\n",
                   myBook->c1[i].name,
                   myBook->c1[i].phone,
                   myBook->c1[i].email);
        }
    }


    if (!found)
    {
        printf("Contact Not Found!\n");
    }
}











//3. EDIT CONTACT 

void editContact(struct AddressBook *myBook)
{
    if (myBook->contactcount == 0)
    {
        printf("No contacts available to edit.\n");
        return;
    }

    int searchChoice;
    char searchValue[50];

    printf("\n--- Edit Contact: Search First ---\n");
    printf("1. Search by Name\n");
    printf("2. Search by Phone\n");
    printf("3. Search by Email\n");
    printf("Enter choice to search: ");
    scanf("%d", &searchChoice);

    if (searchChoice < 1 || searchChoice > 3)
    {
        printf("Invalid search option!\n");
        return;
    }

    printf("Enter search input: ");

    if (searchChoice == 1)
    {
        scanf(" %[^\n]", searchValue);
    }
    else
    {
        scanf("%49s", searchValue);
    }


    int foundIndices[100];
    int foundCount = 0;


    //search for contact

    for (int i = 0; i < myBook->contactcount; i++)
    {
        char tempSource[50];
        char tempSearch[50];

        strcpy(tempSearch, searchValue);

        for (int k = 0; tempSearch[k] != '\0'; k++)
        {
            tempSearch[k] =
                tolower((unsigned char)tempSearch[k]);
        }


        if (searchChoice == 1)
        {
            strcpy(tempSource, myBook->c1[i].name);

            for (int k = 0; tempSource[k] != '\0'; k++)
            {
                tempSource[k] =
                    tolower((unsigned char)tempSource[k]);
            }

            if (strstr(tempSource, tempSearch) != NULL)
            {
                foundIndices[foundCount] = i;
                foundCount++;
            }
        }

        else if (searchChoice == 2)
        {
            if (strcmp(myBook->c1[i].phone, searchValue) == 0)
            {
                foundIndices[foundCount] = i;
                foundCount++;
            }
        }

        else if (searchChoice == 3)
        {
            if (strcmp(myBook->c1[i].email, searchValue) == 0)
            {
                foundIndices[foundCount] = i;
                foundCount++;
            }
        }
    }


    if (foundCount == 0)
    {
        printf("No matching contact found.\n");
        return;
    }


    //display matching contacts

    printf("\nMatching Contacts Found:\n");

    for (int i = 0; i < foundCount; i++)
    {
        int idx = foundIndices[i];

        printf("%d. Name: %s | Phone: %s | Email: %s\n",
               i + 1,
               myBook->c1[idx].name,
               myBook->c1[idx].phone,
               myBook->c1[idx].email);
    }


    //select contact

    int optionChoice;

    printf("\nEnter the option to edit: ");
    scanf("%d", &optionChoice);

    if (optionChoice < 1 || optionChoice > foundCount)
    {
        printf("Invalid option selected! Edit stopped.\n");
        return;
    }

    int actualIdx = foundIndices[optionChoice - 1];

    printf("Contact selected successfully!\n");


    //select what to edit

    int editChoice;

    printf("\nWhat do you want to edit?\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter choice: ");
    scanf("%d", &editChoice);


    char newInput[50];
    int i;


    //edit name

    if (editChoice == 1)
    {
        printf("Enter new name: ");
        scanf(" %[^\n]", newInput);

        for (i = 0; newInput[i] != '\0'; i++)
        {
            char ch = newInput[i];

            if (!isalpha((unsigned char)ch) &&
                ch != ' ' &&
                ch != '.')
            {
                printf("Invalid name! Edit stopped.\n");
                return;
            }
        }

        strcpy(myBook->c1[actualIdx].name, newInput);

        printf("Name updated successfully!\n");
    }


    //edit phone number

    else if (editChoice == 2)
    {
        printf("Enter new phone number: ");
        scanf("%49s", newInput);

        if (strlen(newInput) != 10)
        {
            printf("Invalid phone number! Edit stopped.\n");
            return;
        }


        for (i = 0; newInput[i] != '\0'; i++)
        {
            if (!isdigit((unsigned char)newInput[i]))
            {
                printf("Invalid phone number! Edit stopped.\n");
                return;
            }
        }


        //check duplicate phone number

        for (i = 0; i < myBook->contactcount; i++)
        {
            if (i != actualIdx &&
                strcmp(myBook->c1[i].phone, newInput) == 0)
            {
                printf("Duplicate phone number found! Edit stopped.\n");
                return;
            }
        }


        strcpy(myBook->c1[actualIdx].phone, newInput);

        printf("Phone number updated successfully!\n");
    }


    //edit email

    else if (editChoice == 3)
    {
        printf("Enter new email: ");
        scanf("%49s", newInput);

        int len = strlen(newInput);

        for (i = 0; i < len; i++)
        {
            char ch = newInput[i];

            if (isupper((unsigned char)ch) ||
                isspace((unsigned char)ch))
            {
                printf("Invalid email! Edit stopped.\n");
                return;
            }
        }


        char *at_ptr = strchr(newInput, '@');
        char *dot_com_ptr = strstr(newInput, ".com");


        if (at_ptr == NULL ||
            dot_com_ptr == NULL ||
            at_ptr >= dot_com_ptr ||
            *(dot_com_ptr + 4) != '\0')
        {
            printf("Invalid email! Edit stopped.\n");
            return;
        }


        //check duplicate email

        for (i = 0; i < myBook->contactcount; i++)
        {
            if (i != actualIdx &&
                strcmp(myBook->c1[i].email, newInput) == 0)
            {
                printf("Duplicate email found! Edit stopped.\n");
                return;
            }
        }


        strcpy(myBook->c1[actualIdx].email, newInput);

        printf("Email updated successfully!\n");
    }


    else
    {
        printf("Invalid option selected! Edit stopped.\n");
    }
}





















//4. DELETE CONTACT 

void deleteContact(struct AddressBook *myBook)
{
    if (myBook->contactcount == 0)
    {
        printf("No contacts available to delete.\n");
        return;
    }

    int searchChoice;
    char searchValue[50];

    printf("\n--- Delete Contact: Search First ---\n");
    printf("1. Search by Name\n");
    printf("2. Search by Phone\n");
    printf("3. Search by Email\n");
    printf("Enter choice to search: ");
    scanf("%d", &searchChoice);

    if (searchChoice < 1 || searchChoice > 3)
    {
        printf("Invalid search option!\n");
        return;
    }


    printf("Enter search input: ");

    if (searchChoice == 1)
    {
        scanf(" %[^\n]", searchValue);
    }
    else
    {
        scanf("%49s", searchValue);
    }


    int foundIndices[100];
    int foundCount = 0;


    //search contact

    for (int i = 0; i < myBook->contactcount; i++)
    {
        char tempSource[50];
        char tempSearch[50];

        strcpy(tempSearch, searchValue);

        for (int k = 0; tempSearch[k] != '\0'; k++)
        {
            tempSearch[k] =
                tolower((unsigned char)tempSearch[k]);
        }


        if (searchChoice == 1)
        {
            strcpy(tempSource, myBook->c1[i].name);

            for (int k = 0; tempSource[k] != '\0'; k++)
            {
                tempSource[k] =
                    tolower((unsigned char)tempSource[k]);
            }

            if (strstr(tempSource, tempSearch) != NULL)
            {
                foundIndices[foundCount] = i;
                foundCount++;
            }
        }

        else if (searchChoice == 2)
        {
            if (strcmp(myBook->c1[i].phone, searchValue) == 0)
            {
                foundIndices[foundCount] = i;
                foundCount++;
            }
        }

        else if (searchChoice == 3)
        {
            if (strcmp(myBook->c1[i].email, searchValue) == 0)
            {
                foundIndices[foundCount] = i;
                foundCount++;
            }
        }
    }


    if (foundCount == 0)
    {
        printf("No matching contact found.\n");
        return;
    }


    //display matching contact

    printf("\nMatching Contacts Found:\n");

    for (int i = 0; i < foundCount; i++)
    {
        int idx = foundIndices[i];

        printf("%d. Name: %s | Phone: %s | Email: %s\n",
               i + 1,
               myBook->c1[idx].name,
               myBook->c1[idx].phone,
               myBook->c1[idx].email);
    }


    //select contact to delete

    int optionChoice;

    printf("\nEnter the option to delete: ");
    scanf("%d", &optionChoice);

    if (optionChoice < 1 || optionChoice > foundCount)
    {
        printf("Invalid option selected! Deletion stopped.\n");
        return;
    }


    int actualIdx = foundIndices[optionChoice - 1];

    printf("Contact selected successfully!\n");


    //confirm delete

    char confirm;

    printf("\nAre you sure you want to delete this contact? (y/n): ");
    scanf(" %c", &confirm);


    if (confirm == 'y' || confirm == 'Y')
    {
        for (int i = actualIdx;
             i < myBook->contactcount - 1;
             i++)
        {
            myBook->c1[i] = myBook->c1[i + 1];
        }

        myBook->contactcount--;

        printf("Contact deleted successfully!\n");
    }

    else
    {
        printf("Deletion cancelled. Contact was not deleted.\n");
    }
}




















//5. LIST CONTACTS 

void listContact(struct AddressBook *myBook) {
    if (myBook->contactcount == 0) {
        printf("No contacts available.\n");
        return;
    }

    printf("\n--- Contact List ---\n\n");
    
    //top border line
    printf("-----------------------------------------------------------------------------------------\n");
    //table header with aligned columns
    printf("%-5s | %-30s | %-20s | %-30s\n", "S.No", "Name", "Phone", "Email");
    //divider line under header
    printf("-----------------------------------------------------------------------------------------\n");

    for (int i = 0; i < myBook->contactcount; i++) {
        //format serial number with dot
        char serialNum[20];
        snprintf(serialNum, sizeof(serialNum), "%d.", i + 1);

        //print contact details aligned under headers with pipe separator
        printf("%-5s | %-30s | %-20s | %-30s\n", 
               serialNum, 
               myBook->c1[i].name, 
               myBook->c1[i].phone, 
               myBook->c1[i].email);
    }

    //bottom border line
    printf("-----------------------------------------------------------------------------------------\n");
}






















//6. SAVE CONTACTS 

void saveContact(struct AddressBook *myBook)
{
    FILE *fp = fopen("contacts.csv", "w");

    if (fp == NULL)
    {
        printf("Error opening file to save contacts!\n");
        return;
    }


    fprintf(fp, "# %d\n", myBook->contactcount);


    for (int i = 0; i < myBook->contactcount; i++)
    {
        fprintf(fp,
                "%s,%s,%s\n",
                myBook->c1[i].name,
                myBook->c1[i].phone,
                myBook->c1[i].email);
    }


    fclose(fp);

    printf("Contacts saved successfully to contacts.csv!\n");
}





















// LOAD CONTACTS

void loadContacts(struct AddressBook *myBook)
{
    FILE *fp = fopen("contacts.csv", "r");

    if (fp == NULL)
    {
        return;
    }


    int count = 0;


    if (fscanf(fp, "# %d\n", &count) == 1)
    {
        if (count > 100)
        {
            count = 100;
        }


        for (int i = 0; i < count; i++)
        {
            if (fscanf(fp,
                       " %49[^,],%19[^,],%49[^\n]\n",
                       myBook->c1[i].name,
                       myBook->c1[i].phone,
                       myBook->c1[i].email) == 3)
            {
                myBook->contactcount++;
            }
        }
    }


    fclose(fp);
}
