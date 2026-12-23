#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_HABITS 25
#define NAME_LENGTH 35
#define DAYS_PER_WEEK 7

/* Required arrays from the problem statement */
char habitNames[MAX_HABITS][NAME_LENGTH];
int habitDays[MAX_HABITS][DAYS_PER_WEEK];
int habitCount = 0;

const char *dayNames[DAYS_PER_WEEK] = {
    "Monday", "Tuesday", "Wednesday", "Thursday",
    "Friday", "Saturday", "Sunday"
};

/* Read a complete line and remove its trailing newline. */
void readLine(char text[], int size)
{
    if (fgets(text, size, stdin) != NULL) {
        text[strcspn(text, "\n")] = '\0';
    } else {
        text[0] = '\0';
    }
}

/* Read an integer safely. The function repeats until valid input is given. */
int readInteger(const char *prompt, int minValue, int maxValue)
{
    char line[100];
    char *endPointer;
    long value;

    while (1) {
        printf("%s", prompt);
        readLine(line, sizeof(line));

        value = strtol(line, &endPointer, 10);

        while (isspace((unsigned char)*endPointer)) {
            endPointer++;
        }

        if (line[0] != '\0' && *endPointer == '\0' &&
            value >= minValue && value <= maxValue) {
            return (int)value;
        }

        printf("Invalid input. Enter a number from %d to %d.\n",
               minValue, maxValue);
    }
}

void addHabit(void)
{
    char name[100];

    if (habitCount >= MAX_HABITS) {
        printf("\nYou cannot add more than %d habits.\n", MAX_HABITS);
        return;
    }

    while (1) {
        printf("\nEnter habit name (maximum %d characters): ",
               NAME_LENGTH - 1);
        readLine(name, sizeof(name));

        if (strlen(name) == 0) {
            printf("Habit name cannot be empty.\n");
        } else if (strlen(name) >= NAME_LENGTH) {
            printf("Name is too long. Please enter at most %d characters.\n",
                   NAME_LENGTH - 1);
        } else {
            break;
        }
    }

    strcpy(habitNames[habitCount], name);

    printf("\nEnter completion for each day (1 = Done, 0 = Missed).\n");
    for (int day = 0; day < DAYS_PER_WEEK; day++) {
        char prompt[100];
        snprintf(prompt, sizeof(prompt), "%s (0 or 1): ", dayNames[day]);
        habitDays[habitCount][day] = readInteger(prompt, 0, 1);
    }

    habitCount++;
    printf("\nHabit added successfully.\n");
}

void displayHabits(void)
{
    if (habitCount == 0) {
        printf("\nNo habits have been added yet.\n");
        return;
    }

    printf("\n---------------- HABIT LIST ----------------\n");
    for (int i = 0; i < habitCount; i++) {
        printf("%d. %s\n", i + 1, habitNames[i]);
    }
}

void updateHabitDay(void)
{
    int habitNumber, dayNumber, completion;

    if (habitCount == 0) {
        printf("\nNo habits available. Add a habit first.\n");
        return;
    }

    displayHabits();
    habitNumber = readInteger("\nSelect habit number: ", 1, habitCount);
    dayNumber = readInteger("Select day (0 = Monday, 6 = Sunday): ", 0, 6);
    completion = readInteger("Enter completion (1 = Done, 0 = Missed): ", 0, 1);

    habitDays[habitNumber - 1][dayNumber] = completion;

    printf("\nUpdated %s for %s: %s.\n",
           habitNames[habitNumber - 1],
           dayNames[dayNumber],
           completion == 1 ? "Done" : "Missed");
}

void displayWeeklyReport(void)
{
    int mostConsistentIndex = -1;
    int highestCompletedDays = -1;

    if (habitCount == 0) {
        printf("\nNo habits available. Add a habit first.\n");
        return;
    }

    printf("\n================ WEEKLY HABIT REPORT ================\n");
    printf("%-4s %-25s %-12s %-12s %s\n",
           "No.", "Habit", "Days Done", "Percentage", "Target");

    for (int i = 0; i < habitCount; i++) {
        int daysDone = 0;
        float percentage;

        for (int day = 0; day < DAYS_PER_WEEK; day++) {
            daysDone += habitDays[i][day];
        }

        percentage = (daysDone / 7.0f) * 100.0f;

        printf("%-4d %-25s %d/7          %6.2f%%      ",
               i + 1, habitNames[i], daysDone, percentage);

        if (daysDone >= 5) {
            printf("Achieved (>= 5 days)\n");
        } else {
            printf("Not achieved\n");
        }

        if (daysDone > highestCompletedDays) {
            highestCompletedDays = daysDone;
            mostConsistentIndex = i;
        }
    }

    printf("\nMost consistent habit: %s (%d out of 7 days).\n",
           habitNames[mostConsistentIndex], highestCompletedDays);
}

int main(void)
{
    int choice;

    printf("=====================================\n");
    printf("       WEEKLY HABIT TRACKER\n");
    printf("=====================================\n");

    do {
        printf("\n--------------- MENU ---------------\n");
        printf("1. Add a habit and enter 7-day status\n");
        printf("2. Update a habit's completion for a day\n");
        printf("3. Display weekly totals and percentages\n");
        printf("4. Display habit names\n");
        printf("0. Exit\n");

        choice = readInteger("Enter your choice: ", 0, 4);

        switch (choice) {
            case 1:
                addHabit();
                break;
            case 2:
                updateHabitDay();
                break;
            case 3:
                displayWeeklyReport();
                break;
            case 4:
                displayHabits();
                break;
            case 0:
                printf("\nThank you for using the Weekly Habit Tracker!\n");
                break;
        }
    } while (choice != 0);

    return 0;
}
