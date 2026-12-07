#include "common.h"

static int only(const Parsed *parsed, const char **keys, int count) {
    for (int field = 0; field < parsed->field_count; field++) {
        int allowed = 0;
        for (int index = 0; index < count; index++) {
            allowed = allowed || strcmp(parsed->fields[field].key, keys[index]) == 0;
        }
        if (!allowed) return 0;
    }
    return 1;
}

int main(void) {
    static Registry registry;
    static Preferences preferences;
    static Journal journal;
    static FeedRow rows[MAX_ARTICLES];
    char line[LINE_MAX_CHARS];
    char report[REPLY_LEN * 2];
    reg_init(&registry);
    memset(&preferences, 0, sizeof(preferences));
    memset(&journal, 0, sizeof(journal));
    Ops ops = {&registry, &preferences, &journal};
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Parsed parsed;
        StatusCode status = lex_parse_line(line, &parsed);
        if (status == ST_EMPTY) continue;
        if (status == ST_BAD_ARG) {
            printf("ERR SYNTAX\n");
            continue;
        }
        const char *command = parsed.command;
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (parsed.field_count != 0) printf("ERR ARGS\n");
            else break;
            continue;
        }
        Reply reply = {0};
        if (strcmp(command, "PUBLISH") == 0) status = ops_publish(&ops, &parsed, &reply);
        else if (strcmp(command, "REVISE") == 0) status = ops_revise(&ops, &parsed, &reply);
        else if (strcmp(command, "RETRACT") == 0) status = ops_retract(&ops, &parsed, &reply);
        else if (strcmp(command, "PREF") == 0) status = ops_pref(&ops, &parsed, &reply);
        else if (strcmp(command, "HEADLINES") == 0) {
            const char *keys[] = {"topic", "source", "limit"};
            if (!only(&parsed, keys, 3)) {
                printf("ERR ARGS\n");
                continue;
            }
            const char *topic = lex_field(&parsed, "topic");
            const char *source = lex_field(&parsed, "source");
            const char *limit_text = lex_field(&parsed, "limit");
            topic = topic == NULL ? "*" : topic;
            source = source == NULL ? "*" : source;
            if ((strcmp(topic, "*") != 0 && !lex_slug(topic))
                || (strcmp(source, "*") != 0 && !lex_slug(source))) {
                printf("ERR VALUE\n");
                continue;
            }
            int64_t limit = 10;
            if (limit_text != NULL && !lex_integer(limit_text, 1, 100, &limit)) {
                printf("ERR VALUE\n");
                continue;
            }
            int count = srch_build(&registry, &preferences, topic, source, (int)limit,
                                   rows, MAX_ARTICLES);
            printf("FEED count=%d topic=%s source=%s\n", count, topic, source);
            for (int index = 0; index < count; index++) {
                printf("RANK pos=%d id=%s topic=%s source=%s quality=%lld length=%lld score=%lld\n",
                       index + 1, rows[index].article.id, rows[index].article.topic,
                       rows[index].article.source, (long long)rows[index].article.quality,
                       (long long)rows[index].article.length, (long long)rows[index].score);
            }
            printf("END FEED\n");
            continue;
        } else if (strcmp(command, "ROLLBACK") == 0) {
            const char *keys[] = {"steps"};
            if (!only(&parsed, keys, 1)) {
                printf("ERR ARGS\n");
                continue;
            }
            int64_t steps = 1;
            const char *steps_text = lex_field(&parsed, "steps");
            if (steps_text != NULL && !lex_integer(steps_text, 1, 1000, &steps)) {
                printf("ERR VALUE\n");
                continue;
            }
            int applied = jrn_rollback(&journal, (int)steps, &registry, &preferences);
            printf("OK ROLLBACK applied=%d\n", applied);
            continue;
        } else if (strcmp(command, "REPORT") == 0) {
            if (parsed.field_count != 0) {
                printf("ERR ARGS\n");
                continue;
            }
            Metrics metrics;
            met_compute(&registry, &metrics);
            met_format(&metrics, met_best(&registry, &preferences), report, sizeof(report));
            printf("%s\nEND REPORT\n", report);
            continue;
        } else {
            printf("ERR UNKNOWN\n");
            continue;
        }
        for (int index = 0; index < reply.count; index++) printf("%s\n", reply.lines[index]);
        (void)status;
    }
    return 0;
}
