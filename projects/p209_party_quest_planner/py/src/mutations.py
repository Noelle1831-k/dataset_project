"""Member, quest and assignment transitions plus the tick simulation."""
import parser
import store


def cmd_member(state, hist, tokens):
    if len(tokens) != 5:
        return ["ERR SYNTAX"]
    mid = parser.parse_int(tokens[1])
    power = parser.parse_int(tokens[4])
    if mid is None or power is None:
        return ["ERR ARG"]
    if not parser.in_range(mid, 1, parser.MAX_ID):
        return ["ERR RANGE"]
    if not parser.in_range(power, 1, parser.MAX_POWER):
        return ["ERR RANGE"]
    role = parser.role_index(tokens[3])
    if not parser.valid_name(tokens[2]) or role < 0:
        return ["ERR ARG"]
    if mid in state.members:
        return ["ERR EXISTS"]
    if len(state.members) >= store.MAX_MEMBERS:
        return ["ERR CAPACITY"]
    hist.push(state)
    state.members[mid] = {
        "id": mid,
        "name": tokens[2],
        "role": store.ROLES[role],
        "power": power,
        "quest": 0,
    }
    return ["OK MEMBER %d" % mid]


def cmd_quest(state, hist, tokens):
    if len(tokens) != 6:
        return ["ERR SYNTAX"]
    qid = parser.parse_int(tokens[1])
    difficulty = parser.parse_int(tokens[3])
    deadline = parser.parse_int(tokens[4])
    if qid is None or difficulty is None or deadline is None:
        return ["ERR ARG"]
    if not parser.in_range(qid, 1, parser.MAX_ID):
        return ["ERR RANGE"]
    if not parser.in_range(difficulty, 1, parser.MAX_DIFFICULTY):
        return ["ERR RANGE"]
    if not parser.in_range(deadline, 1, parser.MAX_DEADLINE):
        return ["ERR RANGE"]
    if not parser.valid_name(tokens[2]) or not parser.valid_tag(tokens[5]):
        return ["ERR ARG"]
    if qid in state.quests:
        return ["ERR EXISTS"]
    if len(state.quests) >= store.MAX_QUESTS:
        return ["ERR CAPACITY"]
    hist.push(state)
    state.quests[qid] = {
        "id": qid,
        "name": tokens[2],
        "diff": difficulty,
        "deadline": deadline,
        "tag": tokens[5],
        "status": store.OPEN,
        "work": 0,
        "team": [],
        "warned": False,
        "done_tick": 0,
    }
    return ["OK QUEST %d" % qid]


def cmd_assign(state, hist, tokens):
    if len(tokens) != 3:
        return ["ERR SYNTAX"]
    qid = parser.parse_int(tokens[1])
    mid = parser.parse_int(tokens[2])
    if qid is None or mid is None:
        return ["ERR ARG"]
    if qid not in state.quests or mid not in state.members:
        return ["ERR NOTFOUND"]
    quest = state.quests[qid]
    member = state.members[mid]
    if quest["status"] != store.OPEN:
        return ["ERR STATE"]
    if member["quest"] == qid:
        return ["ERR EXISTS"]
    if member["quest"] != 0:
        return ["ERR CONFLICT"]
    if len(quest["team"]) >= store.MAX_TEAM:
        return ["ERR CAPACITY"]
    hist.push(state)
    quest["team"].append(mid)
    member["quest"] = qid
    return ["OK ASSIGN %d %d %d" % (qid, mid, len(quest["team"]))]


def cmd_tick(state, hist, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    ticks = parser.parse_int(tokens[1])
    if ticks is None:
        return ["ERR ARG"]
    if not parser.in_range(ticks, 1, parser.MAX_TICKS):
        return ["ERR RANGE"]
    hist.push(state)
    completed = 0
    overdue = 0
    for _ in range(ticks):
        state.tick += 1
        for qid in store.quest_ids(state):
            quest = state.quests[qid]
            if quest["status"] != store.OPEN:
                continue
            power = store.team_power(state, quest)
            if power > 0:
                quest["work"] += power
            if quest["work"] >= quest["diff"] * 200:
                quest["status"] = store.DONE
                quest["done_tick"] = state.tick
                store.release_team(state, quest)
                completed += 1
                continue
            if state.tick > quest["deadline"]:
                quest["status"] = store.OVERDUE
                store.release_team(state, quest)
                overdue += 1
                continue
            if not quest["warned"] and quest["deadline"] - state.tick <= 3:
                quest["warned"] = True
                state.alerts += 1
    return [
        "TICK %d NOW %d DONE %d OVERDUE %d ALERTS %d"
        % (ticks, state.tick, completed, overdue, state.alerts)
    ]
