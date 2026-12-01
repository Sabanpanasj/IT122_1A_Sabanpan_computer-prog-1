/*
 * Event Guest List
 * Data    : guest name, table no., RSVP (Y/N)
 * Storage : arrays only (parallel arrays), single file
 * Features: add, display, update, delete, search, sort,
 *           count confirmed guests per table
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_GUESTS 100
#define NAME_LEN   50
#define MAX_TABLES 20

/* Parallel arrays: index i belongs to the same guest in all three */
/* Sample data: 8 guests already stored (the rest of each array is empty) */
char names[MAX_GUESTS][NAME_LEN] = {
    "Maria Santos", "Juan Dela Cruz", "Ana Reyes", "Pedro Garcia",
    "Luz Fernandez", "Carlo Mendoza", "Bea Villanueva", "Miguel Torres"
};
int  tableNo[MAX_GUESTS] = {1, 1, 2, 2, 3, 3, 4, 4};
char rsvp[MAX_GUESTS]    = {'Y', 'Y', 'N', 'Y', 'Y', 'N', 'Y', 'Y'};  /* 'Y' or 'N' */
int  guestCount = 8;            /* number of guests currently stored */


 /* ---------- helper functions ---------- */
 

/* Copies src to dest in lowercase (used for case-insensitive work) */
int toLowerStr(char src[], char dest[]) {
    int i;
    for (i = 0; src[i] != '\0'; i++) {
        dest[i] = tolower(src[i]);
    }
    dest[i] = '\0';
    return i;
}

int readName(char dest[]) {
    printf("Guest name: ");
    scanf(" %49[^\n]", dest);
    return 1;
}

int readTable() {
    int t;
    do {
        printf("Table no. (1-%d): ", MAX_TABLES);
        scanf("%d", &t);
    } while (t < 1 || t > MAX_TABLES);
    return t;
}

char readRsvp() {
    char r;
    do {
        printf("RSVP (Y/N): ");
        scanf(" %c", &r);
        r = toupper(r);
    } while (r != 'Y' && r != 'N');
    return r;
}

int printRow(int i) {
    printf("%-5d %-25s %-8d %-5c\n", i + 1, names[i], tableNo[i], rsvp[i]);
    return 1;
}

/* Swaps guest a and guest b in ALL three arrays so they stay paired */
int swapGuests(int a, int b) {
    char tempName[NAME_LEN];
    int  tempTable;
    char tempRsvp;

    strcpy(tempName, names[a]);
    strcpy(names[a], names[b]);
    strcpy(names[b], tempName);

    tempTable = tableNo[a];
    tableNo[a] = tableNo[b];
    tableNo[b] = tempTable;

    tempRsvp = rsvp[a];
    rsvp[a] = rsvp[b];
    rsvp[b] = tempRsvp;

    return 1;
}

/* ---------- main operations ---------- */

/* Add at the end or at a chosen position. Returns 1 if added, 0 if full */
int addGuest() {
    int choice, pos, i;

    if (guestCount >= MAX_GUESTS) {
        printf("Guest list is full!\n");
        return 0;
    }

    printf("1. Add at the end\n");
    printf("2. Add at a chosen position\n");
    printf("Choice: ");
    scanf("%d", &choice);

    pos = guestCount;                       /* default: the end */
    if (choice == 2) {
        do {
            printf("Position (1-%d): ", guestCount + 1);
            scanf("%d", &pos);
        } while (pos < 1 || pos > guestCount + 1);
        pos = pos - 1;                      /* convert to array index */

        /* shift guests to the right to make room */
        for (i = guestCount; i > pos; i--) {
            strcpy(names[i], names[i - 1]);
            tableNo[i] = tableNo[i - 1];
            rsvp[i]    = rsvp[i - 1];
        }
    }

    readName(names[pos]);
    tableNo[pos] = readTable();
    rsvp[pos]    = readRsvp();

    guestCount++;
    printf("Guest added!\n");
    return 1;
}

/* Returns the number of guests displayed */
int displayGuests() {
    int i;

    if (guestCount == 0) {
        printf("No guests yet.\n");
        return 0;
    }

    printf("\n%-5s %-25s %-8s %-5s\n", "No.", "Name", "Table", "RSVP");
    printf("------------------------------------------\n");
    for (i = 0; i < guestCount; i++) {
        printRow(i);
    }
    return guestCount;
}

