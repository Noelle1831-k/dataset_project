#include "app.h"

long long query_best(Session *session, const char *car_id, int *run_count) {
    int count = 0;
    long long best = 0;
    int index = 0;
    while (index < session->run_count) {
        Run *run = &session->runs[index];
        if (strcmp(run->car_id, car_id) == 0) {
            count += 1;
            if (count == 1 || run->score > best) {
                best = run->score;
            }
        }
        index += 1;
    }
    *run_count = count;
    return best;
}

int query_collect(Session *session, long long min_score, QueryRow *rows, int row_cap) {
    int count = 0;
    int index = 0;
    while (index < session->car_count) {
        int runs = 0;
        long long best = query_best(session, session->cars[index].id, &runs);
        if (runs > 0 && best >= min_score && count < row_cap) {
            QueryRow row;
            strncpy(row.id, session->cars[index].id, ID_LEN - 1);
            row.id[ID_LEN - 1] = '\0';
            row.best = best;
            row.count = runs;
            rows[count] = row;
            count += 1;
        }
        index += 1;
    }
    return count;
}

long long query_leader(Session *session, char *out_id, int id_cap) {
    char chosen[ID_LEN];
    chosen[0] = '\0';
    long long best_score = 0;
    int found = 0;
    int index = 0;
    while (index < session->car_count) {
        int runs = 0;
        long long score = query_best(session, session->cars[index].id, &runs);
        if (runs > 0) {
            if (!found || score > best_score || (score == best_score && strcmp(session->cars[index].id, chosen) < 0)) {
                strncpy(chosen, session->cars[index].id, ID_LEN - 1);
                chosen[ID_LEN - 1] = '\0';
                best_score = score;
                found = 1;
            }
        }
        index += 1;
    }
    if (!found) {
        strncpy(out_id, "-", (size_t)id_cap - 1);
        out_id[id_cap - 1] = '\0';
        return 0;
    }
    strncpy(out_id, chosen, (size_t)id_cap - 1);
    out_id[id_cap - 1] = '\0';
    return best_score;
}
