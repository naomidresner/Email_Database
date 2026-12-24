#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Defining limiting values
#define MAX_DATABASE 10*1024*1024
#define MAX_EMAILS 1000
#define MAX_LINE 512

//Function declarations
int check_args(int argc, char *argv[]);
void print_menu();
void get_from(int email_id);
int get_lines(int email_id);
void get_subject(int email_id);
void get_subject_str(int email_id, char *subject, int subject_size);
void military_time_conversion(int mil_hour, int minute);
void date_conversion(char *month, int day, int year);
void get_date(int email_id);
void get_message(int email_id);

//Global variables
char email_database[MAX_DATABASE];
int file_size;
int email_count = 0;
char str[MAX_LINE];
char sender[MAX_EMAILS][MAX_LINE];

//Function to check command line arguements
int check_args(int argc, char *argv[]) {
    //Checks that there are exactly 2 command line arguments
    if (argc != 2) {
        fprintf(stderr, "ERROR:  wrong number of arguments.  Usage:  %s <database file>\n", argv[0]);
        return 0;
    }
    //Checks that the inputted database is accepted
    if (strcmp(argv[1], "database-small.txt") != 0 && strcmp(argv[1], "database-large.txt") != 0) {
        printf("Invalid database file %s", argv[1]);
        return 0;
    }
    return 1;
}

//Function to print menu
void print_menu() {
    printf("Choose an option:\n"
           "1.  Print summary lines\n"
           "2.  Print email message\n"
           "3.  Search key word\n"
           "4.  Exit\n"
           "Enter option:  ");
}

//Function that finds the sender's email with the given email ID-
void get_from(int email_id) {
    char *start = email_database; //Set pointer at the beginning of the email_database
    int current_email = 0; //Counter to keep track of emails
    while (current_email < email_id && *start != '\0') {
        if (*start == 12) {
            current_email++; //Increment current email
        } start++; //Move to next character
    }
    if (*start == '\0') { //If no email is found
        printf("Email not found.\n");
    }
    char *end = strchr(start, 12); //Find end of email
    if (end == NULL) { //If not found set to end of string
        end = start + strlen(start);
    }
    char *from = strstr(start, "From:"); //Find "From:" in email
    from += 5; //Move pointer past "From:"
    while (from < end && *from == ' ') { //Ignore spaces
        from++;
    }
    char *end_line = strchr(from, '\n'); //Find end of the "From" line
    if (end_line == NULL || end_line > end) { //If the end of line is not found of past the email
        end_line = end; //Set end_line to end of email
    }
    char *left_bracket = strchr(from, '<'); //Find the left bracket <
    char *right_bracket = strchr(from, '>'); //Find the right bracket >
    //If the brackets exist and are within the bounds of the line
    if ((left_bracket && right_bracket) && (left_bracket < end_line) && (right_bracket < end_line)) {
        for (char *p = left_bracket + 1; p < right_bracket; p++) {
            putchar(*p); //Get characters in <>
        }
    } else {
        while (from < end_line && *from != '\n') {
            putchar(*from); //Get full line if no <>
            from++;
        }
    }
}

//Function to count the number of lines of message
int get_lines(int email_id) {
    char *start = email_database; //Set pointer at the beginning of the email_database
    int current_email = 0; //Counter to keep track of emails
    while (current_email < email_id && *start != '\0') {
        if (*start == 12) {
            current_email++; //Increment current email
        } start++; //Move to next character
    }
    if (*start == '\0') { //If no email is found
        printf("Email not found.\n");
    }
    char *end = strchr(start, 12); //Find end of email
    if (end == NULL) { //If not found set to end of string
        end = start + strlen(start);
    }
    char *lines = strstr(start, "Message:"); //Find "Message:" in email
    lines += 8; //Move pointer past "Message :"
    if (*lines == '\n') { //Skip newline
        lines++;
    }
    int line_count = 0; //Line counter
    for (char *p = lines; p < end; p++) {
        if (*p == '\n') { //If a newline character is found line counter is incremented
            line_count++;
        }
    }
    return line_count; //Return number of lines
}

void get_subject(int email_id) {
    char *start = email_database; //Pointer to start of database
    int current_email = 0;
    while (current_email < email_id && *start != '\0') {
        if (*start == 12) {
            current_email++; //Count emails to find the inputted email_ID
        } start++;
    }
    if (*start == '\0') { //Email not found
        printf("Email not found.\n");
    }
    char *end = strchr(start, 12); //Find end of email
    if (end == NULL) { //Last email
        end = start + strlen(start);
    }
    char *subject = strstr(start, "Subject:"); //Find line containing "Subject:"
    subject += 8; //Skip over "Subject:"
    while (subject < end && *subject == ' ') { //Skip over spaces
        subject++;
    }
    while (subject < end && *subject != '\n') {
        putchar(*subject); //Get subject line
        subject++;
    }
}

