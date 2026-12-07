"""State transitions for documents and their content blocks."""

from parser import (ERR_ARG, ERR_DUP, ERR_ID, ERR_LIMIT, ERR_NOENT,
                    ERR_SYNTAX, ERR_TYPE, is_plain_int, is_valid_id,
                    is_valid_kind, is_valid_style, is_valid_title,
                    is_valid_type)
import store


def apply_doc(state, tokens):
    if len(tokens) != 4:
        return ERR_SYNTAX
    doc_id = tokens[1]
    doc_type = tokens[2]
    title = tokens[3]
    if not is_valid_id(doc_id):
        return ERR_ID
    if not is_valid_type(doc_type):
        return ERR_TYPE
    if not is_valid_title(title):
        return ERR_ARG
    if store.find_doc(state, doc_id) is not None:
        return ERR_DUP
    if len(state["order"]) >= store.MAX_DOCS:
        return ERR_LIMIT
    store.append_doc(state, {"id": doc_id, "type": doc_type, "title": title,
                             "style": "NORMAL", "blocks": []})
    return None


def apply_add(state, tokens):
    if len(tokens) != 6:
        return ERR_SYNTAX
    doc_id = tokens[1]
    sec_id = tokens[2]
    kind = tokens[3]
    heading = tokens[5]
    if not is_valid_id(doc_id) or not is_valid_id(sec_id):
        return ERR_ID
    if not is_valid_kind(kind):
        return ERR_TYPE
    units = is_plain_int(tokens[4], 1, 9999)
    if units is None:
        return ERR_ARG
    if not is_valid_title(heading):
        return ERR_ARG
    doc = store.find_doc(state, doc_id)
    if doc is None:
        return ERR_NOENT
    if store.find_block(doc, sec_id) is not None:
        return ERR_DUP
    if len(doc["blocks"]) >= store.MAX_BLOCKS:
        return ERR_LIMIT
    doc["blocks"].append({"id": sec_id, "kind": kind,
                          "units": units, "heading": heading})
    return None


def apply_edit(state, tokens):
    if len(tokens) != 4:
        return ERR_SYNTAX
    doc_id = tokens[1]
    sec_id = tokens[2]
    if not is_valid_id(doc_id) or not is_valid_id(sec_id):
        return ERR_ID
    units = is_plain_int(tokens[3], 1, 9999)
    if units is None:
        return ERR_ARG
    doc = store.find_doc(state, doc_id)
    if doc is None:
        return ERR_NOENT
    block = store.find_block(doc, sec_id)
    if block is None:
        return ERR_NOENT
    block["units"] = units
    return None


def apply_del(state, tokens):
    if len(tokens) != 3:
        return ERR_SYNTAX
    doc_id = tokens[1]
    sec_id = tokens[2]
    if not is_valid_id(doc_id) or not is_valid_id(sec_id):
        return ERR_ID
    doc = store.find_doc(state, doc_id)
    if doc is None:
        return ERR_NOENT
    block = store.find_block(doc, sec_id)
    if block is None:
        return ERR_NOENT
    doc["blocks"].remove(block)
    return None


def apply_layout(state, tokens):
    if len(tokens) != 3:
        return ERR_SYNTAX
    doc_id = tokens[1]
    style = tokens[2]
    if not is_valid_id(doc_id):
        return ERR_ID
    if not is_valid_style(style):
        return ERR_TYPE
    doc = store.find_doc(state, doc_id)
    if doc is None:
        return ERR_NOENT
    doc["style"] = style
    return None


MUTATORS = {"DOC": apply_doc, "ADD": apply_add, "EDIT": apply_edit,
            "DEL": apply_del, "LAYOUT": apply_layout}
