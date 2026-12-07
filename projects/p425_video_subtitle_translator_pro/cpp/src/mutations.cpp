#include "app.hpp"

static const char *LEX_EN[12] = {"the", "and", "is", "to", "of", "you", "we", "this", "that", "with", "for", "from"};
static const char *LEX_ES[12] = {"el", "y", "es", "a", "de", "tu", "nos", "este", "ese", "con", "para", "desde"};
static const char *LEX_FR[12] = {"le", "et", "est", "a", "de", "tu", "nous", "ce", "cette", "avec", "pour", "depuis"};
static const char *LEX_DE[12] = {"der", "und", "ist", "zu", "von", "du", "wir", "dies", "das", "mit", "fur", "aus"};

int hash_word(const string &word) {
    int acc = 7;
    for (size_t i = 0; i < word.size(); i += 1) {
        acc = (acc * 31 + (int)word[i]) % 1000009;
    }
    return acc;
}

string translate_text(const string &text, const string &dst) {
    const char **lex = LEX_EN;
    if (dst == "es") {
        lex = LEX_ES;
    } else if (dst == "fr") {
        lex = LEX_FR;
    } else if (dst == "de") {
        lex = LEX_DE;
    }
    string out;
    size_t pos = 0;
    bool first = true;
    while (pos <= text.size()) {
        size_t stop = text.find(' ', pos);
        if (stop == string::npos) {
            stop = text.size();
        }
        string word = text.substr(pos, stop - pos);
        int acc = hash_word(word);
        int slot = (acc + (int)word.size()) % 12;
        if (!first) {
            out += " ";
        }
        out += lex[slot];
        first = false;
        if (stop >= text.size()) {
            break;
        }
        pos = stop + 1;
    }
    return out;
}

vector<string> do_setup(AppState &state, const vector<string> &args) {
    if (args.size() != 4) {
        return err_line("ARGC");
    }
    if (!valid_id(args[0])) {
        return err_line("BAD_ID");
    }
    if (!valid_lang(args[1]) || !valid_lang(args[2])) {
        return err_line("LANG");
    }
    long long dur = 0;
    if (!parse_int(args[3], dur)) {
        return err_line("NUM");
    }
    if (dur <= 0 || dur > 3600000LL) {
        return err_line("RANGE");
    }
    if (lookup(state, args[0]) != NULL) {
        return err_line("DUP_VIDEO");
    }
    if (state.videos.size() >= 32) {
        return err_line("LIMIT");
    }
    create_video(state, args[0], args[1], args[2], (int)dur);
    vector<string> lines;
    lines.push_back("OK SETUP " + args[0] + " " + args[1] + " " + args[2] + " " + to_string(dur));
    return lines;
}

vector<string> do_add(AppState &state, const vector<string> &args) {
    if (args.size() < 5) {
        return err_line("ARGC");
    }
    if (!valid_id(args[0])) {
        return err_line("BAD_ID");
    }
    Video *video = lookup(state, args[0]);
    if (video == NULL) {
        return err_line("NO_VIDEO");
    }
    int index = 0;
    if (!parse_index(args[1], index)) {
        return err_line("NUM");
    }
    long long start = 0;
    long long end = 0;
    if (!parse_int(args[2], start) || !parse_int(args[3], end)) {
        return err_line("NUM");
    }
    string text;
    if (!parse_text(args, 4, text)) {
        return err_line("TEXT");
    }
    if (start < 0 || end <= start || end > video->dur) {
        return err_line("RANGE");
    }
    if (video->find(index) != NULL) {
        return err_line("DUP_INDEX");
    }
    if (video->count() >= 256) {
        return err_line("LIMIT");
    }
    Cue cue(index, (int)start, (int)end, text, "", "raw");
    insert_cue(*video, cue);
    Record record;
    record.op = "ADD";
    record.vid = video->vid;
    record.after.push_back(snapshot(cue));
    push_record(state, record);
    vector<string> lines;
    lines.push_back("OK ADD " + video->vid + " " + to_string(index));
    return lines;
}

