from store import drop_row, put_row


def history_depth(stack):
    return len(stack)


def push_record(stack, record):
    if record is not None:
        stack.append(record)


def apply_inverse(store, record):
    ident = record["id"]
    op = record["op"]
    if op == "ADD":
        drop_row(store, ident)
    elif op == "UPDATE":
        put_row(store, record["prev"])
    elif op == "DELETE":
        put_row(store, record["prev"])


def undo_last(store, stack):
    if not stack:
        return None
    record = stack.pop()
    apply_inverse(store, record)
    return record
