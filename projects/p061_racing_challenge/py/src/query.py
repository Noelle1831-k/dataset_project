"""Driver inspection command."""

import parser
import store


def do_query(garage, tokens):
    if len(tokens) != 2:
        return "ERR SYNTAX"
    did = parser.parse_id(tokens[1], 16)
    if did is None:
        return "ERR BAD_ID"
    drv = store.find_driver(garage, did)
    if drv is None:
        return "ERR NOT_FOUND"
    return "DRIVER %s %s %d %d %d %d %d %d %d" % (
        drv["id"],
        drv["vehicle"],
        drv["skill"],
        drv["consistency"],
        drv["boost"],
        drv["runs"],
        drv["best_total"],
        drv["best_lap"],
        drv["clean_laps"],
    )
