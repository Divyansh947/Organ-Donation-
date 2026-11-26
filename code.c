
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Module 4: ENUM and user-defined data types */

typedef enum {
    HEART = 1,
    KIDNEY,
    LIVER,
    LUNGS,
    EYES
} Organ;

/* Module 4: Union */

union ContactDetails {
    char phone[20];
    int extension;
};

/* Module 4: Nested structure */

struct PersonalInfo {
    char name[50];
    int age;
};

/* Module 4: Structure and typedef */

typedef struct {
    struct PersonalInfo personal;
    char bloodGroup[10];
    union ContactDetails contact;
    Organ organ;
} Donor;

/* Function declarations */

void readLine(char str[], int size);
int readInt(char message[]);
void addDonor(Donor **donors, int *count);
void displayDonors(Donor *donors, int count);
void searchDonor(Donor *donors, int count);
void updateDonor(Donor *donors, int count);
void deleteDonor(Donor **donors, int *count);
void saveToFile(Donor *donors, int count);
void loadFromFile(Donor **donors, int *count);
void matrixAddition();
void freeMemory(Donor *donors);
int countAdults(Donor *donors, int count, int index);
const char *organName(Organ organ);

/* Input function */

void readLine(char str[], int size)
{
    fgets(str, size, stdin);
    str[strcspn(str, "\n")] = '\0';
}

/* Read integer safely */

int readInt(char message[])
{
    char input[50];
    int number;

    while (1) {
        printf("%s", message);
        readLine(input, sizeof(input));

        if (sscanf(input, "%d", &number) == 1) {
            return number;
        }

        printf("Please enter a valid number.\n");
    }
}

/* Display organ name */

const char *organName(Organ organ)
{
    switch (organ) {
        case HEART: return "Heart";
        case KIDNEY: return "Kidney";
        case LIVER: return "Liver";
        case LUNGS: return "Lungs";
        case EYES: return "Eyes";
        default: return "Unknown";
    }
}

/* Module 2 and 3: Add donor using dynamic memory and pointers */

