"""Predicate queries and province projection formatting."""
from store import TERRAINS, get_province, owner_name, terrain_index, valid_id


def _list_line(ids):
    if not ids:
        return "LIST 0"
    return "LIST {} {}".format(len(ids), " ".join(str(pid) for pid in ids))


def query_id(state, pid):
    """Project one province into its canonical output line."""
    if not valid_id(state, pid):
        return "ERR ID"
    province = get_province(state, pid)
    return "PROV {} {} {} {} {} {} {}".format(
        province.pid,
        province.owner,
        TERRAINS[province.terrain],
        province.garrison,
        province.fort,
        province.value,
        province.score(),
    )


def query_owner(state, token):
    """List all provinces controlled by a named owner."""
    owner = owner_name(token)
    if owner is None:
        return "ERR ARG"
    ids = [p.pid for p in state.provinces if p.owner == owner]
    return _list_line(ids)


def query_terrain(state, token):
    """List all provinces whose terrain matches a named terrain."""
    terrain = terrain_index(token)
    if terrain is None:
        return "ERR ARG"
    ids = [p.pid for p in state.provinces if p.terrain == terrain]
    return _list_line(ids)


def dispatch_query(state, args):
    """Validate a QUERY sub-command and route it."""
    if not state.n:
        return "ERR STATE"
    if len(args) != 2:
        return "ERR SYNTAX"
    mode = args[0].upper()
    if mode == "ID":
        pid = int(args[1]) if args[1].isdigit() else -1
        if pid < 0:
            return "ERR ARG"
        return query_id(state, pid)
    if mode == "OWNER":
        return query_owner(state, args[1])
    if mode == "TERRAIN":
        return query_terrain(state, args[1])
    return "ERR SYNTAX"
