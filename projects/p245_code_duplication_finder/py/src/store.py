"""Active code-block store, capacity checks, and history stack."""

MAX_BLOCKS = 256
MAX_HISTORY = 100
ADD = "ADD"
UPDATE = "UPDATE"
DELETE = "DELETE"


def new_store():
    return {"blocks": {}, "history": []}


def clone_block(block):
    return {
        "id": block["id"],
        "file": block["file"],
        "line": block["line"],
        "tokens": list(block["tokens"]),
    }


def block_count(store):
    return len(store["blocks"])


def find_block(store, block_id):
    return store["blocks"].get(block_id)


def insert_block(store, block):
    if len(store["blocks"]) >= MAX_BLOCKS:
        return False
    store["blocks"][block["id"]] = block
    return True


def remove_block(store, block_id):
    if block_id not in store["blocks"]:
        return False
    del store["blocks"][block_id]
    return True


def replace_block(store, block):
    store["blocks"][block["id"]] = block
    return True


def blocks_by_id(store):
    return [store["blocks"][key] for key in sorted(store["blocks"])]
