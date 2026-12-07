#include "app.hpp"

#include <iostream>
#include <sstream>

using namespace std;

static void require_arity(const vector<string> &tokens, size_t expected) {
    require_count(tokens, expected);
}

static vector<string> execute(const vector<string> &tokens, Store &store, History &journal) {
    vector<string> lines;
    if (tokens.empty()) {
        return lines;
    }
    const string &command = tokens[0];
    if (command == "INIT") {
        require_arity(tokens, 1);
        store.clear();
        journal.clear();
        lines.push_back("OK INIT");
        return lines;
    }
    if (command == "ADD") {
        require_arity(tokens, 6);
        Skill skill = create_skill(store, journal, tokens);
        int score = difficulty(skill);
        char buffer[96];
        snprintf(buffer, sizeof(buffer), "OK ADD %d %d %s", skill.id, score, tier_for(score).c_str());
        lines.push_back(string(buffer));
        return lines;
    }
    if (command == "UPDATE") {
        require_arity(tokens, 5);
        Skill old;
        Skill fresh = update_skill(store, journal, tokens, old);
        int score = difficulty(fresh);
        char buffer[96];
        snprintf(buffer, sizeof(buffer), "OK UPDATE %d %d %s", fresh.id, score, tier_for(score).c_str());
        lines.push_back(string(buffer));
        return lines;
    }
    if (command == "DEL") {
        require_arity(tokens, 2);
        Skill removed = delete_skill(store, journal, tokens);
        char buffer[96];
        snprintf(buffer, sizeof(buffer), "OK DEL %d", removed.id);
        lines.push_back(string(buffer));
        return lines;
    }
    if (command == "EVAL") {
        require_arity(tokens, 2);
        int skill_id = parse_positive(tokens[1]);
        Skill skill;
        if (!store.get(skill_id, skill)) {
            throw CommandError{"ERR NOT_FOUND"};
        }
        int score = difficulty(skill);
        char buffer[96];
        snprintf(buffer, sizeof(buffer), "EVAL %d %d %s", skill_id, score, tier_for(score).c_str());
        lines.push_back(string(buffer));
        return lines;
    }
    if (command == "STATE") {
        require_arity(tokens, 2);
        int skill_id = parse_positive(tokens[1]);
        Skill skill;
        if (!store.get(skill_id, skill)) {
            throw CommandError{"ERR NOT_FOUND"};
        }
        int score = difficulty(skill);
        char buffer[160];
        snprintf(buffer, sizeof(buffer), "STATE %d %s %d %d %d %d %s", skill_id, skill.name.c_str(), skill.attr, skill.complexity, skill.progression, score, tier_for(score).c_str());
        lines.push_back(string(buffer));
        return lines;
    }
    if (command == "QUERY") {
        require_arity(tokens, 2);
        string wanted = parse_tier(tokens[1]);
        vector<Skill> found = query_tier(store, wanted);
        char buffer[96];
        snprintf(buffer, sizeof(buffer), "QUERY %d", static_cast<int>(found.size()));
        lines.push_back(string(buffer));
        for (size_t index = 0; index < found.size(); index++) {
            int score = difficulty(found[index]);
            snprintf(buffer, sizeof(buffer), "ITEM %d %s %d %s", found[index].id, found[index].name.c_str(), score, tier_for(score).c_str());
            lines.push_back(string(buffer));
        }
        return lines;
    }
    if (command == "RANK") {
        require_arity(tokens, 2);
        int limit = parse_positive(tokens[1]);
        vector<RankRow> rows = position_rows(store, limit);
        char buffer[160];
        snprintf(buffer, sizeof(buffer), "RANK %d", static_cast<int>(rows.size()));
        lines.push_back(string(buffer));
        for (size_t index = 0; index < rows.size(); index++) {
            snprintf(buffer, sizeof(buffer), "RANK %d %d %s %d %s", rows[index].position, rows[index].skill.id, rows[index].skill.name.c_str(), rows[index].score, rows[index].tier.c_str());
            lines.push_back(string(buffer));
        }
        return lines;
    }
    if (command == "STATS") {
        require_arity(tokens, 1);
        Stats values = statistics(store);
        char buffer[256];
        snprintf(buffer, sizeof(buffer), "STATS %d %d %d %d %d %d %d %d %d %d", values.count, values.average, values.minimum, values.maximum, values.median, values.tiers[0], values.tiers[1], values.tiers[2], values.tiers[3], values.tiers[4]);
        lines.push_back(string(buffer));
        return lines;
    }
    if (command == "UNDO") {
        require_arity(tokens, 1);
        string kind;
        int skill_id = 0;
        if (!journal.undo(store, kind, skill_id)) {
            throw CommandError{"ERR EMPTY"};
        }
        char buffer[96];
        snprintf(buffer, sizeof(buffer), "OK UNDO %s %d", kind.c_str(), skill_id);
        lines.push_back(string(buffer));
        return lines;
    }
    if (command == "QUIT") {
        require_arity(tokens, 1);
        return vector<string>();
    }
    throw CommandError{"ERR CMD"};
}

int main(void) {
    Store store;
    History journal;
    string raw;
    while (getline(cin, raw)) {
        string line = trim_line(raw);
        if (line.empty()) {
            continue;
        }
        vector<string> tokens = split_line(line);
        bool quit = false;
        try {
            vector<string> result = execute(tokens, store, journal);
            if (tokens.size() > 0 && tokens[0] == "QUIT") {
                quit = true;
            }
            for (size_t index = 0; index < result.size(); index++) {
                cout << result[index] << '\n';
            }
        } catch (const CommandError &error) {
            cout << error.code << '\n';
        }
        if (quit) {
            break;
        }
    }
    return 0;
}
