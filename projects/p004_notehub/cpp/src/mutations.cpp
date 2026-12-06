#include "app.hpp"

Outcome::Outcome() : hasRecord(false) {
}

static Outcome failure(const std::string &code) {
    Outcome outcome;
    outcome.message = "ERR " + code;
    return outcome;
}

static bool noteFields(const std::string &ident, const std::string &title,
                       const std::string &lang, const std::string &topic,
                       int score, int lines, Note &note) {
    if (static_cast<int>(ident.size()) > 32 || !isToken(ident)) {
        return false;
    }
    if (!isToken(title) || !isToken(topic)) {
        return false;
    }
    bool known = false;
    for (std::size_t i = 0; i < LANGS.size(); ++i) {
        if (LANGS[i] == lang) {
            known = true;
            break;
        }
    }
    if (!known) {
        return false;
    }
    note.id = ident;
    note.title = title;
    note.lang = lang;
    note.topic = topic;
    note.score = score;
    note.lines = lines;
    return true;
}

Outcome addNote(Store &store, const std::vector<std::string> &parts) {
    if (parts.size() != 7) {
        return failure("ARGS");
    }
    int score = 0;
    int lines = 0;
    if (!parseInteger(parts[5], 0, 100, score) ||
        !parseInteger(parts[6], 1, MAX_LINES, lines)) {
        return failure("VALUE");
    }
    Note note;
    if (!noteFields(parts[1], parts[2], parts[3], parts[4], score, lines,
                    note)) {
        return failure("VALUE");
    }
    std::string bad = store.add(note);
    if (!bad.empty()) {
        return failure(bad);
    }
    Outcome outcome;
    outcome.message = "OK ADD " + note.id + " " +
                      std::to_string(store.count());
    outcome.hasRecord = true;
    outcome.record.kind = "ADD";
    outcome.record.id = note.id;
    return outcome;
}

Outcome updateNote(Store &store, const std::vector<std::string> &parts) {
    if (parts.size() != 4) {
        return failure("ARGS");
    }
    int score = 0;
    int lines = 0;
    if (!parseInteger(parts[2], 0, 100, score) ||
        !parseInteger(parts[3], 1, MAX_LINES, lines) || !isToken(parts[1])) {
        return failure("VALUE");
    }
    Note *note = store.get(parts[1]);
    if (note == NULL) {
        return failure("NOT_FOUND");
    }
    int oldScore = note->score;
    int oldLines = note->lines;
    note->score = score;
    note->lines = lines;
    Outcome outcome;
    outcome.message = "OK UPDATE " + parts[1] + " " +
                      std::to_string(oldScore) + " " +
                      std::to_string(score);
    outcome.hasRecord = true;
    outcome.record.kind = "UPDATE";
    outcome.record.id = parts[1];
    outcome.record.oldScore = oldScore;
    outcome.record.oldLines = oldLines;
    return outcome;
}

Outcome deleteNote(Store &store, const std::vector<std::string> &parts) {
    if (parts.size() != 2) {
        return failure("ARGS");
    }
    if (!isToken(parts[1])) {
        return failure("VALUE");
    }
    Note removed;
    if (!store.remove(parts[1], removed)) {
        return failure("NOT_FOUND");
    }
    Outcome outcome;
    outcome.message = "OK DEL " + parts[1] + " " +
                      std::to_string(store.count());
    outcome.hasRecord = true;
    outcome.record.kind = "DEL";
    outcome.record.id = parts[1];
    outcome.record.snapshot = removed;
    return outcome;
}

Outcome batchUpdate(Store &store, const std::vector<std::string> &parts) {
    if (parts.size() != 3) {
        return failure("ARGS");
    }
    std::string lang;
    int delta = 0;
    if (!parseLang(parts[1], false, lang) ||
        !parseInteger(parts[2], -100, 100, delta)) {
        return failure("VALUE");
    }
    std::vector<Note> notes = store.ordered();
    Outcome outcome;
    outcome.hasRecord = true;
    outcome.record.kind = "BATCH";
    outcome.record.id = "*";
    for (std::size_t i = 0; i < notes.size(); ++i) {
        if (notes[i].lang != lang) {
            continue;
        }
        Note *note = store.get(notes[i].id);
        int candidate = note->score + delta;
        if (candidate < 0) {
            candidate = 0;
        }
        if (candidate > 100) {
            candidate = 100;
        }
        if (candidate != note->score) {
            outcome.record.changes.push_back(
                std::make_pair(note->id, note->score));
            note->score = candidate;
        }
    }
    outcome.message = "OK BATCH " +
                      std::to_string(outcome.record.changes.size()) + " " +
                      std::to_string(store.count());
    return outcome;
}
