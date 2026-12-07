#include "app.hpp"

#include <iostream>

static std::vector<std::string> cmdAdd(Store &store, History &hist,
                                       const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() < 7) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    std::string cid;
    std::string category;
    int difficulty = 0;
    int minutes = 0;
    int score = 0;
    bool okId = parseId(tokens[1], &cid);
    bool okCat = parseCategory(tokens[2], &category);
    bool okDiff = parseRange(tokens[3], 1, 5, &difficulty);
    bool okMin = parseRange(tokens[4], 1, 1440, &minutes);
    bool okScore = parseRange(tokens[5], 0, 100, &score);
    std::string title = joinTitle(tokens, 6);
    if (!okId || !okCat) {
        out.push_back("ERR ARG");
        return out;
    }
    if (!okDiff || !okMin || !okScore) {
        out.push_back("ERR ARG");
        return out;
    }
    if (!validateTitle(title)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (store.find(cid) != nullptr) {
        out.push_back("ERR DUP");
        return out;
    }
    if (store.count() >= MAX_CARDS) {
        out.push_back("ERR CAP");
        return out;
    }
    hist.push(store.cards);
    Card card(cid, category, difficulty, minutes, score, title);
    out.push_back(addCard(store, card));
    return out;
}

static std::vector<std::string> cmdUpd(Store &store, History &hist,
                                       const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() < 5) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    std::string cid;
    int difficulty = 0;
    int minutes = 0;
    int score = 0;
    bool okId = parseId(tokens[1], &cid);
    bool okDiff = parseRange(tokens[2], 1, 5, &difficulty);
    bool okMin = parseRange(tokens[3], 1, 1440, &minutes);
    bool okScore = parseRange(tokens[4], 0, 100, &score);
    if (!okId || !okDiff) {
        out.push_back("ERR ARG");
        return out;
    }
    if (!okMin || !okScore) {
        out.push_back("ERR ARG");
        return out;
    }
    std::string title;
    bool hasTitle = false;
    if (tokens.size() >= 6) {
        title = joinTitle(tokens, 5);
        if (!validateTitle(title)) {
            out.push_back("ERR ARG");
            return out;
        }
        hasTitle = true;
    }
    if (store.find(cid) == nullptr) {
        out.push_back("ERR MISSING");
        return out;
    }
    hist.push(store.cards);
    out.push_back(updateCard(store, cid, difficulty, minutes, score,
                             title, hasTitle));
    return out;
}

static std::vector<std::string> cmdDel(Store &store, History &hist,
                                       const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 2) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    std::string cid;
    if (!parseId(tokens[1], &cid)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (store.find(cid) == nullptr) {
        out.push_back("ERR MISSING");
        return out;
    }
    hist.push(store.cards);
    out.push_back(deleteCard(store, cid));
    return out;
}

static std::vector<std::string> cmdTop(Store &store,
                                       const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() < 3 || tokens.size() > 4) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int k = 0;
    if (!parseRange(tokens[1], 1, K_LIMIT, &k)) {
        out.push_back("ERR ARG");
        return out;
    }
    std::string category = tokens[2];
    if (category != "*") {
        if (!parseCategory(tokens[2], &category)) {
            out.push_back("ERR ARG");
            return out;
        }
    }
    int minScore = 0;
    if (tokens.size() == 4) {
        if (!parseRange(tokens[3], 0, 100, &minScore)) {
            out.push_back("ERR ARG");
            return out;
        }
    }
    std::vector<Card> picked = topCards(store, k, category, minScore);
    out.push_back("TOP " + std::to_string(picked.size()));
    for (std::size_t i = 0; i < picked.size(); i += 1) {
        int pos = static_cast<int>(i) + 1;
        const Card &card = picked[i];
        out.push_back("CARD " + std::to_string(pos) + " " + card.cid + " " +
                      std::to_string(card.score) + " " +
                      std::to_string(card.minutes) + " " + card.category);
    }
    return out;
}

static std::vector<std::string> cmdPlan(Store &store,
                                        const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 2) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int budget = 0;
    if (!parseRange(tokens[1], 1, 100000, &budget)) {
        out.push_back("ERR ARG");
        return out;
    }
    Plan plan = buildPlan(store, budget);
    out.push_back("PLAN " + std::to_string(plan.used) + " " +
                  std::to_string(plan.total) + " " +
                  std::to_string(plan.picks.size()));
    for (std::size_t i = 0; i < plan.picks.size(); i += 1) {
        const Card &card = plan.picks[i];
        out.push_back("PICK " + card.cid + " " + std::to_string(card.minutes) +
                      " " + std::to_string(card.score));
    }
    return out;
}

static std::vector<std::string> cmdUndo(Store &store, History &hist,
                                        const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 1) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    std::vector<Card> snapshot;
    if (!hist.pop(&snapshot)) {
        out.push_back("ERR EMPTY");
        return out;
    }
    store.restore(snapshot);
    out.push_back("OK UNDO " + std::to_string(store.count()));
    return out;
}

static std::vector<std::string> dispatch(Store &store, History &hist,
                                         const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    const std::string &cmd = tokens[0];
    if (cmd == "ADD") {
        return cmdAdd(store, hist, tokens);
    }
    if (cmd == "UPD") {
        return cmdUpd(store, hist, tokens);
    }
    if (cmd == "DEL") {
        return cmdDel(store, hist, tokens);
    }
    if (cmd == "TOP") {
        return cmdTop(store, tokens);
    }
    if (cmd == "PLAN") {
        return cmdPlan(store, tokens);
    }
    if (cmd == "STATS") {
        if (tokens.size() != 1) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        return renderStats(store);
    }
    if (cmd == "UNDO") {
        return cmdUndo(store, hist, tokens);
    }
    out.push_back("ERR CMD");
    return out;
}

int runSession() {
    Store store;
    History hist;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> out = dispatch(store, hist, tokens);
        for (std::size_t i = 0; i < out.size(); i += 1) {
            std::cout << out[i] << "\n";
        }
    }
    return 0;
}

int main() {
    return runSession();
}
