/* Security incident correlation and containment SIMULATION.
 * No operating-system firewall, account or process is modified.
 * The output is a reproducible model of defensive actions.
 */
#include "engine.h"
#include <stdio.h>
#include <string.h>

static const char *response_for(const LogEntry *entry)
{
    if (strcmp(entry->event, "MALWARE_SIGNATURE") == 0) return "QUARANTINE simulated suspicious file";
    if (strcmp(entry->event, "DATA_EXFILTRATION") == 0) return "DENY simulated outbound transfer";
    if (strcmp(entry->event, "PRIVILEGE_ESCALATION") == 0) return "LOCK simulated account";
    if (strcmp(entry->event, "PORT_SCAN") == 0) return "BLOCK simulated source IP";
    return "BLOCK simulated source IP; investigate account";
}

static const char *incident_kind(const LogEntry logs[], int n, const char *ip)
{
    int i, malware = 0, exfil = 0, privilege = 0, scan = 0, failed = 0;
    for (i = 0; i < n; i++) {
        if (strcmp(logs[i].ip, ip) != 0) continue;
        malware |= strcmp(logs[i].event, "MALWARE_SIGNATURE") == 0;
        exfil |= strcmp(logs[i].event, "DATA_EXFILTRATION") == 0;
        privilege |= strcmp(logs[i].event, "PRIVILEGE_ESCALATION") == 0;
        scan |= strcmp(logs[i].event, "PORT_SCAN") == 0;
        failed += strcmp(logs[i].event, "LOGIN_FAILED") == 0;
    }
    if (malware) return "Malware / suspicious execution";
    if (exfil) return "Possible data exfiltration";
    if (privilege) return "Unauthorized privilege escalation";
    if (failed >= 3) return "Brute-force authentication";
    if (scan) return "Network port scanning";
    return "Suspicious activity";
}

void security_overview(const LogEntry logs[], int n)
{
    int i, low = 0, medium = 0, high = 0, critical = 0;
    Alert alerts[MAX_ALERTS];
    int incidents = detect_threats(logs, n, alerts, MAX_ALERTS);
    for (i = 0; i < n; i++) {
        if (logs[i].severity >= 9) critical++;
        else if (logs[i].severity >= 7) high++;
        else if (logs[i].severity >= 4) medium++;
        else low++;
    }
    printf("\n========== SECURITY EVENT OVERVIEW ==========\n");
    printf("Events: %d | Low: %d | Medium: %d | High: %d | Critical: %d\n",
           n, low, medium, high, critical);
    printf("Correlated suspicious sources: %d\n", incidents);
    printf("Status: %s\n", critical ? "ATTENTION REQUIRED" : incidents ? "MONITORING" : "NORMAL");
    printf("Note: event severity counts and correlated IP alerts are different metrics.\n");
}

void simulate_containment(const LogEntry logs[], int n, const Alert alerts[], int count)
{
    int i, j, contained = 0, reviewed = 0;
    printf("\n========== SIMULATED INCIDENT RESPONSE ==========\n");
    printf("Simulation only: this program does NOT modify the real laptop.\n");
    for (i = 0; i < count; i++) {
        const LogEntry *representative = NULL;
        printf("\nIncident %02d | Source: %s | %s (%d/100)\n", i + 1,
               alerts[i].ip, alerts[i].type, alerts[i].score);
        printf("Type: %s\n", incident_kind(logs, n, alerts[i].ip));
        printf("Evidence timeline:\n");
        for (j = 0; j < n; j++) {
            if (strcmp(logs[j].ip, alerts[i].ip) != 0) continue;
            printf("  %s %-22s %s\n", logs[j].time, logs[j].event, logs[j].detail);
            if (strcmp(logs[j].event, "MALWARE_SIGNATURE") == 0 ||
                strcmp(logs[j].event, "DATA_EXFILTRATION") == 0 ||
                strcmp(logs[j].event, "PRIVILEGE_ESCALATION") == 0 ||
                strcmp(logs[j].event, "PORT_SCAN") == 0) representative = &logs[j];
        }
        if (alerts[i].score >= 75) {
            printf("[CONTAINED - SIMULATED] %s\n",
                   representative ? response_for(representative) : "BLOCK simulated source IP");
            printf("[DENIED - SIMULATED] Further events from this source would be rejected.\n");
            contained++;
        } else {
            printf("[REVIEW] Analyst investigation recommended; no automatic containment.\n");
            reviewed++;
        }
    }
    printf("\nSummary: %d suspicious source(s), %d simulated containment(s), %d review(s).\n",
           count, contained, reviewed);
    printf("Final status: %s\n", contained ? "SIMULATED THREATS CONTAINED; REVIEW REMAINS REQUIRED" :
           reviewed ? "MONITORING / INVESTIGATION REQUIRED" : "NO CORRELATED THREATS");
    printf("Algorithms: signature matching, event correlation, response optimization.\n");
}

int export_security_report(const char *filename, const LogEntry logs[], int n)
{
    Alert alerts[MAX_ALERTS];
    int i, count = detect_threats(logs, n, alerts, MAX_ALERTS);
    FILE *fp = fopen(filename, "w");
    if (!fp) return -1;
    fprintf(fp, "incident_id,source_ip,severity,score,simulated_action,evidence\n");
    for (i = 0; i < count; i++) {
        fprintf(fp, "%d,%s,%s,%d,%s,\"%s\"\n", i + 1,
                alerts[i].ip, alerts[i].type, alerts[i].score,
                alerts[i].score >= 75 ? "SIMULATED_CONTAINMENT" : "REVIEW_REQUIRED",
                alerts[i].explanation);
    }
    fclose(fp);
    return count;
}
