#include <stdio.h> 
#include <stdlib.h> 
#include <string.h> 
#include <ctype.h> 
 
#define NAME_SIZE 50 
#define FILE_NAME "student.txt" 
 
typedef struct Student 
{ 
    int roll; 
    char name[NAME_SIZE]; 
    float percentage; 
    struct Student *next; 
} Student; 
 
Student *head = NULL; 
int nextRoll = 101; 
 
// Read one line from the keyboard  
void readText(char text[], int size) 
{ 
    fgets(text, size, stdin); 
    text[strcspn(text, "\n")] = '\0'; 
} 
 
//Read a menu choice and convert it to uppercase 
char getChoice(void) 
{ 
    char choice; 
    scanf(" %c", &choice); 
    while (getchar() != '\n'); 
    return (char)toupper((unsigned char)choice); 
} 
 
//Read and check a percentage  
float getPercentage(void) 
{ 
    float value; 
 
    while (1) 
    { 
        printf("Enter percentage (0 to 100): "); 
 
        if (scanf("%f", &value) == 1) 
        { 
            while (getchar() != '\n'); 
            if (value >= 0 && value <= 100) 
                return value; 
        } 
        else 
        { 
            while (getchar() != '\n'); 
        } 
 
        printf("Please enter a valid percentage.\n"); 
    } 
} 
//Compare two names without checking capital or small letters  
int sameName(char first[], char second[]) 
{ 
    int i = 0; 
    while (first[i] != '\0' && second[i] != '\0') 
    { 
        if (tolower((unsigned char)first[i]) != 
            tolower((unsigned char)second[i])) 
            return 0; 
        i++; 
    } 
    return first[i] == '\0' && second[i] == '\0'; 
} 
//Add a new node at the end of the list  
void appendStudent(int roll, char name[], float percentage) 
{ 
    Student *newNode, *temp; 
    newNode = (Student *)malloc(sizeof(Student)); 
    if (newNode == NULL) 
    { 
        printf("Memory allocation failed.\n"); 
        return; 
    } 
    newNode->roll = roll; 
    strcpy(newNode->name, name); 
    newNode->percentage = percentage; 
    newNode->next = NULL; 
    if (head == NULL) 
    { 
        head = newNode; 
    } 
    else 
    { 
        temp = head; 
        while (temp->next != NULL) 
            temp = temp->next; 
        temp->next = newNode; 
    } 
} 
//Add student details 
void addStudent(void) 
{ 
    char name[NAME_SIZE]; 
    float percentage; 
    printf("Generated Roll Number: %d\n", nextRoll); 
    printf("Enter student name (one word): "); 
    readText(name, NAME_SIZE); 
    while (strlen(name) == 0 || strchr(name, ' ') != NULL) 
    { 
        printf("Name cannot be empty or contain spaces.\n"); 
        printf("Enter student name: "); 
        readText(name, NAME_SIZE); 
    } 
    percentage = getPercentage(); 
    appendStudent(nextRoll, name, percentage); 
    nextRoll++; 
    printf("Student record added.\n"); 
} 
//Display the heading of the student table  
void displayHeading(void) 
{ 
    printf("\n-----------------------------------------------\n"); 
    printf("Roll No       Name                 Percentage\n"); 
    printf("-----------------------------------------------\n"); 
} 
//Display one student record  
void displayOne(Student *temp) 
{ 
    printf("%-13d %-20s %.2f%%\n", 
           temp->roll, temp->name, temp->percentage); 
} 
//Display all student records  
void displayStudents(void) 
{ 
    Student *temp = head; 
    int total = 0; 
    if (head == NULL) 
    { 
        printf("No Records Available.\n"); 
        return; 
    } 
    displayHeading(); 
    while (temp != NULL) 
    { 
        displayOne(temp); 
        total++; 
        temp = temp->next; 
    } 
    printf("-----------------------------------------------\n"); 
    printf("Total Records: %d\n", total); 
} 
//Find a student using roll number  
Student *searchRoll(int roll) 
{ 
    Student *temp = head; 
    while (temp != NULL) 
    { 
        if (temp->roll == roll) 
            return temp; 
        temp = temp->next; 
    } 
    return NULL; 
} 
/* Find a student using name */ 
Student *searchName(char name[]) 
{ 
    Student *temp = head; 
    while (temp != NULL) 
    { 
        if (sameName(temp->name, name)) 
            return temp; 
        temp = temp->next; 
    } 
    return NULL; 
} 
/* Delete a student using roll number */ 
void deleteStudent(void) 
{ 
    int roll; 
    char answer; 
    Student *temp = head; 
    Student *previous = NULL; 
    printf("Enter roll number to delete: "); 
    if (scanf("%d", &roll) != 1) 
    { 
        while (getchar() != '\n'); 
        printf("Invalid roll number.\n"); 
        return; 
    } 
    while (getchar() != '\n'); 
    while (temp != NULL && temp->roll != roll) 
    { 
        previous = temp; 
        temp = temp->next; 
    } 
    if (temp == NULL) 
    { 
        printf("Student record not found.\n"); 
        return; 
    } 
    printf("Found: %d %s %.2f%%\n", 
           temp->roll, temp->name, temp->percentage); 
    printf("Delete this record? (Y/N): "); 
    answer = getChoice(); 
 
    if (answer != 'Y') 
    { 
        printf("Deletion cancelled.\n"); 
        return; 
    } 
    if (previous == NULL) 
        head = temp->next; 
    else 
        previous->next = temp->next; 
    free(temp); 
    printf("Record deleted successfully.\n"); 
} 
/* Delete a student using name */ 
void deleteByName(void) 
{ 
    char name[NAME_SIZE], answer; 
    Student *temp = head; 
    Student *previous = NULL; 
    printf("Enter student name to delete: "); 
    readText(name, NAME_SIZE); 
    while (temp != NULL && !sameName(temp->name, name)) 
    { 
        previous = temp; 
        temp = temp->next; 
    } 
    if (temp == NULL) 
    { 
        printf("Student record not found.\n"); 
        return; 
    } 
    printf("Found: %d %s %.2f%%\n", 
           temp->roll, temp->name, temp->percentage); 
    printf("Delete this record? (Y/N): "); 
    answer = getChoice(); 
    if (answer != 'Y') 
    { 
        printf("Deletion cancelled.\n"); 
        return; 
    } 
    if (previous == NULL) 
        head = temp->next; 
    else 
        previous->next = temp->next; 
    free(temp); 
    printf("Record deleted successfully.\n"); 
} 
/* Modify student name or percentage */ 
void modifyStudent(void) 
{ 
    int roll; 
    char choice, name[NAME_SIZE], answer; 
    Student *temp = NULL; 
    printf("[R] Search by roll number\n"); 
    printf("[N] Search by name\n"); 
    printf("[B] Back\n"); 
    printf("Enter choice: "); 
    choice = getChoice(); 
 
    if (choice == 'R') 
    { 
        printf("Enter roll number: "); 
        if (scanf("%d", &roll) != 1) 
        { 
            while (getchar() != '\n'); 
            printf("Invalid roll number.\n"); 
            return; 
        } 
        while (getchar() != '\n'); 
        temp = searchRoll(roll); 
    } 
    else if (choice == 'N') 
    { 
        printf("Enter student name: "); 
        readText(name, NAME_SIZE); 
        temp = searchName(name); 
    } 
    else 
        return; 
    if (temp == NULL) 
    { 
        printf("Student record not found.\n"); 
        return; 
    } 
    printf("Current details: %d %s %.2f%%\n", 
           temp->roll, temp->name, temp->percentage); 
    printf("[N] Change name\n"); 
    printf("[P] Change percentage\n"); 
    printf("[B] Back\n"); 
    printf("Enter choice: "); 
    choice = getChoice(); 
    if (choice == 'N') 
    { 
        printf("Enter new name: "); 
        readText(name, NAME_SIZE); 
        if (strlen(name) == 0 || strchr(name, ' ') != NULL) 
        { 
            printf("Invalid name.\n"); 
            return; 
        } 
        printf("Save changes? (Y/N): "); 
        answer = getChoice(); 
 
        if (answer == 'Y') 
        { 
            strcpy(temp->name, name); 
            printf("Name changed successfully.\n"); 
        } 
        else 
            printf("Modification cancelled.\n"); 
    } 
    else if (choice == 'P') 
    { 
        float percentage = getPercentage(); 
        printf("Save changes? (Y/N): "); 
        answer = getChoice(); 
        if (answer == 'Y') 
        { 
            temp->percentage = percentage; 
            printf("Percentage changed successfully.\n"); 
        } 
        else 
            printf("Modification cancelled.\n"); 
    } 
} 
 
