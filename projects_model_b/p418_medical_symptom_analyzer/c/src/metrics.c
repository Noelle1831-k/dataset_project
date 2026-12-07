#include "common.h"

void met_report(Registry *reg, FILE *out) {
    int acuities[P418_MAX_RECORDS];
    int count = reg_count(reg);
    int i;
    int j;
    int total = 0;
    int mean = 0;
    int median = 0;
    int p90 = 0;
    int outliers = 0;
    int high_risk = 0;
    int p90_index;
    char union_syms[P418_MAX_RECORDS][P418_MAX_SYM_LEN];
    int nsyms;
    if (count == 0) {
        fprintf(out, "REPORT count=0 mean_acuity=0 median_acuity=0 p90_acuity=0 "
                     "outliers=0 symptoms=0 high_risk=0\n");
        return;
    }
    for (i = 0; i < count; i++) acuities[i] = reg_cat(reg, i)->acuity;
    for (i = 1; i < count; i++) {
        int tmp = acuities[i];
        j = i - 1;
        while (j >= 0 && acuities[j] > tmp) {
            acuities[j + 1] = acuities[j];
            j--;
        }
        acuities[j + 1] = tmp;
    }
    for (i = 0; i < count; i++) total += acuities[i];
    mean = total / count;
    median = acuities[(count - 1) / 2];
    p90_index = (count * 900) / 1000;
    if (p90_index > count - 1) p90_index = count - 1;
    p90 = acuities[p90_index];
    for (i = 0; i < count; i++) {
        if (acuities[i] * 2 < mean || acuities[i] * 2 > mean * 3) outliers++;
    }
    for (i = 0; i < count; i++) {
        if (dom_condition_risk(reg_cat(reg, i)) >= 6000) high_risk++;
    }
    nsyms = reg_symptom_union(reg, union_syms, P418_MAX_RECORDS);
    fprintf(out, "REPORT count=%d mean_acuity=%d median_acuity=%d p90_acuity=%d "
                 "outliers=%d symptoms=%d high_risk=%d\n",
            count, mean, median, p90, outliers, nsyms, high_risk);
}
