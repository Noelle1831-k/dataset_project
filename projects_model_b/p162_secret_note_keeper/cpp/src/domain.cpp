#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {
namespace domain {

bool note_fields_ok(const string &notebook, const string &title,
                    const string &body, int priority) {
    return notebook.size() <= MAX_NOTEBOOK && title.size() <= MAX_TITLE &&
           body.size() <= MAX_BODY && priority >= MIN_PRIORITY &&
           priority <= MAX_PRIORITY;
}

optional<Note> make_note(i64 id, const string &notebook, const string &title,
                         const string &body, int priority) {
    if (id < MIN_ID || id > MAX_ID) return nullopt;
    if (notebook == "*" || !note_fields_ok(notebook, title, body, priority)) {
        return nullopt;
    }
    return Note{id, notebook, title, body, priority, 1};
}

optional<Note> edited_note(const Note &previous, const string &title,
                           const string &body, int priority) {
    if (!note_fields_ok(previous.notebook, title, body, priority)) return nullopt;
    Note next = previous;
    next.title = title;
    next.body = body;
    next.priority = priority;
    next.rev = previous.rev + 1;
    return next;
}

string cipher_body(const string &body) {
    string output;
    output.reserve(body.size());
    for (const char ch : body) {
        const int code = static_cast<unsigned char>(ch);
        if (ch >= 'a' && ch <= 'z') {
            output.push_back(static_cast<char>((code - 97 + 13) % 26 + 97));
        } else if (ch >= 'A' && ch <= 'Z') {
            output.push_back(static_cast<char>((code - 65 + 13) % 26 + 65));
        } else if (ch >= '0' && ch <= '9') {
            output.push_back(static_cast<char>((code - 48 + 5) % 10 + 48));
        } else {
            output.push_back(ch);
        }
    }
    return output;
}

i64 cipher_checksum(const string &body) {
    const string rendered = cipher_body(body);
    i64 total = 0;
    for (const char ch : rendered) {
        total += static_cast<unsigned char>(ch);
    }
    return total;
}

bool is_sort(const string &order) {
    return order == "id" || order == "priority" || order == "title";
}

}  // namespace domain
}  // namespace engine
