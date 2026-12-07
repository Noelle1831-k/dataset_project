"""Filtered listing queries over quests and party members."""
import parser
import store


def list_quests(state, tokens):
    tag = None
    if len(tokens) == 3:
        if not parser.valid_tag(tokens[2]):
            return ["ERR ARG"]
        tag = tokens[2]
    lines = []
    count = 0
    for qid in store.quest_ids(state):
        quest = state.quests[qid]
        if tag is not None and quest["tag"] != tag:
            continue
        lines.append(
            "Q %d %s %s %s %d %d %d %d"
            % (
                qid,
                quest["name"],
                quest["status"],
                quest["tag"],
                quest["diff"],
                quest["deadline"],
                len(quest["team"]),
                quest["work"],
            )
        )
        count += 1
    if count == 0:
        lines.append("OK EMPTY")
    else:
        lines.append("OK %d" % count)
    return lines


def list_members(state, tokens):
    role = None
    if len(tokens) == 3:
        index = parser.role_index(tokens[2])
        if index < 0:
            return ["ERR ARG"]
        role = store.ROLES[index]
    lines = []
    count = 0
    for mid in store.member_ids(state):
        member = state.members[mid]
        if role is not None and member["role"] != role:
            continue
        lines.append(
            "M %d %s %s %d %d"
            % (mid, member["name"], member["role"], member["power"], member["quest"])
        )
        count += 1
    if count == 0:
        lines.append("OK EMPTY")
    else:
        lines.append("OK %d" % count)
    return lines


def cmd_list(state, hist, tokens):
    if len(tokens) < 2 or len(tokens) > 3:
        return ["ERR SYNTAX"]
    kind = tokens[1].upper()
    if kind == "QUESTS":
        return list_quests(state, tokens)
    if kind == "MEMBERS":
        return list_members(state, tokens)
    return ["ERR SYNTAX"]
