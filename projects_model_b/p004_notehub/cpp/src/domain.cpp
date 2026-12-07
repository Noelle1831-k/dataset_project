#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::isText(const std::string &value, std::size_t limit) {
    if (value.empty() || value.size() > limit) return false;
    for (char ch : value) {
        bool alphaNum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')
                        || (ch >= '0' && ch <= '9');
        if (!alphaNum && string("_.:-").find(ch) == string::npos) return false;
    }
    return true;
}

bool engine::isLang(const std::string &value) {
    static const set<string> languages = {"c", "cpp", "js", "py", "go", "rs", "sh"};
    return languages.count(value) != 0;
}

bool engine::isStatus(const std::string &value) {
    static const set<string> statuses = {"draft", "active", "archived"};
    return statuses.count(value) != 0;
}

bool engine::canTransition(const std::string &oldStatus,
                           const std::string &newStatus) {
    if (oldStatus == newStatus) return true;
    if (oldStatus == "draft") return newStatus == "active" || newStatus == "archived";
    if (oldStatus == "active") return newStatus == "archived";
    if (oldStatus == "archived") return newStatus == "draft";
    return false;
}

string engine::noteLine(const Note &note) {
    return "NOTE id=" + to_string(note.id) + " title=" + note.title
        + " lang=" + note.lang + " topic=" + note.topic
        + " score=" + to_string(note.score) + " status=" + note.status
        + " tag=" + note.tag + " rev=" + to_string(note.rev);
}
