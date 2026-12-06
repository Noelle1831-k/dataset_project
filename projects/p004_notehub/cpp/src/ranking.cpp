#include "app.hpp"

bool validateTop(const std::vector<std::string> &parts,
                 TopSpec &spec, std::string &error) {
    if (parts.size() != 3) {
        error = "ARGS";
        return false;
    }
    int limit = 0;
    std::string lang;
    if (!parseInteger(parts[1], 1, 100, limit) ||
        !parseLang(parts[2], true, lang)) {
        error = "VALUE";
        return false;
    }
    spec.limit = limit;
    spec.lang = lang;
    return true;
}

std::vector<Note> rankNotes(const std::vector<Note> &notes, int limit) {
    std::vector<Note> ordered = notes;
    std::sort(ordered.begin(), ordered.end(), [](const Note &left,
                                                 const Note &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.lines != right.lines) {
            return left.lines > right.lines;
        }
        return left.id < right.id;
    });
    if (static_cast<int>(ordered.size()) > limit) {
        ordered.resize(static_cast<std::size_t>(limit));
    }
    return ordered;
}

std::string renderTop(const Store &store,
                      const std::vector<std::string> &parts) {
    TopSpec spec;
    std::string error;
    if (!validateTop(parts, spec, error)) {
        return "ERR " + error;
    }
    std::vector<Note> candidates = selectNotes(store, spec.lang, "*", 0, 100);
    std::vector<Note> chosen = rankNotes(candidates, spec.limit);
    std::ostringstream output;
    output << "TOP " << spec.limit;
    for (std::size_t i = 0; i < chosen.size(); ++i) {
        output << "\nRANK " << (i + 1) << " " << chosen[i].id << " "
               << chosen[i].score << " " << chosen[i].lines;
    }
    output << "\nEND " << chosen.size();
    return output.str();
}