/* Count the number of nodes */ 
int countStudents(void) 
{ 
    int count = 0; 
    Student *temp = head; 
    while (temp != NULL) 
    { 
        count++; 
        temp = temp->next; 
    } 
    return count; 
} 
 
/* Compare names without considering capital and small letters */ 
int compareNames(char first[], char second[]) 
{ 
    int i = 0; 
    while (first[i] && second[i]) 
    { 
        int a = tolower((unsigned char)first[i]); 
        int b = tolower((unsigned char)second[i]); 
        if (a != b) 
            return a - b; 
 
        i++; 
    } 
    return tolower((unsigned char)first[i]) - 
           tolower((unsigned char)second[i]); 
} 
//Sort and display records by name or percentage  
void sortStudents(void) 
{ 
    int i, j, total = countStudents(); 
    char choice; 
    Student *temp; 
    Student **list; 
    if (total == 0) 
    { 
        printf("No Records Available.\n"); 
        return; 
    } 
 
    list = (Student **)malloc(total * sizeof(Student *)); 
    if (list == NULL) 
    { 
        printf("Memory allocation failed.\n"); 
        return; 
    } 
    temp = head; 
    for (i = 0; i < total; i++) 
    { 
        list[i] = temp; 
        temp = temp->next; 
    } 
    printf("[N] Sort by name\n"); 
    printf("[P] Sort by percentage\n"); 
    printf("Enter choice: "); 
    choice = getChoice(); 
 
    if (choice != 'N' && choice != 'P') 
    { 
        free(list); 
        return; 
    } 
   //Bubble sort is used to arrange the node addresses 
    for (i = 0; i < total - 1; i++) 
    { 
        for (j = 0; j < total - i - 1; j++) 
        { 
            int swap = 0; 
            if (choice == 'N' && 
                compareNames(list[j]->name, list[j + 1]->name) > 0) 
                swap = 1; 
            if (choice == 'P' && 
                list[j]->percentage < list[j + 1]->percentage) 
                swap = 1; 
            if (swap) 
            { 
                Student *hold = list[j]; 
                list[j] = list[j + 1]; 
                list[j + 1] = hold; 
            } 
        } 
    } 
 
    displayHeading(); 
 
    for (i = 0; i < total; i++) 
        displayOne(list[i]); 
    printf("-----------------------------------------------\n"); 
    printf("Total Records: %d\n", total); 
 
    free(list); 
} 
/* Display the records from last node to first node */ 
void reverseDisplay(void) 
{ 
    int i, total = countStudents(); 
    Student *temp = head; 
    Student **list; 
 
    if (total == 0) 
    { 
        printf("No Records Available.\n"); 
        return; 
    } 
 
    list = (Student **)malloc(total * sizeof(Student *)); 
 
    if (list == NULL) 
    { 
        printf("Memory allocation failed.\n"); 
        return; 
    } 
    for (i = 0; i < total; i++) 
    { 
        list[i] = temp; 
        temp = temp->next; 
    } 
    displayHeading(); 
    for (i = total - 1; i >= 0; i--) 
        displayOne(list[i]); 
    printf("-----------------------------------------------\n"); 
    printf("Total Records: %d\n", total); 
 
    free(list); 
} 
/* Save all student records in a text file */ 
void saveRecords(void) 
{ 
    FILE *fp; 
    Student *temp = head; 
 
    fp = fopen(FILE_NAME, "w"); 
 
    if (fp == NULL) 
    { 
        printf("Unable to open file.\n"); 
        return; 
    } 
    while (temp != NULL) 
    { 
        fprintf(fp, "%d %s %.2f\n", 
                temp->roll, temp->name, temp->percentage); 
        temp = temp->next; 
    } 
    fclose(fp); 
    printf("Records saved successfully.\n"); 
} 
/* Load records when the program starts */ 
void loadRecords(void) 
{ 
    FILE *fp; 
    int roll; 
    char name[NAME_SIZE]; 
    float percentage; 
 
    fp = fopen(FILE_NAME, "r"); 
 
    if (fp == NULL) 
        return; 
    while (fscanf(fp, "%d %49s %f", 
                  &roll, name, &percentage) == 3) 
    { 
        if (percentage >= 0 && percentage <= 100) 
        { 
            appendStudent(roll, name, percentage); 
            if (roll >= nextRoll) 
                nextRoll = roll + 1; 
        } 
    } 
 
    fclose(fp); 
} 
 
