#include "app.hpp"

#include <iostream>

typedef std::vector<std::string> (*Handler)(Store &, History &,
                                           const std::vector<std::string> &);

static std::vector<std::string> fail(const std::string &code) {
    return std::vector<std::string>(1, code);
}

static std::vector<std::string> cmd_add(Store &store, History &history,
                                        const std::vector<std::string> &args) {
    if (args.size() != 5) {
        return fail("ERR SYNTAX");
    }
    if (!is_id(args[0])) {
        return fail("ERR ID");
    }
    if (!is_lang(args[1])) {
        return fail("ERR LANG");
    }
    if (!is_word(args[2], 2, 24)) {
        return fail("ERR WORD");
    }
    if (!is_group(args[3])) {
        return fail("ERR GROUP");
    }
    if (!is_word(args[4], 1, 24)) {
        return fail("ERR WORD");
    }
    Frame frame;
    const std::string err = add_verb(store, args[0], args[1], args[2], args[3], args[4], frame);
    if (!err.empty()) {
        return fail(err);
    }
    history.record(frame);
    return std::vector<std::string>(1, "OK ADD " + args[0]);
}

static std::vector<std::string> cmd_set(Store &store, History &history,
                                        const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return fail("ERR SYNTAX");
    }
    if (!is_id(args[0])) {
        return fail("ERR ID");
    }
    const std::string &key = args[1];
    const std::string &value = args[2];
    if (!is_key(key)) {
        return fail("ERR KEY");
    }
    if (key == "group") {
        if (!is_group(value)) {
            return fail("ERR GROUP");
        }
    } else if (key == "inf") {
        if (!is_word(value, 2, 24)) {
            return fail("ERR WORD");
        }
    } else if (!is_word(value, 1, 24)) {
        return fail("ERR WORD");
    }
    Frame frame;
    const std::string err = set_field(store, args[0], key, value, frame);
    if (!err.empty()) {
        return fail(err);
    }
    history.record(frame);
    return std::vector<std::string>(1, "OK SET " + args[0] + " " + key);
}

static std::vector<std::string> cmd_ovr(Store &store, History &history,
                                        const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return fail("ERR SYNTAX");
    }
    if (!is_id(args[0])) {
        return fail("ERR ID");
    }
    if (!is_tense(args[1])) {
        return fail("ERR TENSE");
    }
    if (!is_person(args[2])) {
        return fail("ERR PERSON");
    }
    if (!is_word(args[3], 1, 24)) {
        return fail("ERR WORD");
    }
    Frame frame;
    const std::string err = set_override(store, args[0], args[1], args[2], args[3], frame);
    if (!err.empty()) {
        return fail(err);
    }
    history.record(frame);
    return std::vector<std::string>(1, "OK OVR " + args[0] + " " + args[1] + " " + args[2]);
}

static std::vector<std::string> cmd_del(Store &store, History &history,
                                        const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return fail("ERR SYNTAX");
    }
    if (!is_id(args[0])) {
        return fail("ERR ID");
    }
    Frame frame;
    const std::string err = delete_verb(store, args[0], frame);
    if (!err.empty()) {
        return fail(err);
    }
    history.record(frame);
    return std::vector<std::string>(1, "OK DEL " + args[0]);
}

static std::vector<std::string> cmd_undo(Store &store, History &history,
                                         const std::vector<std::string> &args) {
    if (!args.empty()) {
        return fail("ERR SYNTAX");
    }
    Frame frame;
    if (!history.undo(store, frame)) {
        return fail("ERR NO_UNDO");
    }
    return std::vector<std::string>(1, "OK UNDO " + frame.op + " " + frame.id);
}

static std::vector<std::string> cmd_conj(Store &store, History &,
                                         const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return fail("ERR SYNTAX");
    }
    if (!is_id(args[0])) {
        return fail("ERR ID");
    }
    if (!is_tense(args[1])) {
        return fail("ERR TENSE");
    }
    if (!is_person(args[2])) {
        return fail("ERR PERSON");
    }
    const Verb *verb = store.find(args[0]);
    if (verb == NULL) {
        return fail("ERR NOTFOUND");
    }
    std::string form;
    if (!resolve_form(*verb, args[1], args[2], form)) {
        return fail("ERR ARG");
    }
    return std::vector<std::string>(1, "FORM " + args[0] + " " + args[1] + " " + args[2] + " " + form);
}

static std::vector<std::string> cmd_list(Store &store, History &,
                                         const std::vector<std::string> &args) {
    if (args.size() < 2 || args.size() > 3) {
        return fail("ERR SYNTAX");
    }
    if (args[0] != "*" && !is_lang(args[0])) {
        return fail("ERR LANG");
    }
    if (args[1] != "*" && !is_group(args[1])) {
        return fail("ERR GROUP");
    }
    std::string prefix;
    if (args.size() == 3) {
        prefix = args[2];
        if (!is_word(prefix, 1, 24)) {
            return fail("ERR WORD");
        }
    }
    const std::vector<Verb> rows = filter_verbs(store, args[0], args[1], prefix);
    std::vector<std::string> lines;
    lines.push_back("COUNT " + std::to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); i += 1) {
        lines.push_back(rows[i].vid + " " + rows[i].lang + " " + rows[i].inf + " " +
                        rows[i].group + " " + rows[i].stem);
    }
    return lines;
}

static std::vector<std::string> cmd_rank(Store &store, History &,
                                         const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return fail("ERR SYNTAX");
    }
    if (!is_tense(args[0])) {
        return fail("ERR TENSE");
    }
    if (!is_person(args[1])) {
        return fail("ERR PERSON");
    }
    int k = 0;
    if (!parse_range(args[2], 1, 100, k)) {
        return fail("ERR ARG");
    }
    const std::vector<RankRow> rows = rank_verbs(store, args[0], args[1], k);
    std::vector<std::string> lines;
    lines.push_back("RANKED " + std::to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); i += 1) {
        lines.push_back(std::to_string(i + 1) + " " + rows[i].vid + " " +
                        std::to_string(rows[i].score) + " " + rows[i].form);
    }
    return lines;
}

static std::vector<std::string> cmd_stats(Store &store, History &,
                                          const std::vector<std::string> &args) {
    if (args.size() > 1) {
        return fail("ERR SYNTAX");
    }
    std::string lang = "*";
    if (args.size() == 1) {
        lang = args[0];
        if (lang != "*" && !is_lang(lang)) {
            return fail("ERR LANG");
        }
    }
    return render(store, lang);
}

static const std::map<std::string, Handler> ROUTES = {
    {"ADD", cmd_add},
    {"SET", cmd_set},
    {"OVR", cmd_ovr},
    {"DEL", cmd_del},
    {"UNDO", cmd_undo},
    {"CONJ", cmd_conj},
    {"LIST", cmd_list},
    {"RANK", cmd_rank},
    {"STATS", cmd_stats},
};

int main(void) {
    Store store;
    History history;
    std::string line;
    std::ios::sync_with_stdio(false);
    while (std::getline(std::cin, line)) {
        const std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        const std::vector<std::string> args(tokens.begin() + 1, tokens.end());
        std::vector<std::string> out;
        const std::map<std::string, Handler>::const_iterator it = ROUTES.find(tokens[0]);
        if (it == ROUTES.end()) {
            out = fail("ERR SYNTAX");
        } else {
            Handler handler = it->second;
            out = handler(store, history, args);
        }
        for (size_t i = 0; i < out.size(); i += 1) {
            std::cout << out[i] << "\n";
        }
    }
    return 0;
}