vector<string> do_trans(AppState &state, const vector<string> &args) {
    if (args.size() < 3) {
        return err_line("ARGC");
    }
    if (!valid_id(args[0])) {
        return err_line("BAD_ID");
    }
    Video *video = lookup(state, args[0]);
    if (video == NULL) {
        return err_line("NO_VIDEO");
    }
    int index = 0;
    if (!parse_index(args[1], index)) {
        return err_line("NUM");
    }
    Cue *cue = video->find(index);
    if (cue == NULL) {
        return err_line("NO_CUE");
    }
    string text;
    if (!parse_text(args, 2, text)) {
        return err_line("TEXT");
    }
    Record record;
    record.op = "TRANS";
    record.vid = video->vid;
    record.before.push_back(snapshot(*cue));
    cue->trans = text;
    cue->status = "manual";
    record.after.push_back(snapshot(*cue));
    push_record(state, record);
    vector<string> lines;
    lines.push_back("OK TRANS " + video->vid + " " + to_string(index) + " manual");
    return lines;
}

vector<string> do_edit(AppState &state, const vector<string> &args) {
    if (args.size() != 4) {
        return err_line("ARGC");
    }
    if (!valid_id(args[0])) {
        return err_line("BAD_ID");
    }
    Video *video = lookup(state, args[0]);
    if (video == NULL) {
        return err_line("NO_VIDEO");
    }
    int index = 0;
    if (!parse_index(args[1], index)) {
        return err_line("NUM");
    }
    Cue *cue = video->find(index);
    if (cue == NULL) {
        return err_line("NO_CUE");
    }
    long long start = 0;
    long long end = 0;
    if (!parse_int(args[2], start) || !parse_int(args[3], end)) {
        return err_line("NUM");
    }
    if (start < 0 || end <= start || end > video->dur) {
        return err_line("RANGE");
    }
    Record record;
    record.op = "EDIT";
    record.vid = video->vid;
    record.before.push_back(snapshot(*cue));
    cue->start = (int)start;
    cue->end = (int)end;
    record.after.push_back(snapshot(*cue));
    push_record(state, record);
    vector<string> lines;
    lines.push_back("OK EDIT " + video->vid + " " + to_string(index) + " " + to_string(start) + " " + to_string(end));
    return lines;
}

vector<string> do_del(AppState &state, const vector<string> &args) {
    if (args.size() != 2) {
        return err_line("ARGC");
    }
    if (!valid_id(args[0])) {
        return err_line("BAD_ID");
    }
    Video *video = lookup(state, args[0]);
    if (video == NULL) {
        return err_line("NO_VIDEO");
    }
    int index = 0;
    if (!parse_index(args[1], index)) {
        return err_line("NUM");
    }
    Cue *cue = video->find(index);
    if (cue == NULL) {
        return err_line("NO_CUE");
    }
    Record record;
    record.op = "DEL";
    record.vid = video->vid;
    record.before.push_back(snapshot(*cue));
    remove_cue(*video, index);
    push_record(state, record);
    vector<string> lines;
    lines.push_back("OK DEL " + video->vid + " " + to_string(index));
    return lines;
}

vector<string> do_auto(AppState &state, const vector<string> &args) {
    if (args.size() != 1) {
        return err_line("ARGC");
    }
    if (!valid_id(args[0])) {
        return err_line("BAD_ID");
    }
    Video *video = lookup(state, args[0]);
    if (video == NULL) {
        return err_line("NO_VIDEO");
    }
    Record record;
    record.op = "AUTO";
    record.vid = video->vid;
    vector<Cue *> rows = video->sorted_cues();
    for (size_t i = 0; i < rows.size(); i += 1) {
        Cue *cue = rows[i];
        if (cue->status != "raw") {
            continue;
        }
        record.before.push_back(snapshot(*cue));
        cue->trans = translate_text(cue->text, video->dst);
        cue->status = "auto";
        record.after.push_back(snapshot(*cue));
    }
    if (!record.before.empty()) {
        push_record(state, record);
    }
    vector<string> lines;
    lines.push_back("OK AUTO " + video->vid + " " + to_string((int)record.before.size()));
    return lines;
}
