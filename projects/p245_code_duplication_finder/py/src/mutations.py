"""State transitions for creating, updating, and deleting blocks."""

import history
import store


def make_block(block_id, file_name, line_no, tokens):
    return {
        "id": block_id,
        "file": file_name,
        "line": line_no,
        "tokens": list(tokens),
    }


def add_block(store_state, block_id, file_name, line_no, tokens):
    if store.find_block(store_state, block_id) is not None:
        return "ERR DUP_ID"
    block = make_block(block_id, file_name, line_no, tokens)
    if not store.insert_block(store_state, block):
        return "ERR CAPACITY"
    history.record(store_state, store.ADD, block)
    return None


def update_block(store_state, block_id, file_name, line_no, tokens):
    old = store.find_block(store_state, block_id)
    if old is None:
        return "ERR NOT_FOUND"
    changed = make_block(block_id, file_name, line_no, tokens)
    history.record(store_state, store.UPDATE, old)
    store.replace_block(store_state, changed)
    return None


def delete_block(store_state, block_id):
    old = store.find_block(store_state, block_id)
    if old is None:
        return "ERR NOT_FOUND"
    saved = store.clone_block(old)
    store.remove_block(store_state, block_id)
    history.record(store_state, store.DELETE, saved)
    return None
