#include "common.hpp"
using namespace std;
using namespace engine;

void engine::fail(Status status, const string &code) {
    throw CommandError{status, code};
}

bool engine::is_color(const string &value) {
    return value == "amber" || value == "blue" || value == "green" ||
           value == "rose" || value == "slate" || value == "violet";
}

bool engine::is_sort_field(const string &value) {
    return value == "id" || value == "title" || value == "words" ||
           value == "priority" || value == "score" || value == "out" || value == "in";
}

Note engine::make_note(const string &ident, const string &title,
                       const string &color, int priority, int words, int sequence) {
    if (!is_color(color)) fail(Status::BadArg, "BAD_VALUE");
    if (priority < MIN_PRIORITY || priority > MAX_PRIORITY) {
        fail(Status::BadArg, "BAD_VALUE");
    }
    if (words < 0 || words > MAX_WORDS) fail(Status::BadArg, "BAD_VALUE");
    Note note;
    note.ident = ident;
    note.title = title;
    note.color = color;
    note.priority = priority;
    note.words = words;
    note.sequence = sequence;
    note.active = true;
    return note;
}

i64 engine::score_note(const Note &note, int outgoing, int incoming) {
    return static_cast<i64>(note.words) + 200LL * note.priority +
           25LL * outgoing + 10LL * incoming;
}
