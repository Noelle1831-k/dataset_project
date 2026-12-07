#include "app.hpp"

namespace store {

int blockCost(const std::string &kind, int units) {
    if (kind == "TEXT") {
        return units * 2;
    }
    if (kind == "TABLE") {
        return units * 4 + 6;
    }
    return units * 5;
}

int docCost(const Doc &doc) {
    int total = 0;
    for (size_t i = 0; i < doc.blocks.size(); i += 1) {
        total += blockCost(doc.blocks[i].kind, doc.blocks[i].units);
    }
    return total;
}

int docScore(const Doc &doc) {
    int bonus = 0;
    if (doc.type == "LETTER") {
        bonus = 5;
    } else if (doc.type == "MEMO") {
        bonus = 10;
    } else if (doc.type == "REPORT") {
        bonus = 15;
    } else if (doc.type == "SLIDES") {
        bonus = 20;
    }
    int total = docCost(doc);
    return total * 10 + static_cast<int>(doc.blocks.size()) * 7 + bonus +
           static_cast<int>(doc.title.size()) * 2;
}

int pageCapacity(const Doc &doc) {
    if (doc.style == "COMPACT") {
        return 150;
    }
    if (doc.style == "WIDE") {
        return 96;
    }
    return 120;
}

Doc *findDoc(State &state, const std::string &id) {
    for (size_t i = 0; i < state.docs.size(); i += 1) {
        if (state.docs[i].id == id) {
            return &state.docs[i];
        }
    }
    return NULL;
}

Block *findBlock(Doc &doc, const std::string &id) {
    for (size_t i = 0; i < doc.blocks.size(); i += 1) {
        if (doc.blocks[i].id == id) {
            return &doc.blocks[i];
        }
    }
    return NULL;
}

void appendDoc(State &state, const Doc &doc) {
    state.docs.push_back(doc);
}

}