/* Free all nodes before closing the program */ 
void deleteAll(void) 
{ 
    Student *temp = head; 
    Student *nextNode; 
 
    while (temp != NULL) 
    { 
        nextNode = temp->next; 
        free(temp); 
        temp = nextNode; 
    } 
 
    head = NULL; 
} 
 
/* Main menu */ 
int main(void) 
{ 
    char choice, exitChoice; 
 
    loadRecords(); 
 
    do 
    { 
        printf("\n========================================\n"); 
        printf("     STUDENT RECORD MANAGEMENT SYSTEM\n"); 
        printf("========================================\n"); 
        printf("[A] Add student\n"); 
        printf("[D] Delete by roll number\n"); 
        printf("[N] Delete by student name\n"); 
        printf("[M] Modify student record\n"); 
        printf("[S] Show all records\n"); 
        printf("[T] Sort records\n"); 
        printf("[R] Reverse display\n"); 
        printf("[V] Save records\n"); 
        printf("[E] Exit\n"); 
        printf("========================================\n"); 
        printf("Enter your choice: "); 
 
        choice = getChoice(); 
 
        switch (choice) 
        { 
            case 'A': 
            { 
                char more; 
 
                do 
                { 
                    addStudent(); 
                    printf("Add another student? (Y/N): "); 
                    more = getChoice(); 
                } 
                while (more == 'Y'); 
 
                break; 
            } 
 
            case 'D': 
                deleteStudent(); 
                break; 
            case 'N': 
                deleteByName(); 
                break; 
            case 'M': 
                modifyStudent(); 
                break; 
            case 'S': 
                displayStudents(); 
                break; 
            case 'T': 
                sortStudents(); 
                break; 
            case 'R': 
                reverseDisplay(); 
                break; 
            case 'V': 
                saveRecords(); 
                break; 
            case 'E': 
                printf("\n[S] Save and exit\n"); 
                printf("[E] Exit without saving\n"); 
                printf("[C] Cancel\n"); 
                printf("Enter choice: "); 
                exitChoice = getChoice(); 
 
                if (exitChoice == 'S') 
                { 
                    saveRecords(); 
                    deleteAll(); 
                    printf("Program closed.\n"); 
                    return 0; 
                } 
                else if (exitChoice == 'E') 
                { 
                    deleteAll(); 
                    printf("Exited without saving.\n"); 
                    return 0; 
                } 
                else 
                    printf("Returning to main menu.\n"); 
 
                break; 
 
            default: 
                printf("Invalid choice.\n"); 
        } 
 
    } while (1); 
 
    return 0; 
} 
 
 
