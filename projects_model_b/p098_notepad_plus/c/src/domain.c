#include "common.h"

static bool space_char(char ch)
{
    return ch == ' ' || ch == '\n' || ch == '\r' || ch == '\t';
}

void dom_make(Document *doc, const char *id, const char *title, const char *theme,
              Lifecycle status, const char *text)
{
    memset(doc, 0, sizeof(*doc));
    snprintf(doc->id, sizeof(doc->id), "%s", id);
    snprintf(doc->title, sizeof(doc->title), "%s", title);
    snprintf(doc->theme, sizeof(doc->theme), "%s", theme);
    doc->status = status;
    snprintf(doc->text, sizeof(doc->text), "%s", text);
    doc->revision = 0;
}

int64_t dom_chars(const Document *doc)
{
    return (int64_t)strlen(doc->text);
}

int64_t dom_words(const Document *doc)
{
    int64_t total = 0;
    bool inside = false;
    for (size_t index = 0; doc->text[index] != '\0'; index += 1) {
        if (space_char(doc->text[index])) {
            inside = false;
        } else if (!inside) {
            inside = true;
            total += 1;
        }
    }
    return total;
}

int64_t dom_lines(const Document *doc)
{
    int64_t total = 0;
    if (doc->text[0] == '\0') {
        return 0;
    }
    total = 1;
    for (size_t index = 0; doc->text[index] != '\0'; index += 1) {
        if (doc->text[index] == '\n') {
            total += 1;
        }
    }
    return total;
}

int64_t dom_score(const Document *doc)
{
    return dom_chars(doc) + 4 * dom_words(doc) + 2 * doc->revision;
}

const char *dom_life_name(Lifecycle status)
{
    return status == LIFE_ARCHIVED ? "archived" : "active";
}

Lifecycle dom_life_from(const char *value)
{
    return strcmp(value, "archived") == 0 ? LIFE_ARCHIVED : LIFE_ACTIVE;
}

void dom_canonical(const Document *doc, char *out, int cap)
{
    snprintf(out, (size_t)cap,
             "id=%s title=%s theme=%s status=%s rev=%" PRId64
             " chars=%" PRId64 " words=%" PRId64 " score=%" PRId64,
             doc->id, doc->title, doc->theme, dom_life_name(doc->status),
             doc->revision, dom_chars(doc), dom_words(doc), dom_score(doc));
}
