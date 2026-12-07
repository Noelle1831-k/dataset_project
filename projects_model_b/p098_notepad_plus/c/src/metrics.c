#include "common.h"

static void sort_values(int64_t *values, int count)
{
    for (int index = 1; index < count; index += 1) {
        int64_t key = values[index];
        int pos = index - 1;
        while (pos >= 0 && values[pos] > key) {
            values[pos + 1] = values[pos];
            pos -= 1;
        }
        values[pos + 1] = key;
    }
}

static int64_t median_lower(int64_t *values, int count)
{
    if (count == 0) {
        return 0;
    }
    sort_values(values, count);
    return values[(count - 1) / 2];
}

static int64_t percentile_p90(int64_t *values, int count)
{
    int index;
    if (count == 0) {
        return 0;
    }
    sort_values(values, count);
    index = (9 * count + 9) / 10 - 1;
    return values[index];
}

void met_global(const Registry *registry, char *line, int cap)
{
    Document docs[REG_CAP];
    int64_t values[REG_CAP];
    int count = reg_ordered(registry, docs, REG_CAP);
    int64_t chars = 0;
    int64_t words = 0;
    int64_t mean;
    int best = 0;
    for (int index = 0; index < count; index += 1) {
        chars += dom_chars(&docs[index]);
        words += dom_words(&docs[index]);
        values[index] = dom_chars(&docs[index]);
    }
    mean = count == 0 ? 0 : chars / count;
    if (count > 0) {
        for (int index = 1; index < count; index += 1) {
            if (dom_score(&docs[index]) > dom_score(&docs[best]) ||
                (dom_score(&docs[index]) == dom_score(&docs[best]) &&
                 strcmp(docs[index].id, docs[best].id) < 0)) {
                best = index;
            }
        }
    }
    snprintf(line, (size_t)cap,
             "OK REPORT docs=%d active=%d archived=%d chars=%" PRId64
             " words=%" PRId64 " mean=%" PRId64 " median=%" PRId64
             " p90=%" PRId64 " top=%s",
             count, reg_active_count(registry), reg_archived_count(registry),
             chars, words, mean, median_lower(values, count),
             percentile_p90(values, count), count == 0 ? "-" : docs[best].id);
}

void met_document(const Document *doc, const JournalLog *journal, char *line, int cap)
{
    snprintf(line, (size_t)cap,
             "OK REPORT id=%s chars=%" PRId64 " words=%" PRId64
             " lines=%" PRId64 " score=%" PRId64 " rev=%" PRId64
             " history=%d",
             doc->id, dom_chars(doc), dom_words(doc), dom_lines(doc),
             dom_score(doc), doc->revision, jrn_history(journal, doc->id));
}

void met_report(const Registry *registry, const JournalLog *journal,
                const Args *args, OpResult *out)
{
    static const char *allowed[] = {"id"};
    char line[MAX_LINE_LEN];
    const char *id = lex_arg(args, "id");
    if (!lex_clean_keys(args, allowed, 1)) {
        result_err(out, "ARG");
        return;
    }
    if (id == NULL) {
        met_global(registry, line, MAX_LINE_LEN);
        result_ok(out, line);
        return;
    }
    Document *doc = reg_get((Registry *)registry, id);
    if (doc == NULL) {
        result_err(out, "NOT_FOUND");
        return;
    }
    met_document(doc, journal, line, MAX_LINE_LEN);
    result_ok(out, line);
}
