#include "app.hpp"

bool validateQuery(const std::vector<std::string> &parts,
                   QuerySpec &spec, std::string &error) {
    if (parts.size() != 5) {
        error = "ARGS";
        return false;
    }
    std::string lang;
    if (!parseLang(parts[1], true, lang)) {
        error = "VALUE";
        return false;
    }
    if (parts[2] != "*" && !isToken(parts[2])) {
        error = "VALUE";
        return false;
    }
    int low = 0;
    int high = 0;
    if (!parseInteger(parts[3], 0, 100, low) ||
        !parseInteger(parts[4], 0, 100, high)) {
        error = "VALUE";
        return false;
    }
    if (low > high) {
        error = "VALUE";
        return false;
    }
    spec.lang = lang;
    spec.topic = parts[2];
    spec.low = low;
    spec.high = high;
    return true;
}

bool noteIdLess(const Note &left, const Note &right) {
    return left.id < right.id;
}

std::vector<Note> selectNotes(const Store &store, const std::string &lang,
                              const std::string &topic, int low, int high) {
    std::vector<Note> result;
    std::vector<Note> notes = store.ordered();
    for (std::size_t i = 0; i < notes.size(); ++i) {
        if (lang != "*" && notes[i].lang != lang) {
            continue;
        }
        if (topic != "*" && notes[i].topic != topic) {
            continue;
        }
        if (notes[i].score < low || notes[i].score > high) {
            continue;
        }
        result.push_back(notes[i]);
    }
    return result;
}

std::string renderQuery(const Store &store,
                        const std::vector<std::string> &parts) {
    QuerySpec spec;
    std::string error;
    if (!validateQuery(parts, spec, error)) {
        return "ERR " + error;
    }
    std::vector<Note> notes = selectNotes(store, spec.lang, spec.topic,
                                          spec.low, spec.high);
    std::sort(notes.begin(), notes.end(), [](const Note &left,
                                             const Note &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.id < right.id;
    });
    std::ostringstream output;
    output << "OK QUERY " << notes.size();
    for (std::size_t i = 0; i < notes.size(); ++i) {
        output << "\n" << notes[i].render();
    }
    output << "\nEND " << notes.size();
    return output.str();
}
