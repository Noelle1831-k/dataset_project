#include "common.h"

static int pick_value(const Fields *fields, const char *key, int low, int high,
                      int fallback, int *value) {
    const char *raw = lex_get(fields, key);
    if (raw == NULL) {
        *value = fallback;
        return 1;
    }
    if (!lex_parse_int(raw, value) || *value < low || *value > high) return 0;
    return 1;
}

static int fail(char out[][OUT_LINE_MAX], const char *code) {
    snprintf(out[0], OUT_LINE_MAX, "ERR %s", code);
    return 1;
}

int ops_execute(const char *command, const Fields *fields, Registry *registry,
                Journal *journal, char out[][OUT_LINE_MAX], int max_lines) {
    if (max_lines < 1) return 0;
    if (strcmp(command, "REGISTER") == 0) {
        const char *allowed[] = {"id", "level", "goal"};
        const char *required[] = {"id", "level", "goal"};
        if (!lex_require(fields, allowed, 3, required, 3)) return fail(out, "ARG");
        const char *id = lex_get(fields, "id");
        if (!lex_is_word(id, 10)) return fail(out, "ARG");
        int level;
        if (!pick_value(fields, "level", 1, 5, 0, &level)) return fail(out, "ARG");
        const char *goal = lex_get(fields, "goal");
        if (!dom_is_goal(goal)) return fail(out, "ARG");
        if (reg_get(registry, id) != NULL) return fail(out, "EXISTS");
        if (reg_count(registry) >= MAX_BOOKS) return fail(out, "LIMIT");
        Book book;
        dom_make_book(&book, id, level, goal);
        reg_add(registry, &book);
        jrn_record(journal, "REGISTER", NULL, id);
        snprintf(out[0], OUT_LINE_MAX, "OK REGISTER %s level=%d goal=%s", id, level, goal);
        return 1;
    }
    if (strcmp(command, "ADD") == 0) {
        const char *allowed[] = {"id", "text", "cat", "level"};
        const char *required[] = {"id", "text", "cat"};
        if (!lex_require(fields, allowed, 4, required, 3)) return fail(out, "ARG");
        Book *book = reg_get(registry, lex_get(fields, "id"));
        if (book == NULL) return fail(out, "NOT_FOUND");
        const char *text = lex_get(fields, "text");
        const char *category = lex_get(fields, "cat");
        if (!lex_is_word(text, 12) || !dom_is_category(category)) return fail(out, "ARG");
        int level;
        if (!pick_value(fields, "level", 1, 5, 1, &level)) return fail(out, "ARG");
        if (book->nphrases >= MAX_PHRASES) return fail(out, "LIMIT");
        Book before;
        dom_copy_book(&before, book);
        int pid = book->next_pid++;
        Phrase *phrase = &book->phrases[book->nphrases++];
        memset(phrase, 0, sizeof(*phrase));
        phrase->pid = pid;
        strncpy(phrase->text, text, sizeof(phrase->text) - 1);
        strncpy(phrase->category, category, sizeof(phrase->category) - 1);
        phrase->level = level;
        jrn_record(journal, "ADD", &before, book->id);
        snprintf(out[0], OUT_LINE_MAX, "OK ADD %s pid=%d cat=%s level=%d",
                 book->id, pid, category, level);
        return 1;
    }
    if (strcmp(command, "UPDATE") == 0) {
        const char *allowed[] = {"id", "level", "goal"};
        const char *required[] = {"id"};
        if (!lex_require(fields, allowed, 3, required, 1)) return fail(out, "ARG");
        if (fields->count == 1) return fail(out, "ARG");
        Book *book = reg_get(registry, lex_get(fields, "id"));
        if (book == NULL) return fail(out, "NOT_FOUND");
        int level;
        if (!pick_value(fields, "level", 1, 5, book->level, &level)) return fail(out, "ARG");
        const char *goal = lex_get(fields, "goal");
        if (goal == NULL) goal = book->goal;
        if (!dom_is_goal(goal)) return fail(out, "ARG");
        Book before;
        dom_copy_book(&before, book);
        book->level = level;
        strncpy(book->goal, goal, sizeof(book->goal) - 1);
        jrn_record(journal, "UPDATE", &before, book->id);
        snprintf(out[0], OUT_LINE_MAX, "OK UPDATE %s level=%d goal=%s",
                 book->id, level, goal);
        return 1;
    }
    if (strcmp(command, "REMOVE") == 0) {
        const char *allowed[] = {"id", "pid"};
        const char *required[] = {"id"};
        if (!lex_require(fields, allowed, 2, required, 1)) return fail(out, "ARG");
        Book *book = reg_get(registry, lex_get(fields, "id"));
        if (book == NULL) return fail(out, "NOT_FOUND");
        int pid = 0;
        bool has_pid = lex_get(fields, "pid") != NULL;
        if (!pick_value(fields, "pid", 1, 1000000, 0, &pid)) return fail(out, "ARG");
        Book before;
        dom_copy_book(&before, book);
        if (!has_pid) {
            reg_remove(registry, before.id);
            jrn_record(journal, "REMOVE_BOOK", &before, before.id);
            snprintf(out[0], OUT_LINE_MAX, "OK REMOVE book=%s", before.id);
            return 1;
        }
        Phrase *phrase = dom_find_phrase(book, pid);
        if (phrase == NULL) return fail(out, "NOT_FOUND");
        int index = (int)(phrase - book->phrases);
        for (int i = index + 1; i < book->nphrases; i++) {
            book->phrases[i - 1] = book->phrases[i];
        }
        book->nphrases--;
        jrn_record(journal, "REMOVE_PHRASE", &before, book->id);
        snprintf(out[0], OUT_LINE_MAX, "OK REMOVE %s pid=%d", book->id, pid);
        return 1;
    }
    if (strcmp(command, "QUIZ") == 0) {
        const char *allowed[] = {"id", "pid", "ok"};
        const char *required[] = {"id", "pid", "ok"};
        if (!lex_require(fields, allowed, 3, required, 3)) return fail(out, "ARG");
        Book *book = reg_get(registry, lex_get(fields, "id"));
        if (book == NULL) return fail(out, "NOT_FOUND");
        int pid, ok;
        if (!pick_value(fields, "pid", 1, 1000000, 0, &pid)) return fail(out, "ARG");
        if (!pick_value(fields, "ok", 0, 1, 0, &ok)) return fail(out, "ARG");
        Phrase *phrase = dom_find_phrase(book, pid);
        if (phrase == NULL) return fail(out, "NOT_FOUND");
        Book before;
        dom_copy_book(&before, book);
        phrase->attempts++;
        phrase->correct += ok;
        jrn_record(journal, "QUIZ", &before, book->id);
        snprintf(out[0], OUT_LINE_MAX, "OK QUIZ %s pid=%d attempts=%d correct=%d",
                 book->id, pid, phrase->attempts, phrase->correct);
        return 1;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        const char *allowed[] = {"top", "category", "level"};
        if (!lex_require(fields, allowed, 3, NULL, 0)) return fail(out, "ARG");
        int top;
        if (!pick_value(fields, "top", 1, 50, 5, &top)) return fail(out, "ARG");
        const char *category = lex_get(fields, "category");
        if (category == NULL) category = "";
        if (category[0] != '\0' && !dom_is_category(category)) return fail(out, "ARG");
        int level;
        if (!pick_value(fields, "level", 1, 5, 0, &level)) return fail(out, "ARG");
        return srch_leaderboard(registry, top, category, level, out, max_lines);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        const char *allowed[] = {"n"};
        const char *required[] = {"n"};
        if (!lex_require(fields, allowed, 1, required, 1)) return fail(out, "ARG");
        int count;
        if (!pick_value(fields, "n", 1, 100, 0, &count)) return fail(out, "ARG");
        if (jrn_size(journal) == 0) return fail(out, "EMPTY");
        if (count > jrn_size(journal)) return fail(out, "ARG");
        int restored = jrn_rollback(journal, registry, count);
        snprintf(out[0], OUT_LINE_MAX, "OK ROLLBACK restored=%d depth=%d",
                 restored, jrn_size(journal));
        return 1;
    }
    return fail(out, "SYNTAX");
}
