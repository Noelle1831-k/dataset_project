"""Corporate state container, department indexing and snapshot support."""

DEPTS = ["HR", "MARKETING", "OPS", "RND"]
DEPT_CODES = {"HR": 0, "MARKETING": 1, "OPS": 2, "RND": 3}
LEVEL_STEP = 100000
LEVEL_CAP = 10
TICK_BUDGET = 4000
HISTORY_LIMIT = 64
MAX_MONEY = 1000000000


def new_state():
    levels = {}
    invested = {}
    for name in DEPTS:
        levels[name] = 0
        invested[name] = 0
    return {
        "initialized": False,
        "cash": 0,
        "base_rev": 0,
        "base_opex": 0,
        "price_bp": 10000,
        "ticks": 0,
        "total_rev": 0,
        "total_opex": 0,
        "invested": 0,
        "levels": levels,
        "dept_invest": invested,
        "nets": [],
        "best": 0,
        "worst": 0,
    }


def level_for(amount):
    level = amount // LEVEL_STEP
    if level > LEVEL_CAP:
        return LEVEL_CAP
    return level


def valid_dept(name):
    return name.upper() in DEPT_CODES


def dept_level(state, name):
    return state["levels"][name.upper()]


def dept_invested(state, name):
    return state["dept_invest"][name.upper()]


def snapshot(state):
    copy = dict(state)
    copy["levels"] = dict(state["levels"])
    copy["dept_invest"] = dict(state["dept_invest"])
    copy["nets"] = list(state["nets"])
    return copy


def restore(state, saved):
    fresh = snapshot(saved)
    state.clear()
    state.update(fresh)
