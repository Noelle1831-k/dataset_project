#include "app.h"

const char *apply_doc(State *state, char tokens[][MAX_TOKEN], int count) {
    if (count != 4) {
        return ERR_SYNTAX;
    }
    if (!valid_id(tokens[1])) {
        return ERR_ID;
    }
    if (!valid_type(tokens[2])) {
        return ERR_TYPE;
    }
    if (!valid_title(tokens[3])) {
        return ERR_ARG;
    }
    if (find_doc(state, tokens[1]) != NULL) {
        return ERR_DUP;
    }
    if (state->doc_count >= MAX_DOCS) {
        return ERR_LIMIT;
    }
    Doc doc;
    memset(&doc, 0, sizeof(Doc));
    copy_text(doc.id, tokens[1], MAX_ID);
    copy_text(doc.type, tokens[2], MAX_TYPE);
    copy_text(doc.title, tokens[3], MAX_TITLE);
    copy_text(doc.style, "NORMAL", MAX_STYLE);
    doc.block_count = 0;
    append_doc(state, &doc);
    return NULL;
}

const char *apply_add(State *state, char tokens[][MAX_TOKEN], int count) {
    if (count != 6) {
        return ERR_SYNTAX;
    }
    if (!valid_id(tokens[1]) || !valid_id(tokens[2])) {
        return ERR_ID;
    }
    if (!valid_kind(tokens[3])) {
        return ERR_TYPE;
    }
    int units = 0;
    if (!parse_units(tokens[4], 1, 9999, &units)) {
        return ERR_ARG;
    }
    if (!valid_title(tokens[5])) {
        return ERR_ARG;
    }
    Doc *doc = find_doc(state, tokens[1]);
    if (doc == NULL) {
        return ERR_NOENT;
    }
    if (find_block(doc, tokens[2]) != NULL) {
        return ERR_DUP;
    }
    if (doc->block_count >= MAX_BLOCKS) {
        return ERR_LIMIT;
    }
    Block *block = &doc->blocks[doc->block_count];
    memset(block, 0, sizeof(Block));
    copy_text(block->id, tokens[2], MAX_ID);
    copy_text(block->kind, tokens[3], MAX_KIND);
    block->units = units;
    copy_text(block->heading, tokens[5], MAX_TITLE);
    doc->block_count += 1;
    return NULL;
}

const char *apply_edit(State *state, char tokens[][MAX_TOKEN], int count) {
    if (count != 4) {
        return ERR_SYNTAX;
    }
    if (!valid_id(tokens[1]) || !valid_id(tokens[2])) {
        return ERR_ID;
    }
    int units = 0;
    if (!parse_units(tokens[3], 1, 9999, &units)) {
        return ERR_ARG;
    }
    Doc *doc = find_doc(state, tokens[1]);
    if (doc == NULL) {
        return ERR_NOENT;
    }
    Block *block = find_block(doc, tokens[2]);
    if (block == NULL) {
        return ERR_NOENT;
    }
    block->units = units;
    return NULL;
}

const char *apply_del(State *state, char tokens[][MAX_TOKEN], int count) {
    if (count != 3) {
        return ERR_SYNTAX;
    }
    if (!valid_id(tokens[1]) || !valid_id(tokens[2])) {
        return ERR_ID;
    }
    Doc *doc = find_doc(state, tokens[1]);
    if (doc == NULL) {
        return ERR_NOENT;
    }
    int index = -1;
    int i = 0;
    while (i < doc->block_count) {
        if (strcmp(doc->blocks[i].id, tokens[2]) == 0) {
            index = i;
            break;
        }
        i += 1;
    }
    if (index < 0) {
        return ERR_NOENT;
    }
    int j = index;
    while (j < doc->block_count - 1) {
        doc->blocks[j] = doc->blocks[j + 1];
        j += 1;
    }
    doc->block_count -= 1;
    return NULL;
}

const char *apply_layout(State *state, char tokens[][MAX_TOKEN], int count) {
    if (count != 3) {
        return ERR_SYNTAX;
    }
    if (!valid_id(tokens[1])) {
        return ERR_ID;
    }
    if (!valid_style(tokens[2])) {
        return ERR_TYPE;
    }
    Doc *doc = find_doc(state, tokens[1]);
    if (doc == NULL) {
        return ERR_NOENT;
    }
    copy_text(doc->style, tokens[2], MAX_STYLE);
    return NULL;
}

const char *apply_verb(State *state, const char *verb, char tokens[][MAX_TOKEN], int count) {
    if (strcmp(verb, "DOC") == 0) {
        return apply_doc(state, tokens, count);
    }
    if (strcmp(verb, "ADD") == 0) {
        return apply_add(state, tokens, count);
    }
    if (strcmp(verb, "EDIT") == 0) {
        return apply_edit(state, tokens, count);
    }
    if (strcmp(verb, "DEL") == 0) {
        return apply_del(state, tokens, count);
    }
    if (strcmp(verb, "LAYOUT") == 0) {
        return apply_layout(state, tokens, count);
    }
    return ERR_SYNTAX;
}
