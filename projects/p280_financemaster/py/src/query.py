"""Read-only query commands over the corporate state."""

from parser import normalize_name
from store import DEPT_CODES
import history as hist


def do_query(tokens, state, history):
    if len(tokens) < 2:
        return ["ERR SYNTAX"]
    sub = normalize_name(tokens[1])
    if sub == "CASH":
        if len(tokens) != 2:
            return ["ERR SYNTAX"]
        if not state["initialized"]:
            return ["ERR NO_INIT"]
        return ["CASH " + str(state["cash"])]
    if sub == "STATE":
        if len(tokens) != 2:
            return ["ERR SYNTAX"]
        if not state["initialized"]:
            return ["ERR NO_INIT"]
        return ["STATE " + str(state["cash"]) + " " + str(state["ticks"]) + " " + str(state["price_bp"]) + " ACTIVE"]
    if sub == "DEPT":
        if len(tokens) != 3:
            return ["ERR SYNTAX"]
        dept = normalize_name(tokens[2])
        if dept not in DEPT_CODES:
            return ["ERR ARG"]
        if not state["initialized"]:
            return ["ERR NO_INIT"]
        return ["DEPT " + dept + " " + str(state["levels"][dept]) + " " + str(state["dept_invest"][dept])]
    if sub == "HISTORY":
        if len(tokens) != 2:
            return ["ERR SYNTAX"]
        if not state["initialized"]:
            return ["ERR NO_INIT"]
        return ["HISTORY " + str(hist.depth(history)) + " " + hist.last_label(history)]
    if sub == "NET":
        if len(tokens) != 2:
            return ["ERR SYNTAX"]
        if not state["initialized"]:
            return ["ERR NO_INIT"]
        net = state["total_rev"] - state["total_opex"]
        return ["NET " + str(state["total_rev"]) + " " + str(state["total_opex"]) + " " + str(net)]
    return ["ERR ARG"]
