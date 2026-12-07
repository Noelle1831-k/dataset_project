#include "app.hpp"

bool char_matches(const Character &ch, const std::string &race,
                  const std::string &klass) {
    if (!race.empty() && ch.race != race) {
        return false;
    }
    if (!klass.empty() && ch.klass != klass) {
        return false;
    }
    return true;
}

void cmd_get(Store &store, const std::vector<std::string> &args,
             std::vector<std::string> &out) {
    if (args.size() != 1) {
        out.push_back("ERR ARGS");
        return;
    }
    if (!is_word_tok(args[0], 16)) {
        out.push_back("ERR ARGS");
        return;
    }
    Character *ch = store.lookup(args[0]);
    if (ch == NULL) {
        out.push_back("ERR NOTFOUND");
        return;
    }
    long long score = char_score(*ch);
    long long power = char_power(*ch);
    std::string row = "CHAR " + ch->cid + " " + ch->name + " " + ch->race;
    row += " " + ch->klass + " " + std::to_string(ch->level);
    row += " " + std::to_string(ch->strv) + " " + std::to_string(ch->dexv);
    row += " " + std::to_string(ch->intv) + " " + std::to_string(ch->vitv);
    row += " " + std::to_string(score) + " " + std::to_string(power);
    row += " " + std::to_string(ch->equipped.size());
    row += " " + std::to_string(store.points);
    out.push_back(row);
}

void cmd_list(Store &store, const std::vector<std::string> &args,
              std::vector<std::string> &out) {
    std::string race = "";
    std::string klass = "";
    if (args.size() == 1) {
        if (race_index(args[0]) >= 0) {
            race = args[0];
        } else if (class_index(args[0]) >= 0) {
            klass = args[0];
        } else {
            out.push_back("ERR ARGS");
            return;
        }
    } else if (args.size() == 2) {
        if (race_index(args[0]) < 0 || class_index(args[1]) < 0) {
            out.push_back("ERR ARGS");
            return;
        }
        race = args[0];
        klass = args[1];
    } else if (args.size() > 2) {
        out.push_back("ERR ARGS");
        return;
    }
    int listed = 0;
    std::vector<std::string> rows;
    for (size_t i = 0; i < store.items.size(); i += 1) {
        const Character &ch = store.items[i];
        if (!char_matches(ch, race, klass)) {
            continue;
        }
        listed += 1;
        std::string row = "ROW " + ch.cid + " " + std::to_string(char_score(ch));
        row += " " + std::to_string(char_power(ch));
        row += " " + std::to_string(ch.level);
        rows.push_back(row);
    }
    out.push_back("LIST " + std::to_string(listed));
    for (size_t i = 0; i < rows.size(); i += 1) {
        out.push_back(rows[i]);
    }
}
