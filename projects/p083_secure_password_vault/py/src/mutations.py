"""Create / edit / delete transitions plus deterministic password generation."""

import analytics
import history
import parser
import store

POOLS = [
    "abcdefghijklmnopqrstuvwxyz",
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ",
    "0123456789",
    "!@#$%^&*()-_=+",
]
FULL_POOL = "".join(POOLS)


def _next_seed(seed):
    return (seed * 1103515245 + 12345) & 0x7FFFFFFF


def vault_new(st, hist, tokens):
    if len(tokens) != 2:
        return ["ERR ARG"]
    name = tokens[1]
    if not parser.valid_vault_name(name):
        return ["ERR NAME"]
    if st.find_vault(name) is not None:
        return ["ERR EXISTS"]
    if len(st.vaults) >= store.MAX_VAULTS:
        return ["ERR LIMIT"]
    st.create_vault(name)
    return ["OK VAULT " + name]


def add_entry(st, hist, tokens):
    if len(tokens) != 4:
        return ["ERR ARG"]
    vault_name = tokens[1]
    site = tokens[2]
    password = tokens[3]
    if not parser.valid_vault_name(vault_name):
        return ["ERR NAME"]
    vault = st.find_vault(vault_name)
    if vault is None:
        return ["ERR NOVAULT"]
    if not parser.valid_site(site):
        return ["ERR SITE"]
    if len(password) < parser.PASSWORD_MIN or len(password) > parser.PASSWORD_MAX:
        return ["ERR LEN"]
    if not parser.valid_password(password):
        return ["ERR CHAR"]
    if st.has_site(vault, site):
        return ["ERR DUP"]
    if not st.room_in_vault(vault) or st.total_entries() >= store.MAX_ENTRIES:
        return ["ERR FULL"]
    score = analytics.score_password(password)
    grade = analytics.grade_of(score)
    entry = st.insert_entry(vault, site, password, score, grade)
    hist.push("ADD", entry.eid)
    return ["OK %d %d %s" % (entry.eid, score, grade)]


def edit_entry(st, hist, tokens):
    if len(tokens) != 3:
        return ["ERR ARG"]
    eid = parser.parse_uint(tokens[1], 1, 999999999)
    if eid is None:
        return ["ERR ARG"]
    password = tokens[2]
    entry = st.find_entry(eid)
    if entry is None:
        return ["ERR NOID"]
    if len(password) < parser.PASSWORD_MIN or len(password) > parser.PASSWORD_MAX:
        return ["ERR LEN"]
    if not parser.valid_password(password):
        return ["ERR CHAR"]
    score = analytics.score_password(password)
    grade = analytics.grade_of(score)
    hist.push("EDIT", entry.eid, entry.snapshot())
    entry.password = password
    entry.score = score
    entry.grade = grade
    return ["OK %d %d %s" % (entry.eid, score, grade)]


def delete_entry(st, hist, tokens):
    if len(tokens) != 2:
        return ["ERR ARG"]
    eid = parser.parse_uint(tokens[1], 1, 999999999)
    if eid is None:
        return ["ERR ARG"]
    entry = st.find_entry(eid)
    if entry is None:
        return ["ERR NOID"]
    hist.push("DEL", eid, entry.snapshot())
    st.drop_entry(eid)
    return ["OK %d" % eid]


def gen_password(st, tokens):
    if len(tokens) != 3:
        return ["ERR ARG"]
    length = parser.parse_uint(tokens[1], 0, 100000)
    if length is None:
        return ["ERR ARG"]
    if length < 4 or length > 64:
        return ["ERR LEN"]
    ids = parser.mode_classes(tokens[2])
    if ids is None:
        return ["ERR MODE"]
    needed = len(ids)
    if length < needed:
        return ["ERR LEN"]
    st.gen_seq += 1
    seed = (st.gen_seq * 2654435761 + 1013904223) & 0x7FFFFFFF
    chars = []
    for _ in range(length):
        seed = _next_seed(seed)
        chars.append(FULL_POOL[seed % len(FULL_POOL)])
    step = length // needed
    for index in range(needed):
        seed = _next_seed(seed)
        pool = POOLS[ids[index]]
        chars[index * step] = pool[seed % len(pool)]
    return ["OK " + "".join(chars)]
