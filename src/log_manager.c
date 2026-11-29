#include "engine.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void trim_newline(char *text)
{
    text[strcspn(text, "\r\n")] = '\0';
}

int load_logs(const char *file, LogEntry logs[], int max_logs)
{
    FILE *fp = fopen(file, "r");
    char line[640];
    int count = 0;

    if (fp == NULL) {
        printf("Cannot open %s\n", file);
        return 0;
    }

    /* Skip CSV header. */
    (void)fgets(line, sizeof(line), fp);

    while (count < max_logs && fgets(line, sizeof(line), fp) != NULL) {
        char *token = strtok(line, ",");
        if (token == NULL) continue;
        logs[count].id = atoi(token);

        token = strtok(NULL, ","); if (token) snprintf(logs[count].time, sizeof(logs[count].time), "%s", token);
        token = strtok(NULL, ","); if (token) snprintf(logs[count].ip, sizeof(logs[count].ip), "%s", token);
        token = strtok(NULL, ","); if (token) snprintf(logs[count].user, sizeof(logs[count].user), "%s", token);
        token = strtok(NULL, ","); if (token) snprintf(logs[count].event, sizeof(logs[count].event), "%s", token);
        token = strtok(NULL, ","); if (token) snprintf(logs[count].detail, sizeof(logs[count].detail), "%s", token);
        token = strtok(NULL, ","); logs[count].severity = token ? atoi(token) : 0;
        trim_newline(logs[count].detail);
        count++;
    }

    fclose(fp);
    return count;
}

void display_logs(const LogEntry logs[], int n)
{
    int i;
    if (n <= 0) {
        printf("\nNo logs loaded. Choose option 1 first.\n");
        return;
    }

    printf("\n================================ SECURITY LOGS ================================\n");
    printf("%-3s %-6s %-15s %-10s %-22s %-38s %s\n", "ID", "TIME", "IP", "USER", "EVENT", "DETAIL", "SEV");
    printf("---------------------------------------------------------------------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("%-3d %-6s %-15s %-10s %-22s %-38s %d\n",
               logs[i].id, logs[i].time, logs[i].ip, logs[i].user,
               logs[i].event, logs[i].detail, logs[i].severity);
    }
    printf("---------------------------------------------------------------------------------------------------------------\n");
    printf("Total records: %d\n", n);
}