/* Update one field of an existing guest. Returns 1 if updated, 0 if not */
int updateGuest() {
    int num, field;

    if (guestCount == 0) {
        printf("No guests to update.\n");
        return 0;
    }

    displayGuests();
    printf("Guest no. to update: ");
    scanf("%d", &num);
    if (num < 1 || num > guestCount) {
        printf("Invalid guest number.\n");
        return 0;
    }
    num = num - 1;

    printf("1. Name\n2. Table no.\n3. RSVP\n");
    printf("Field to update: ");
    scanf("%d", &field);

    if (field == 1) {
        readName(names[num]);
    } else if (field == 2) {
        tableNo[num] = readTable();
    } else if (field == 3) {
        rsvp[num] = readRsvp();
    } else {
        printf("Invalid field.\n");
        return 0;
    }

    printf("Guest updated!\n");
    return 1;
}

/* Delete a guest and shift the rest to the left. Returns 1 if deleted */
int deleteGuest() {
    int num, i;

    if (guestCount == 0) {
        printf("No guests to delete.\n");
        return 0;
    }

    displayGuests();
    printf("Guest no. to delete: ");
    scanf("%d", &num);
    if (num < 1 || num > guestCount) {
        printf("Invalid guest number.\n");
        return 0;
    }
    num = num - 1;

    for (i = num; i < guestCount - 1; i++) {
        strcpy(names[i], names[i + 1]);
        tableNo[i] = tableNo[i + 1];
        rsvp[i]    = rsvp[i + 1];
    }
    guestCount--;

    printf("Guest deleted!\n");
    return 1;
}

/* Search by name: case-insensitive, partial match. Returns matches found */
int searchGuest() {
    char keyword[NAME_LEN], lowKey[NAME_LEN], lowName[NAME_LEN];
    int i, found = 0;

    printf("Search name: ");
    scanf(" %49[^\n]", keyword);
    toLowerStr(keyword, lowKey);

    for (i = 0; i < guestCount; i++) {
        toLowerStr(names[i], lowName);
        if (strstr(lowName, lowKey) != NULL) {
            if (found == 0) {
                printf("\n%-5s %-25s %-8s %-5s\n", "No.", "Name", "Table", "RSVP");
                printf("------------------------------------------\n");
            }
            printRow(i);
            found++;
        }
    }

    if (found == 0) {
        printf("No match found.\n");
    }
    return found;
}

/* Sort by name A-Z (bubble sort, ignores upper/lowercase) */
int sortByName() {
    char lowA[NAME_LEN], lowB[NAME_LEN];
    int i, j;

    for (i = 0; i < guestCount - 1; i++) {
        for (j = 0; j < guestCount - 1 - i; j++) {
            toLowerStr(names[j], lowA);
            toLowerStr(names[j + 1], lowB);
            if (strcmp(lowA, lowB) > 0) {
                swapGuests(j, j + 1);
            }
        }
    }
    printf("Sorted by name (A-Z).\n");
    return 1;
}

/* Sort by table number, smallest first (bubble sort) */
int sortByTable() {
    int i, j;

    for (i = 0; i < guestCount - 1; i++) {
        for (j = 0; j < guestCount - 1 - i; j++) {
            if (tableNo[j] > tableNo[j + 1]) {
                swapGuests(j, j + 1);
            }
        }
    }
    printf("Sorted by table no.\n");
    return 1;
}

/* Count confirmed (RSVP = Y) guests per table. Returns total confirmed */
int countConfirmedPerTable() {
    int confirmed[MAX_TABLES + 1] = {0};   /* index = table number */
    int i, t, total = 0;

    for (i = 0; i < guestCount; i++) {
        if (rsvp[i] == 'Y') {
            confirmed[tableNo[i]]++;
            total++;
        }
    }

    printf("\nConfirmed guests per table\n");
    printf("--------------------------\n");
    for (t = 1; t <= MAX_TABLES; t++) {
        printf("Table %-2d : %d\n", t, confirmed[t]);
    }
    printf("Total confirmed: %d\n", total);
    return total;
}

int main() {
    int choice;

    do {
        printf("\n===== EVENT GUEST LIST =====\n");
        printf("1. Add guest\n");
        printf("2. Display all guests\n");
        printf("3. Update a guest\n");
        printf("4. Delete a guest\n");
        printf("5. Search guest by name\n");
        printf("6. Sort by name (A-Z)\n");
        printf("7. Sort by table no.\n");
        printf("8. Count confirmed guests per table\n");
        printf("9. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addGuest();               break;
            case 2: displayGuests();          break;
            case 3: updateGuest();            break;
            case 4: deleteGuest();            break;
            case 5: searchGuest();            break;
            case 6: sortByName();             break;
            case 7: sortByTable();            break;
            case 8: countConfirmedPerTable(); break;
            case 9: printf("Goodbye!\n");     break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 9);

    return 0;
}
