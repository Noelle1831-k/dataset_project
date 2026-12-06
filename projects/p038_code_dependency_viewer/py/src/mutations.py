import parser


def do_add(st, toks):
    if len(toks) != 5:
        return "ERR BAD_ARGS"
    mid = toks[1]
    name = toks[2]
    kind = toks[3]
    if not parser.is_ident(mid) or not parser.is_ident(name):
        return "ERR BAD_ARGS"
    if not parser.valid_kind(kind):
        return "ERR BAD_KIND"
    lines = parser.parse_int(toks[4], 0, 1000000)
    if lines is None:
        return "ERR BAD_LINES"
    if st.has(mid):
        return "ERR DUP_ID"
    st.add_mod(mid, name, kind, lines)
    return "OK ADD " + mid


def do_dep(st, toks):
    if len(toks) != 3:
        return "ERR BAD_ARGS"
    a = toks[1]
    b = toks[2]
    if not parser.is_ident(a) or not parser.is_ident(b):
        return "ERR BAD_ARGS"
    if not st.has(a):
        return "ERR NO_SUCH " + a
    if not st.has(b):
        return "ERR NO_SUCH " + b
    if a == b:
        return "ERR SELF_DEP"
    if st.edge_index(a, b) >= 0:
        return "ERR DUP_EDGE"
    st.add_edge(a, b)
    return "OK DEP " + a + " > " + b


def do_del(st, toks):
    if len(toks) != 2:
        return "ERR BAD_ARGS"
    mid = toks[1]
    if not parser.is_ident(mid):
        return "ERR BAD_ARGS"
    if not st.has(mid):
        return "ERR NO_SUCH " + mid
    removed = st.drop_incident(mid)
    st.del_mod(mid)
    return "OK DEL " + mid + " " + str(removed)


MUTATORS = {"ADD": do_add, "DEP": do_dep, "DEL": do_del}


def is_mutator(verb):
    return verb in MUTATORS


def apply(st, toks):
    handler = MUTATORS.get(toks[0], None)
    if handler is None:
        return "ERR BAD_VERB"
    return handler(st, toks)
