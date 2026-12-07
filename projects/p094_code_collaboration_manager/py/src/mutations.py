"""State transitions: registry creation, edit locks, patches and commits."""

import history as hs
import parser as ps
import store as st_mod
from parser import expect


def merge_patches(patches):
    """Sort by (start, end, seq) and coalesce touching spans into clusters."""
    ordered = sorted(patches, key=lambda p: (p[0], p[1], p[3]))
    clusters = []
    cur_start = 0
    cur_end = 0
    cur_new = 0
    for start, end, newlines, seq in ordered:
        if cur_start == 0:
            cur_start = start
            cur_end = end
            cur_new = newlines
        elif start <= cur_end + 1:
            if end > cur_end:
                cur_end = end
            cur_new += newlines
        else:
            clusters.append((cur_start, cur_end, cur_new))
            cur_start = start
            cur_end = end
            cur_new = newlines
    if cur_start != 0:
        clusters.append((cur_start, cur_end, cur_new))
    return clusters


def handle_dev(store, tokens):
    if not expect(tokens, 4):
        return "ERR SYNTAX"
    did, name = tokens[1], tokens[2]
    if not ps.valid_id(did) or not ps.valid_text(name, 16, ps.ID_CHARS):
        return "ERR ARG"
    skill = ps.in_range(tokens[3], 1, 10)
    if skill is None:
        return "ERR ARG"
    if len(store.devs) >= st_mod.MAX_DEVS:
        return "ERR FULL"
    if store.dev(did) is not None or store.name_taken(name):
        return "ERR DUP"
    store.devs[did] = st_mod.Dev(did, name, skill)
    hs.record(store, hs.KIND_DEV, did, did, 0, 0, 0)
    return "OK DEV " + did


def handle_file(store, tokens):
    if not expect(tokens, 5):
        return "ERR SYNTAX"
    fid, path = tokens[1], tokens[2]
    owner = tokens[3]
    if not ps.valid_id(fid) or not ps.valid_path(path) or not ps.valid_id(owner):
        return "ERR ARG"
    size = ps.in_range(tokens[4], 1, 100000)
    if size is None:
        return "ERR ARG"
    if len(store.files) >= st_mod.MAX_FILES:
        return "ERR FULL"
    if store.code(fid) is not None or store.path_taken(path):
        return "ERR DUP"
    if store.dev(owner) is None:
        return "ERR NOTFOUND"
    store.files[fid] = st_mod.CodeFile(fid, path, owner, size)
    hs.record(store, hs.KIND_FILE, fid, owner, size, 1, 0)
    return "OK FILE {} {}".format(fid, size)


def handle_open(store, tokens):
    if not expect(tokens, 3):
        return "ERR SYNTAX"
    fid, did = tokens[1], tokens[2]
    if not ps.valid_id(fid) or not ps.valid_id(did):
        return "ERR ARG"
    item = store.code(fid)
    if item is None or store.dev(did) is None:
        return "ERR NOTFOUND"
    if item.lock is not None:
        if item.lock == did:
            return "ERR DUP"
        return "ERR BUSY"
    item.lock = did
    item.patches = []
    return "OK OPEN {} {} v{}".format(fid, did, item.version)


def handle_edit(store, tokens):
    if not expect(tokens, 6):
        return "ERR SYNTAX"
    fid, did = tokens[1], tokens[2]
    if not ps.valid_id(fid) or not ps.valid_id(did):
        return "ERR ARG"
    start = ps.in_range(tokens[3], 1, 100000)
    end = ps.in_range(tokens[4], 1, 100000)
    added = ps.in_range(tokens[5], 0, 100000)
    if start is None or end is None or added is None:
        return "ERR ARG"
    item = store.code(fid)
    if item is None or store.dev(did) is None:
        return "ERR NOTFOUND"
    if item.lock != did:
        return "ERR LOCK"
    if start > end or end > item.lines:
        return "ERR RANGE"
    if len(item.patches) >= st_mod.MAX_PATCHES:
        return "ERR FULL"
    item.patches.append((start, end, added, len(item.patches) + 1))
    return "OK EDIT {} {}".format(fid, len(item.patches))


def handle_commit(store, tokens):
    if not expect(tokens, 3):
        return "ERR SYNTAX"
    fid, did = tokens[1], tokens[2]
    if not ps.valid_id(fid) or not ps.valid_id(did):
        return "ERR ARG"
    item = store.code(fid)
    dev = store.dev(did)
    if item is None or dev is None:
        return "ERR NOTFOUND"
    if item.lock != did:
        return "ERR LOCK"
    if not item.patches:
        return "ERR EMPTY"
    clusters = merge_patches(item.patches)
    removed = 0
    added = 0
    for start, end, newlines in clusters:
        removed += end - start + 1
        added += newlines
    delta = added - removed
    prev_lines = item.lines
    prev_version = item.version
    if prev_lines + delta < 1:
        return "ERR RANGE"
    item.lines = prev_lines + delta
    item.version = prev_version + 1
    item.lock = None
    item.patches = []
    dev.commits += 1
    dev.lines_changed += added
    store.total_commits += 1
    hs.record(store, hs.KIND_COMMIT, fid, did, prev_lines, prev_version, added)
    return "OK COMMIT {} v{} {} d{:+d}".format(fid, item.version, item.lines, delta)
