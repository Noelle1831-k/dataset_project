"""Create, update, delete and savings-goal mutations with undo journaling."""

from parser import arg_count, is_digits, parse_day, parse_id, parse_int, parse_money
from parser import valid_category, MAX_MONEY
from store import Expense, Goal
from history import apply_undo

def cmd_setup(state, args):
    if not arg_count(args, 1):
        return ["ERR ARGS"]
    if state.initialized:
        return ["ERR ALREADY"]
    if not is_digits(args[0]):
        return ["ERR ARG"]
    balance = parse_int(args[0], 1000000000000)
    if balance is None:
        return ["ERR RANGE"]
    state.activate(balance)
    return ["OK SETUP " + str(balance)]

def cmd_add(state, history, args):
    if not arg_count(args, 4):
        return ["ERR ARGS"]
    if not state.initialized:
        return ["ERR NOINIT"]
    if not is_digits(args[0]) or not valid_category(args[1]):
        return ["ERR ARG"]
    if not is_digits(args[2]) or not is_digits(args[3]):
        return ["ERR ARG"]
    eid = parse_id(args[0])
    if eid is None:
        return ["ERR RANGE"]
    amount = parse_money(args[2])
    if amount is None or amount == 0:
        return ["ERR RANGE"]
    day = parse_day(args[3])
    if day is None:
        return ["ERR RANGE"]
    if state.get_expense(eid) is not None:
        return ["ERR DUP"]
    expense = Expense(eid, args[1], amount, day)
    state.add_expense(expense)
    history.push({"kind": "ADD", "id": eid})
    lines = ["OK ADD " + str(eid) + " " + str(state.category_spend(expense.category))]
    lines.extend(overdraft_warning(state, expense.category))
    return lines

def overdraft_warning(state, category):
    limit = state.budgets.get(category)
    if limit is None:
        return []
    spend = state.category_spend(category)
    if spend > limit:
        return ["WARN OVER " + category + " " + str(spend) + " " + str(limit)]
    return []

def cmd_upd(state, history, args):
    if not arg_count(args, 3):
        return ["ERR ARGS"]
    if not state.initialized:
        return ["ERR NOINIT"]
    if not is_digits(args[0]) or not is_digits(args[1]) or not is_digits(args[2]):
        return ["ERR ARG"]
    eid = parse_id(args[0])
    amount = parse_money(args[1])
    day = parse_day(args[2])
    if eid is None or amount is None or amount == 0 or day is None:
        return ["ERR RANGE"]
    expense = state.get_expense(eid)
    if expense is None:
        return ["ERR NOENT"]
    history.push({"kind": "UPD", "id": eid, "amount": expense.amount, "day": expense.day})
    expense.amount = amount
    expense.day = day
    lines = ["OK UPD " + str(eid) + " " + str(state.category_spend(expense.category))]
    lines.extend(overdraft_warning(state, expense.category))
    return lines

def cmd_del(state, history, args):
    if not arg_count(args, 1):
        return ["ERR ARGS"]
    if not state.initialized:
        return ["ERR NOINIT"]
    if not is_digits(args[0]):
        return ["ERR ARG"]
    eid = parse_id(args[0])
    if eid is None:
        return ["ERR RANGE"]
    expense = state.get_expense(eid)
    if expense is None:
        return ["ERR NOENT"]
    state.drop_expense(eid)
    history.push({"kind": "DEL", "id": eid, "expense": expense})
    return ["OK DEL " + str(eid)]

def cmd_budget(state, history, args):
    if not arg_count(args, 2):
        return ["ERR ARGS"]
    if not state.initialized:
        return ["ERR NOINIT"]
    if not valid_category(args[0]) or not is_digits(args[1]):
        return ["ERR ARG"]
    limit = parse_int(args[1], MAX_MONEY)
    if limit is None:
        return ["ERR RANGE"]
    category = args[0]
    previous = state.budgets.get(category)
    history.push({"kind": "BUDGET", "category": category, "prev": previous})
    if limit == 0:
        state.budgets.pop(category, None)
    else:
        state.budgets[category] = limit
    return ["OK BUDGET " + category + " " + str(limit)]

def cmd_goal(state, history, args):
    if not arg_count(args, 3):
        return ["ERR ARGS"]
    if not state.initialized:
        return ["ERR NOINIT"]
    for token in args:
        if not is_digits(token):
            return ["ERR ARG"]
    gid = parse_id(args[0])
    target = parse_money(args[1])
    monthly = parse_money(args[2])
    if gid is None or target is None or monthly is None:
        return ["ERR RANGE"]
    if target == 0 or monthly == 0:
        return ["ERR RANGE"]
    if state.get_goal(gid) is not None:
        return ["ERR DUP"]
    state.add_goal(Goal(gid, target, monthly))
    history.push({"kind": "GOAL", "id": gid})
    months = (target + monthly - 1) // monthly
    return ["OK GOAL " + str(gid) + " " + str(months)]

def cmd_save(state, history, args):
    if not arg_count(args, 2):
        return ["ERR ARGS"]
    if not state.initialized:
        return ["ERR NOINIT"]
    if not is_digits(args[0]) or not is_digits(args[1]):
        return ["ERR ARG"]
    gid = parse_id(args[0])
    amount = parse_money(args[1])
    if gid is None or amount is None or amount == 0:
        return ["ERR RANGE"]
    goal = state.get_goal(gid)
    if goal is None:
        return ["ERR NOENT"]
    if goal.saved + amount > MAX_MONEY:
        return ["ERR RANGE"]
    goal.saved += amount
    history.push({"kind": "SAVE", "id": gid, "amount": amount})
    pct = goal.saved * 10000 // goal.target
    if pct > 10000:
        pct = 10000
    status = "DONE" if goal.saved >= goal.target else "SAVING"
    return ["OK SAVE " + str(gid) + " " + str(goal.saved) + " " + str(pct) + " " + status]

def cmd_undo(state, history, args):
    if len(args) != 0:
        return ["ERR ARGS"]
    record = history.pop()
    if record is None:
        return ["ERR EMPTY"]
    label = apply_undo(record, state)
    return ["OK UNDO " + label]
