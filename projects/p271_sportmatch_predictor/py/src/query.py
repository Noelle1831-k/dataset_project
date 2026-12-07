from parser import arg_count, is_id, parse_status


def cmd_query(tokens, store, hist):
    extra = len(tokens) - 1
    if extra != 1 and extra != 2:
        return ["ERR ARG_COUNT"]
    sport = tokens[1]
    if not is_id(sport):
        return ["ERR BAD_ID"]
    status = "ALL"
    if extra == 2:
        status = parse_status(tokens[2])
        if status is None:
            return ["ERR BAD_STATUS"]
    rows = []
    for fid in store.fixture_ids_sorted():
        fixture = store.fixtures[fid]
        if fixture["sport"] != sport:
            continue
        if status == "PENDING" and fixture["evaluated"]:
            continue
        if status == "EVALUATED" and not fixture["evaluated"]:
            continue
        flag = "E" if fixture["evaluated"] else "P"
        pick = fixture["pick"] if fixture["has_pred"] else "DASH"
        actual = fixture["actual"] if fixture["evaluated"] else "DASH"
        rows.append("FIX %s %s %s %s %s %s" % (fid, fixture["home"], fixture["away"], flag, pick, actual))
    return ["QUERY %d" % len(rows)] + rows
