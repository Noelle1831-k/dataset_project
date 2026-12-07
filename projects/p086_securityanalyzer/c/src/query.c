#include "app.h"

void list_findings(Store *store, int min_sev) {
    int order[MAX_VULNS];
    int total = store->vuln_count;
    int used = 0;
    for (int i = 0; i < total; i += 1) {
        order[i] = i;
    }
    for (int i = 1; i < total; i += 1) {
        int key = order[i];
        int j = i - 1;
        while (j >= 0 && strcmp(store->vulns[order[j]].vid, store->vulns[key].vid) > 0) {
            order[j + 1] = order[j];
            j -= 1;
        }
        order[j + 1] = key;
    }
    for (int i = 0; i < total; i += 1) {
        Vuln *vuln = &store->vulns[order[i]];
        if (vuln->severity < min_sev) {
            continue;
        }
        printf("VULN %s %s %d %d %d\n", vuln->vid, vuln->aid, vuln->severity,
               vuln->score_bp, vuln->patched);
        used += 1;
    }
    printf("END %d\n", used);
}
