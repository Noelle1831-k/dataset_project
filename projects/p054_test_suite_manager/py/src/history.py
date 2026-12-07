"""Undo stack: forward actions are recorded, undo replays the inverse transition."""

HISTORY_LIMIT = 500


def push(hist, record):
    """Append an undo record and keep the stack bounded."""
    hist.append(record)
    while len(hist) > HISTORY_LIMIT:
        hist.pop(0)
    return len(hist)


def kind_of(record):
    return record.get("op", "")


def cmd_undo(st, hist, toks):
    if len(toks) != 1:
        return ["ERR ARG"]
    if len(hist) == 0:
        return ["ERR EMPTY"]
    record = hist.pop()
    op = kind_of(record)
    if op == "SUITE":
        st.drop_suite(record["sid"])
        return ["OK UNDO SUITE"]
    if op == "CASE":
        cid = record["case"].cid
        if cid in st.cases:
            del st.cases[cid]
        return ["OK UNDO CASE"]
    if op == "UPDATE":
        restored = record["case"]
        st.cases[restored.cid] = restored.clone()
        return ["OK UNDO UPDATE"]
    if op == "DEL":
        restored = record["case"]
        st.cases[restored.cid] = restored.clone()
        return ["OK UNDO DEL"]
    return ["ERR CMD"]
