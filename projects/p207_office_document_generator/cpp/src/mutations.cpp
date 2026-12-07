#include "app.hpp"

namespace mutations {

std::string applyDoc(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return parser::ERR_SYNTAX;
    }
    if (!parser::validId(tokens[1])) {
        return parser::ERR_ID;
    }
    if (!parser::validType(tokens[2])) {
        return parser::ERR_TYPE;
    }
    if (!parser::validTitle(tokens[3])) {
        return parser::ERR_ARG;
    }
    if (store::findDoc(state, tokens[1]) != NULL) {
        return parser::ERR_DUP;
    }
    if (static_cast<int>(state.docs.size()) >= store::MAX_DOCS) {
        return parser::ERR_LIMIT;
    }
    Doc doc;
    doc.id = tokens[1];
    doc.type = tokens[2];
    doc.title = tokens[3];
    doc.style = "NORMAL";
    store::appendDoc(state, doc);
    return "";
}

std::string applyAdd(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 6) {
        return parser::ERR_SYNTAX;
    }
    if (!parser::validId(tokens[1]) || !parser::validId(tokens[2])) {
        return parser::ERR_ID;
    }
    if (!parser::validKind(tokens[3])) {
        return parser::ERR_TYPE;
    }
    int units = 0;
    if (!parser::parseUnits(tokens[4], 1, 9999, units)) {
        return parser::ERR_ARG;
    }
    if (!parser::validTitle(tokens[5])) {
        return parser::ERR_ARG;
    }
    Doc *doc = store::findDoc(state, tokens[1]);
    if (doc == NULL) {
        return parser::ERR_NOENT;
    }
    if (store::findBlock(*doc, tokens[2]) != NULL) {
        return parser::ERR_DUP;
    }
    if (static_cast<int>(doc->blocks.size()) >= store::MAX_BLOCKS) {
        return parser::ERR_LIMIT;
    }
    Block block;
    block.id = tokens[2];
    block.kind = tokens[3];
    block.units = units;
    block.heading = tokens[5];
    doc->blocks.push_back(block);
    return "";
}

std::string applyEdit(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return parser::ERR_SYNTAX;
    }
    if (!parser::validId(tokens[1]) || !parser::validId(tokens[2])) {
        return parser::ERR_ID;
    }
    int units = 0;
    if (!parser::parseUnits(tokens[3], 1, 9999, units)) {
        return parser::ERR_ARG;
    }
    Doc *doc = store::findDoc(state, tokens[1]);
    if (doc == NULL) {
        return parser::ERR_NOENT;
    }
    Block *block = store::findBlock(*doc, tokens[2]);
    if (block == NULL) {
        return parser::ERR_NOENT;
    }
    block->units = units;
    return "";
}

std::string applyDel(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return parser::ERR_SYNTAX;
    }
    if (!parser::validId(tokens[1]) || !parser::validId(tokens[2])) {
        return parser::ERR_ID;
    }
    Doc *doc = store::findDoc(state, tokens[1]);
    if (doc == NULL) {
        return parser::ERR_NOENT;
    }
    for (size_t i = 0; i < doc->blocks.size(); i += 1) {
        if (doc->blocks[i].id == tokens[2]) {
            doc->blocks.erase(doc->blocks.begin() + static_cast<long>(i));
            return "";
        }
    }
    return parser::ERR_NOENT;
}

std::string applyLayout(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return parser::ERR_SYNTAX;
    }
    if (!parser::validId(tokens[1])) {
        return parser::ERR_ID;
    }
    if (!parser::validStyle(tokens[2])) {
        return parser::ERR_TYPE;
    }
    Doc *doc = store::findDoc(state, tokens[1]);
    if (doc == NULL) {
        return parser::ERR_NOENT;
    }
    doc->style = tokens[2];
    return "";
}

std::string applyVerb(const std::string &verb, State &state,
                      const std::vector<std::string> &tokens) {
    if (verb == "DOC") {
        return applyDoc(state, tokens);
    }
    if (verb == "ADD") {
        return applyAdd(state, tokens);
    }
    if (verb == "EDIT") {
        return applyEdit(state, tokens);
    }
    if (verb == "DEL") {
        return applyDel(state, tokens);
    }
    if (verb == "LAYOUT") {
        return applyLayout(state, tokens);
    }
    return parser::ERR_SYNTAX;
}

}
