#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define STATION_COUNT 23
#define CHILD_FARE_PERCENT 50
#define TRAIN_NO "59553"

typedef struct {
    char code[10];
    char name[30];
    char arrival[10];
    char departure[10];
    int fareToBotad;
} Station;

Station stations[STATION_COUNT] = {
    {"GG",   "Gandhigram",     "Source", "07:00", 40},
    {"VTP",  "Vastrapur",      "07:08",  "07:09", 40},
    {"SEJ",  "Sarkhej",        "07:18",  "07:19", 40},
    {"MORA", "Moraiya",        "07:28",  "07:29", 35},
    {"MQA",  "Matoda",         "07:35",  "07:36", 35},
    {"VLA",  "Bavla",          "07:45",  "07:46", 35},
    {"DOK",  "Dholka",         "07:59",  "08:00", 30},
    {"GS",   "Godhaneswar",    "08:10",  "08:11", 30},
    {"KTGD", "Kotha Gangad",   "08:23",  "08:24", 30},
    {"AEJ",  "Arnej",          "08:30",  "08:31", 30},
    {"LHBK", "Lothal Bhurkhi", "08:36",  "08:37", 25},
    {"LO",   "Loliya",         "08:43",  "08:44", 25},
    {"HLB",  "Hadala Bhal",    "08:50",  "08:51", 25},
    {"DIBL", "Dholi Bhal",     "08:57",  "08:58", 20},
    {"RY",   "Rayaka",         "09:04",  "09:05", 20},
    {"DCK",  "Dhandhuka",      "09:15",  "09:16", 20},
    {"TID",  "Tagdi",          "09:28",  "09:29", 10},
    {"BNH",  "Bhimnath",       "09:39",  "09:40", 10},
    {"CDV",  "Chandarwa",      "09:47",  "09:48", 10},
    {"JIL",  "Jalila Road",    "09:56",  "09:57", 10},
    {"SAPR", "Sarangpur Road", "10:04",  "10:05", 10},
    {"ALAU", "Alau",           "10:14",  "10:15", 10},
    {"BTD",  "Botad Jn",       "11:05",  "Dest",   0}
};

/* Sandbox-safe screen clear: online compilers don't give a real
   terminal, so system("clear")/system("cls") triggers
   "TERM environment variable not set" and can abort the sandbox
   (signal 6). Printing blank lines works everywhere instead. */
void clearScreen() {
    for (int i = 0; i < 50; i++) {
        printf("\n");
    }
}

void showStations() {
    printf("\n---------- STATION LIST ----------\n");
    for (int i = 0; i < STATION_COUNT; i++) {
        printf("%2d. %-5s %-16s Dep: %s\n",
               i+1, stations[i].code, stations[i].name, stations[i].departure);
    }
    printf("----------------------------------\n");
}

int main() {
    int from = -1, to, adults, children;
    int baseFare, adultTotal, childTotal, totalFare;
    char input[20];
    static int ticketNo = 1001;
    time_t t;

    while (1) {
        clearScreen();

        printf("================================\n");
        printf("      P.N.MARU INFOTECH\n");
        printf("================================\n");
        printf(" Western Railway - Bhavnagar\n");
        printf(" Train %s | Counter Mode\n", TRAIN_NO);
        printf("================================\n\n");

        // ========== BOARDING STATION FIX ==========
        if (from == -1) {
            showStations();
            printf("Enter BOARDING Station No: ");
            scanf("%d", &from);

            if (from < 1 || from > 22) {
                printf("\nInvalid Boarding Station!\n");
                from = -1;
                printf("Press Enter...");
                getchar(); getchar();
                continue;
            }
            from--; // 0-based
            printf("\n>>> Boarding Fixed: %s <<<\n", stations[from].name);
            printf("Press Enter to continue...");
            getchar(); getchar();
            continue;
        }

        // ========== COUNTER SCREEN ==========
        printf("Boarding Station: %s (%s)\n", stations[from].name, stations[from].code);
        printf("--------------------------------\n");
        printf("Select TO Station:\n\n");

        for (int i = from + 1; i < STATION_COUNT; i++) {
            printf("%2d. %-5s %s\n", i+1, stations[i].code, stations[i].name);
        }

        printf("\nEnter TO Station No (or type clear): ");
        scanf("%s", input);

        if (strcmp(input, "clear") == 0 || strcmp(input, "CLEAR") == 0) {
            from = -1;
            printf("\nBoarding Station Cleared!\n");
            printf("Press Enter...");
            getchar(); getchar();
            continue;
        }

        to = atoi(input) - 1;

        if (to <= from || to >= STATION_COUNT) {
            printf("\nInvalid TO Station!\n");
            printf("Press Enter...");
            getchar(); getchar();
            continue;
        }

        // ========== PASSENGERS ==========
        printf("Adults (0-5)   : ");
        scanf("%d", &adults);

        printf("Children (0-5) : ");
        scanf("%d", &children);

        if (adults < 0 || adults > 5 || children < 0 || children > 5) {
            printf("\nMaximum 5 Adults and 5 Children allowed!\n");
            printf("Press Enter...");
            getchar(); getchar();
            continue;
        }

        if (adults + children == 0) {
            printf("\nAt least 1 passenger required!\n");
            printf("Press Enter...");
            getchar(); getchar();
            continue;
        }

        // ========== DYNAMIC FARE ==========
        int diff = stations[from].fareToBotad - stations[to].fareToBotad;
        baseFare = (diff > 0) ? diff : 10;

        adultTotal = baseFare * adults;
        childTotal = ((baseFare * CHILD_FARE_PERCENT) / 100) * children;
        totalFare  = adultTotal + childTotal;

        // ========== THERMAL TICKET ==========
        time(&t);
        clearScreen();

        printf("\n");
        printf("================================\n");
        printf("      P.N.MARU INFOTECH\n");
        printf("================================\n");
        printf("     WESTERN RAILWAY\n");
        printf("    Bhavnagar Division\n");
        printf("--------------------------------\n");
        printf("Train   : %s\n", TRAIN_NO);
        printf("PNR     : TKT%d\n", ticketNo++);
        printf("From    : %s\n", stations[from].name);
        printf("Dep     : %s\n", stations[from].departure);
        printf("To      : %s\n", stations[to].name);
        printf("Arr     : %s\n", stations[to].arrival);
        printf("Adults  : %d\n", adults);
        printf("Child   : %d\n", children);
        printf("Fare    : Rs.%d\n", totalFare);
        printf("Date    : %s", ctime(&t));
        printf("Status  : CONFIRMED\n");
        printf("--------------------------------\n");
        printf("   Thank You | Safe Journey\n");
        printf("================================\n");
        printf("\n\n\n\n");

        printf("Press Enter for next ticket...");
        getchar(); getchar();
    }

    return 0;
}
