#include "engine.h"
#include <stdio.h>
#include <string.h>

static int find_ip(char ips[][64], int count, const char *ip)
{
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(ips[i], ip) == 0) return i;
    }
    return -1;
}

int detect_threats(const LogEntry logs[], int n, Alert out[], int max_alerts)
{
    char ips[MAX_ALERTS][64] = {{0}};
    int failed[MAX_ALERTS] = {0};
    int ports[MAX_ALERTS] = {0};
    int success_after_fail[MAX_ALERTS] = {0};
    int sensitive[MAX_ALERTS] = {0};
    int malware[MAX_ALERTS] = {0};
    int privilege[MAX_ALERTS] = {0};
    int exfiltration[MAX_ALERTS] = {0};
    int count = 0, alerts = 0, i;

    for (i = 0; i < n; i++) {
        int k = find_ip(ips, count, logs[i].ip);
        if (k < 0 && count < MAX_ALERTS) {
            k = count++;
            snprintf(ips[k], sizeof(ips[k]), "%s", logs[i].ip);
        }
        if (k < 0) continue;

        if (strcmp(logs[i].event, "LOGIN_FAILED") == 0) failed[k]++;
        if (strcmp(logs[i].event, "PORT_SCAN") == 0) ports[k]++;
        if (strcmp(logs[i].event, "LOGIN_SUCCESS") == 0 && failed[k] >= 3) success_after_fail[k] = 1;
        if (strcmp(logs[i].event, "SENSITIVE_ACCESS") == 0) sensitive[k] = 1;
        if (strcmp(logs[i].event, "MALWARE_SIGNATURE") == 0) malware[k] = 1;
        if (strcmp(logs[i].event, "PRIVILEGE_ESCALATION") == 0) privilege[k] = 1;
        if (strcmp(logs[i].event, "DATA_EXFILTRATION") == 0) exfiltration[k] = 1;
    }

    for (i = 0; i < count && alerts < max_alerts; i++) {
        int score = 0;
        char why[320] = "";
        if (failed[i] >= 3) { score += 25; strcat(why, "multiple failed logins; "); }
        if (ports[i]) { score += 20; strcat(why, "port scanning; "); }
        if (success_after_fail[i]) { score += 20; strcat(why, "login succeeded after failures; "); }
        if (sensitive[i]) { score += 25; strcat(why, "sensitive access; "); }
        if (malware[i]) { score += 75; strcat(why, "malware signature; "); }
        if (privilege[i]) { score += 75; strcat(why, "privilege escalation; "); }
        if (exfiltration[i]) { score += 80; strcat(why, "data exfiltration; "); }
        if (score > 100) score = 100;

        if (score > 0) {
            snprintf(out[alerts].ip, sizeof(out[alerts].ip), "%s", ips[i]);
            snprintf(out[alerts].type, sizeof(out[alerts].type), "%s",
                     score >= 75 ? "CRITICAL" : score >= 50 ? "HIGH" : "MEDIUM");
            snprintf(out[alerts].explanation, sizeof(out[alerts].explanation), "%s", why);
            out[alerts].score = score;
            alerts++;
        }
    }
    return alerts;
}