void addDonor(Donor **donors, int *count)
{
    Donor *temp;

    temp = (Donor *)realloc(
        *donors, (*count + 1) * sizeof(Donor)
    );

    if (temp == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    *donors = temp;

    printf("\nEnter donor name: ");
    readLine((*donors)[*count].personal.name, 50);

    if (strlen((*donors)[*count].personal.name) == 0 ||
        strchr((*donors)[*count].personal.name, '|') != NULL) {
        printf("Invalid name. Please avoid empty names and |.\n");
        return;
    }

    (*donors)[*count].personal.age =
        readInt("Enter age: ");

    if ((*donors)[*count].personal.age <= 0 ||
        (*donors)[*count].personal.age > 120) {
        printf("Invalid age.\n");
        return;
    }

    printf("Enter blood group: ");
    readLine((*donors)[*count].bloodGroup, 10);

    printf("Enter phone number: ");
    readLine((*donors)[*count].contact.phone, 20);

    printf("\nAvailable organs:\n");
    printf("1. Heart\n");
    printf("2. Kidney\n");
    printf("3. Liver\n");
    printf("4. Lungs\n");
    printf("5. Eyes\n");

    int choice = readInt("Select organ: ");

    if (choice < 1 || choice > 5) {
        printf("Invalid organ selection.\n");
        return;
    }

    (*donors)[*count].organ = (Organ)choice;

    (*count)++;

    printf("\nDonor added successfully.\n");
}

/* Module 2: Loops and arrays */

void displayDonors(Donor *donors, int count)
{
    int i;

    if (count == 0) {
        printf("\nNo donor records found.\n");
        return;
    }

    printf("\n========== DONOR RECORDS ==========\n");

    for (i = 0; i < count; i++) {
        printf("\nDonor %d\n", i + 1);
        printf("Name: %s\n", donors[i].personal.name);
        printf("Age: %d\n", donors[i].personal.age);
        printf("Blood Group: %s\n", donors[i].bloodGroup);
        printf("Phone: %s\n", donors[i].contact.phone);
        printf("Organ: %s\n", organName(donors[i].organ));
    }
}

/* Module 2: String handling and searching */

void searchDonor(Donor *donors, int count)
{
    char searchName[50];
    int i, found = 0;

    printf("\nEnter donor name to search: ");
    readLine(searchName, 50);

    for (i = 0; i < count; i++) {
        if (strcmp(donors[i].personal.name, searchName) == 0) {
            printf("\nDonor found!\n");
            printf("Name: %s\n", donors[i].personal.name);
            printf("Age: %d\n", donors[i].personal.age);
            printf("Blood Group: %s\n", donors[i].bloodGroup);
            printf("Organ: %s\n", organName(donors[i].organ));

            found = 1;
            break;
        }
    }

    if (found == 0) {
        printf("Donor not found.\n");
    }
}

/* Module 3: Pointer-based update */

void updateDonor(Donor *donors, int count)
{
    char searchName[50];
    int i, found = 0;

    printf("\nEnter donor name to update: ");
    readLine(searchName, 50);

    for (i = 0; i < count; i++) {
        if (strcmp(donors[i].personal.name, searchName) == 0) {
            printf("Enter new phone number: ");
            readLine(donors[i].contact.phone, 20);

            printf("Donor record updated successfully.\n");
            found = 1;
            break;
        }
    }

    if (found == 0) {
        printf("Donor not found.\n");
    }
}

/* Delete donor record */

void deleteDonor(Donor **donors, int *count)
{
    char searchName[50];
    int i, j, found = 0;

    printf("\nEnter donor name to delete: ");
    readLine(searchName, 50);

    for (i = 0; i < *count; i++) {
        if (strcmp((*donors)[i].personal.name, searchName) == 0) {

            for (j = i; j < *count - 1; j++) {
                (*donors)[j] = (*donors)[j + 1];
            }

            (*count)--;

            if (*count == 0) {
                free(*donors);
                *donors = NULL;
            } else {
                Donor *temp = (Donor *)realloc(
                    *donors, *count * sizeof(Donor)
                );

                if (temp != NULL) {
                    *donors = temp;
                }
            }

            printf("Donor record deleted successfully.\n");
            found = 1;
            break;
        }
    }

    if (found == 0) {
        printf("Donor not found.\n");
    }
}

/* Module 3: Recursion */

int countAdults(Donor *donors, int count, int index)
{
    if (index == count) {
        return 0;
    }

    if (donors[index].personal.age >= 18) {
        return 1 + countAdults(donors, count, index + 1);
    }

    return countAdults(donors, count, index + 1);
}

/* Module 5: File handling */

void saveToFile(Donor *donors, int count)
{
    FILE *fp;
    int i;

    fp = fopen("donors.txt", "w");

    if (fp == NULL) {
        printf("Unable to save donor records.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        fprintf(fp, "%s|%d|%s|%s|%d\n",
                donors[i].personal.name,
                donors[i].personal.age,
                donors[i].bloodGroup,
                donors[i].contact.phone,
                donors[i].organ);
    }

    fclose(fp);
}

/* Module 5: Load records from file */

void loadFromFile(Donor **donors, int *count)
{
    FILE *fp;
    Donor tempDonor;
    Donor *newList;

    fp = fopen("donors.txt", "r");

    if (fp == NULL) {
        return;
    }

    while (fscanf(fp, "%49[^|]|%d|%9[^|]|%19[^|]|%d\n",
                  tempDonor.personal.name,
                  &tempDonor.personal.age,
                  tempDonor.bloodGroup,
                  tempDonor.contact.phone,
                  (int *)&tempDonor.organ) == 5) {

        newList = (Donor *)realloc(
            *donors, (*count + 1) * sizeof(Donor)
        );

        if (newList == NULL) {
            printf("Unable to load more records.\n");
            break;
        }

        *donors = newList;
        (*donors)[*count] = tempDonor;
        (*count)++;
    }

    fclose(fp);
}

/* Module 5: Release allocated memory */

void freeMemory(Donor *donors)
{
    free(donors);
}

/* Main function */

int main()
{
    Donor *donors = NULL;
    int count = 0;
    int choice;

    loadFromFile(&donors, &count);

    printf("====================================\n");
    printf("   ORGAN DONATION REGISTRATION SYSTEM\n");
    printf("====================================\n");

    do {
        printf("\n========== MAIN MENU ==========\n");
        printf("1. Add Donor\n");
        printf("2. Display Donors\n");
        printf("3. Search Donor\n");
        printf("4. Update Donor Phone Number\n");
        printf("5. Delete Donor\n");
        printf("6. Count Adult Donors\n");
        printf("7. Save and Exit\n");

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:
                addDonor(&donors, &count);
                saveToFile(donors, count);
                break;

            case 2:
                displayDonors(donors, count);
                break;

            case 3:
                searchDonor(donors, count);
                break;

            case 4:
                updateDonor(donors, count);
                saveToFile(donors, count);
                break;

            case 5:
                deleteDonor(&donors, &count);
                saveToFile(donors, count);
                break;

            case 6:
                printf("Number of adult records: %d\n",
                       countAdults(donors, count, 0));
                break;


            case 7:
                saveToFile(donors, count);
                printf("Records saved successfully.\n");
                printf("Exiting program.\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }

    } while (choice != 7);

    freeMemory(donors);

    return 0;
}