//Function that gets subject line as a string
void get_subject_str(int email_id, char *subject_str, int subject_size) {
    char *start = email_database;
    int current_email = 0;
    while (current_email < email_id && *start != '\0') {
        if (*start == 12) {
            current_email++;
        } start++;
    }
    if (*start == '\0') {
        printf("Email not found.\n");
    }
    char *end = strchr(start, 12);
    if (end == NULL) {
        end = start + strlen(start);
    }
    //Everything above is the same as past three functions
    char *subject = strstr(start, "Subject:"); //Locate Subject
    subject += 8; //Ignore "Subject:"
    while (subject < end && *subject == ' ') { //Ignore spaces
        subject++;
    }
    int i = 0;
    while (subject < end && *subject != '\n' && i <subject_size - 1) {
        subject_str[i++] = *subject++; //Copy subject into a string
    }
    subject_str[i] = '\0'; //Null terminate string
}

//Function to converter military time to am pm
void military_time_conversion(int mil_hour, int minute) {
    char am_pm[3];
    int hour = mil_hour;
    if (mil_hour > 12) { //If the hour is above 12 it will be a pm time
        hour = mil_hour -12;
        strcpy(am_pm, "pm");
    } else if (mil_hour == 0) { //If the hour is 0 it will be 12am
        hour = 12;
        strcpy(am_pm, "am");
    } else if (mil_hour == 12) { //If the hours is 12 it will be 12pm
        hour = 12;
        strcpy(am_pm, "pm");
    } else {
        strcpy(am_pm, "am"); //Else am
    }
    printf("%d:%02d%s", hour, minute, am_pm); //Print
}

//Function to convert month to number
void date_conversion(char *month, int day, int year) {
    int month_to_num = 0;
    if (strcmp(month, "Jan") == 0) {
        month_to_num = 1;
    } else if (strcmp(month, "Feb") == 0) {
        month_to_num = 2;
    } else if (strcmp(month, "Mar") == 0) {
        month_to_num = 3;
    } else if (strcmp(month, "Apr") == 0) {
        month_to_num = 4;
    } else if (strcmp(month, "May") == 0) {
        month_to_num = 5;
    } else if (strcmp(month, "Jun") == 0) {
        month_to_num = 6;
    } else if (strcmp(month, "Jul") == 0) {
        month_to_num = 7;
    } else if (strcmp(month, "Aug") == 0) {
        month_to_num = 8;
    } else if (strcmp(month, "Sep") == 0) {
        month_to_num = 9;
    } else if (strcmp(month, "Oct") == 0) {
        month_to_num = 10;
    } else if (strcmp(month, "Nov") == 0) {
        month_to_num = 11;
    } else if (strcmp(month, "Dec") == 0) {
        month_to_num = 12;
    }
    year = year % 100; //Get the last two digit of year
    printf("%02d-%02d-%02d ", month_to_num, day, year); //Print
}

//Function to get the date and time
void get_date(int email_id) {
    char *start = email_database;
    int current_email = 0;
    while (current_email < email_id && *start != '\0') {
        if (*start == 12) {
            current_email++;
        } start++;
    }
    if (*start == '\0') {
        printf("Email not found.\n");
    }
    char *end = strchr(start, 12);
    if (end == NULL) {
        end = start + strlen(start);
    }
    //^^Same as get_from() get_lines() get_subject() get_subject_str()^^
    char *date = strstr(start, "Date:"); //Find "Date:" line
    date += 5; //Pass "Date:"
    while (date < end && *date == ' ') { //Skip spaces
        date++;
    }
    int day, year, hour, minute;
    char month[4];
    sscanf(date, "%d %3s %d %d:%d", &day, month, &year, &hour, &minute); //Find date and time
    date_conversion(month, day, year); //Convert date
    military_time_conversion(hour, minute); //Convert time
}

//Function to get email message
void get_message(int email_id) {
    char *start = email_database;
    int current_email = 0;
    while (current_email < email_id && *start != '\0') {
        if (*start == 12) {
            current_email++;
        } start++;
    }
    if (*start == '\0') {
        printf("Email not found.\n");
    }
    char *end = strchr(start, 12);
    if (end == NULL) {
        end = start + strlen(start);
    }
    //^^Same as get_from() get_lines() get_subject() get_subject_str() get_date()^^
    char *message = strstr(start, "Message:"); //Find "Message:"
    if (*message == '\n') { //"Message: is followed by a /n"
        message++;
    }
    while (message < end) {
        putchar(*message); //Get entire message
        message++;
    }
}

