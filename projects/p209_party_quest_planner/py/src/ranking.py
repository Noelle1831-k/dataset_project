"Feasibility scoring, evaluation output and deterministic top-k ranking."
import parser
import store


def score_quest(state, quest):
    """Integer-only feasibility: 6000 ratio points plus 1000 per covered role."""
    need = quest["diff"] * 100
    power = store.team_power(state, quest)
    roles = store.role_coverage(state, quest)
    ratio = 0
    if need > 0:
        ratio = power * 6000 // need
    if ratio > 6000:
        ratio = 6000
    score = ratio + roles * 1000
    if score > 10000:
        score = 10000
    hint = "WEAK"
    if score >= 8000:
        hint = "READY"
    elif score >= 5000:
        hint = "RISKY"
    return {
        "score": score,
        "power": power,
        "roles": roles,
        "need": need,
        "hint": hint,
    }


def cmd_eval(state, hist, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    qid = parser.parse_int(tokens[1])
    if qid is None:
        return ["ERR ARG"]
    if qid not in state.quests:
        return ["ERR NOTFOUND"]
    quest = state.quests[qid]
    info = score_quest(state, quest)
    return [
        "EVAL %d SCORE %d POWER %d ROLES %d NEED %d STATUS %s"
        % (qid, info["score"], info["power"], info["roles"], info["need"], info["hint"])
    ]


def rank_open(state, limit):
    rows = []
    for qid in store.quest_ids(state):
        quest = state.quests[qid]
        if quest["status"] != store.OPEN:
            continue
        info = score_quest(state, quest)
        rows.append((qid, info["score"], quest["deadline"], info["hint"]))
    rows.sort(key=lambda row: (-row[1], row[2], row[0]))
    lines = []
    shown = 0
    for i in range(len(rows)):
        if shown >= limit:
            break
        qid, score, _deadline, hint = rows[i]
        shown += 1
        lines.append("RANK %d %d %d %s" % (shown, qid, score, hint))
    lines.append("OK %d" % shown)
    return lines


def cmd_rank(state, hist, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    limit = parser.parse_int(tokens[1])
    if limit is None:
        return ["ERR ARG"]
    if not parser.in_range(limit, 1, store.MAX_QUESTS):
        return ["ERR RANGE"]
    return rank_open(state, limit)
