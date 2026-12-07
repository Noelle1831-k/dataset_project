#include "app.hpp"

using namespace std;

string format_kingdom(const Kingdom &realm) {
    return "KINGDOM " + realm.kid
        + " score=" + to_string(score_of(realm))
        + " gold=" + to_string(realm.gold)
        + " food=" + to_string(realm.food)
        + " wood=" + to_string(realm.wood)
        + " stone=" + to_string(realm.stone)
        + " turn=" + to_string(realm.turn)
        + " terr=" + to_string(realm.territory)
        + " farm=" + to_string(realm.farms)
        + " mine=" + to_string(realm.mines)
        + " lumber=" + to_string(realm.lumberyards)
        + " barracks=" + to_string(realm.barracks)
        + " wall=" + to_string(realm.walls)
        + " inf=" + to_string(realm.infantry)
        + " arc=" + to_string(realm.archer)
        + " cav=" + to_string(realm.cavalry)
        + " agri=" + to_string(realm.agriculture)
        + " metal=" + to_string(realm.metallurgy)
        + " logi=" + to_string(realm.logistics)
        + " army=" + to_string(realm.army());
}

Lines query_detail(const Store &store, const string &kid) {
    for (size_t i = 0; i < store.realms.size(); ++i) {
        if (store.realms[i].kid == kid) {
            return {format_kingdom(store.realms[i])};
        }
    }
    return {err("NO_KINGDOM")};
}

Lines query_list(const Store &store) {
    Lines lines;
    lines.push_back("LIST " + to_string(store.count()));
    for (size_t i = 0; i < store.realms.size(); ++i) {
        const Kingdom &realm = store.realms[i];
        lines.push_back("KING " + realm.kid + " "
                        + to_string(score_of(realm)) + " "
                        + to_string(realm.territory));
    }
    lines.push_back("END " + to_string(store.count()));
    return lines;
}

Lines query_rank(const Store &store, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return {err("BAD_SYNTAX")};
    }
    long long limit = 0;
    int status = int_in_range(tokens[2], 1, 1000, limit);
    if (status != PARSE_OK) {
        return {err(status_code(status))};
    }
    if (store.count() == 0) {
        return {"TOTAL 0"};
    }
    return rank_lines(store, limit);
}

Lines dispatch_query(const Store &store, const vector<string> &tokens) {
    if (tokens.size() == 2) {
        string sub = keyword(tokens[1]);
        if (sub == "stats") {
            return {format_stats(store)};
        }
        if (sub == "list") {
            return query_list(store);
        }
        return query_detail(store, tokens[1]);
    }
    if (tokens.size() == 3 && keyword(tokens[1]) == "rank") {
        return query_rank(store, tokens);
    }
    return {err("BAD_SYNTAX")};
}