//Function to find a specific word
int get_keyword(int email_id, char *keyword) {
    char *start = email_database;
    int current_email = 0;
    while (current_email < email_id && *start != '\0') {
        if (*start == 12) {
            current_email++;
        } start++;
    }
    if (*start == '\0') {
        printf("Email not found.\n");
    }
    char *end = strchr(start, 12);
    if (end == NULL) {
        end = start + strlen(start);
    }
    char *message = strstr(start, "Message:");
    if (*message == '\n') {
        message++;
    }
    //^^Same as get_from() get_lines() get_subject() get_subject_str() get_date() get_message()^^
    char line[MAX_LINE]; //Buffer for each line
    char *p = message;
    int checker = 0; //Checker if a word is found
    while (*p != '\0' && p < end) { //Iterate line by line
        char *next = strchr(p, '\n'); //Fine new line
        if (next == NULL || next > end) { //Stop at end of email
            next = end;
        }
        int length = next - p;
        if (length >= MAX_LINE) { //Prevent overflow
            length = MAX_LINE - 1;
        }
        strncpy(line, p, length); //Copy line
        line[length] = '\0'; //Null terminate
        //Print subject line
        if (strstr(line, keyword) != NULL) {
            if (checker == 0) {
                char subject[26];
                int lines = get_lines(email_id);
                get_subject_str(email_id, subject, sizeof(subject));
                printf("%d.  ", email_id);
                get_date(email_id);
                printf(" ");
                get_from(email_id);
                printf(" [%d] %s\n", lines, subject);
                checker = 1;
            }
            printf("%s\n", line); //Print line
        }
        p = next + 1; //Next line
    }
    if (checker == 1) { //If word is found
        return 1;
    } else {
        return 0;
    }
}

int main(int argc, char *argv[]) {
    //Verify check_args() to continue
    if (check_args(argc, argv) == 0) {
       exit(0);
    }
    FILE *file;
    file = fopen(argv[1], "r"); //Open and read file
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }
    int index = 0; //Index for reading characters
    int c; //Temp value
    while ((c = getc(file)) != EOF) {
        email_database[index++] = c; //Store character in email_database
    }
    email_database[index] = '\0';
    file_size = index; //Save file
    fclose(file); //Close file

    for (int i = 0; i < file_size; i++) {
        if (email_database[i] == 12) {
            email_count++; //Count the amount of emails
        }
    }
    printf("Email database file contains %d emails\n", email_count); //Print email count
     while (1) { //Infinite loop for menu interaction
         int choice; //User choice
         int email_choice; //Email ID
         print_menu(); //Print menu
         scanf("%d", &choice);
         if (choice < 1 || choice > 4) { //If choice is not 1-4 invalid
             printf("Invalid command.  Try again.\n");
         }
         if (choice == 1) { //If choice 1 print all subject lines
             char subject[26];
             for (int i = 1; i <= email_count; i++) {
                 printf("%d.  ", i);
                 get_date(i);
                 printf(" ");
                 get_from(i);
                 int lines = get_lines(i);
                 get_subject_str(i, subject, sizeof(subject));
                 printf(" [%d] %s\n", lines, subject);
             }
         }
         if (choice == 2) { //Print email message
             while (1) { //Loop until valid email ID entered
                 printf("Enter email ID:  ");
                 scanf("%d", &email_choice);
                 if (email_choice < 1 || email_choice > email_count) { //Validate email ID
                     printf("ERROR:  invalid email ID.  Try again.\n");
                     continue;
                 } else {
                     printf("\nFrom:  "); get_from(email_choice);
                     printf("\nSubject:  "); get_subject(email_choice);
                     printf("\nDate:  "); get_date(email_choice);
                     printf("\n");
                     get_message(email_choice); //Print message
                     break;
                 }
             }
         }
         if (choice == 3) { //Allow user to search for a word
             char keyword[100]; //Buffer for key word
             int found_word = 0; //Check if there's a word
             printf("Enter a word:  ");
             scanf("%s", keyword);
             for (int i = 1; i <= email_count; i++) { //Look through all emails
                 if (get_keyword(i, keyword) == 1) { //Check if key word is found
                     found_word = 1;
                 }
             }
             if (found_word != 1) { //If key word is not found
                 printf("Key word not found.\n");
             }
         }
         if (choice == 4) { //Choice 4 exits the program
             exit(0);
         }
     }
}