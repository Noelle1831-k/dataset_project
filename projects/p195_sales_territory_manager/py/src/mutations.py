"""State transitions for representatives, territories, assignments and sales."""

import parser
import store as store_mod


def _commit(store_obj, hist):
    """Capture a snapshot before mutating so the action stays undoable."""
    if hist is not None:
        hist.push(store_obj.snapshot())


def cmd_add_rep(store_obj, hist, rest):
    """ADD_REP <id> <name...>"""
    fields, tail = parser.split_fields(rest, 1)
    if len(fields) != 1:
        return ["ERR ARGS"]
    rid = fields[0]
    if not parser.valid_id(rid):
        return ["ERR SYNTAX"]
    if not parser.valid_name(tail):
        return ["ERR ARGS"]
    if store_obj.rep(rid) is not None:
        return ["ERR DUP"]
    _commit(store_obj, hist)
    store_obj.add_rep(rid, tail)
    return ["OK REP " + rid]


def cmd_add_terr(store_obj, hist, rest):
    """ADD_TERR <id> <quota> <region> <name...>"""
    fields, tail = parser.split_fields(rest, 3)
    if len(fields) != 3:
        return ["ERR ARGS"]
    tid = fields[0]
    quota = parser.parse_non_negative(fields[1])
    region = fields[2]
    if not parser.valid_id(tid):
        return ["ERR SYNTAX"]
    if quota is None or not parser.valid_region(region):
        return ["ERR ARGS"]
    if not parser.valid_name(tail):
        return ["ERR ARGS"]
    if store_obj.terr(tid) is not None:
        return ["ERR DUP"]
    _commit(store_obj, hist)
    store_obj.add_terr(tid, tail, quota, region)
    return ["OK TERR " + tid]


def cmd_assign(store_obj, hist, rest):
    """ASSIGN <terr> <rep>"""
    fields, tail = parser.split_fields(rest, 2)
    if len(fields) != 2 or tail != "":
        return ["ERR ARGS"]
    terr = store_obj.terr(fields[0])
    if terr is None:
        return ["ERR NOENT"]
    rep = store_obj.rep(fields[1])
    if rep is None:
        return ["ERR NOENT"]
    if not rep.active:
        return ["ERR INACTIVE"]
    if terr.rep is not None:
        return ["ERR CONFLICT"]
    _commit(store_obj, hist)
    terr.rep = rep.rid
    return ["OK ASSIGN " + terr.tid + " " + rep.rid]


def cmd_record(store_obj, hist, rest):
    """RECORD <terr> <amount>"""
    fields, tail = parser.split_fields(rest, 2)
    if len(fields) != 2 or tail != "":
        return ["ERR ARGS"]
    terr = store_obj.terr(fields[0])
    if terr is None:
        return ["ERR NOENT"]
    amount = parser.parse_int(fields[1])
    if amount is None:
        return ["ERR ARGS"]
    total = terr.sales + amount
    if total < 0 or total > store_mod.MAX_SALES:
        return ["ERR DOMAIN"]
    _commit(store_obj, hist)
    terr.sales = total
    return ["OK RECORD " + terr.tid + " " + str(total)]


def cmd_unassign(store_obj, hist, rest):
    """UNASSIGN <terr>"""
    fields, tail = parser.split_fields(rest, 1)
    if len(fields) != 1 or tail != "":
        return ["ERR ARGS"]
    terr = store_obj.terr(fields[0])
    if terr is None or terr.rep is None:
        return ["ERR NOENT"]
    _commit(store_obj, hist)
    terr.rep = None
    return ["OK UNASSIGN " + terr.tid]


def cmd_set_active(store_obj, hist, rest):
    """SET_ACTIVE <rep> <0|1>"""
    fields, tail = parser.split_fields(rest, 2)
    if len(fields) != 2 or tail != "":
        return ["ERR ARGS"]
    rep = store_obj.rep(fields[0])
    if rep is None:
        return ["ERR NOENT"]
    flag = parser.parse_non_negative(fields[1])
    if flag is None or flag > 1:
        return ["ERR DOMAIN"]
    if flag == 0 and rep.active:
        held = store_obj.assigned_terrs(rep.rid)
        if len(held) > 0:
            return ["ERR CONFLICT"]
    _commit(store_obj, hist)
    rep.active = flag == 1
    return ["OK ACTIVE " + rep.rid + " " + str(flag)]


def cmd_del_rep(store_obj, hist, rest):
    """DEL_REP <rep>"""
    fields, tail = parser.split_fields(rest, 1)
    if len(fields) != 1 or tail != "":
        return ["ERR ARGS"]
    rep = store_obj.rep(fields[0])
    if rep is None:
        return ["ERR NOENT"]
    if len(store_obj.assigned_terrs(rep.rid)) > 0:
        return ["ERR CONFLICT"]
    _commit(store_obj, hist)
    store_mod.Store.drop_rep(store_obj, rep.rid)
    return ["OK DEL " + rep.rid]
