"""State transitions for quest creation, update and deletion."""

import parser
import history
from store import Quest


def cmd_add(store, args):
    if len(args) != 4:
        print("ERR BAD_ARGS")
        return
    qid = args[0]
    if not parser.valid_id(qid):
        print("ERR BAD_ID")
        return
    params = parser.parse_quest_params(args[1:])
    if params is None:
        print("ERR BAD_ARGS")
        return
    if not parser.params_in_range(params):
        print("ERR RANGE")
        return
    if store.find(qid) is not None:
        print("ERR ID_EXISTS")
        return
    enemy, skills, limit = params
    quest = Quest(qid, enemy, skills, limit)
    store.add(quest)
    history.record_add(store, qid)
    print("OK ADD %s" % qid)


def cmd_update(store, args):
    if len(args) != 4:
        print("ERR BAD_ARGS")
        return
    qid = args[0]
    quest = store.find_active(qid)
    if quest is None:
        print("ERR NO_ENTRY")
        return
    params = parser.parse_quest_params(args[1:])
    if params is None:
        print("ERR BAD_ARGS")
        return
    if not parser.params_in_range(params):
        print("ERR RANGE")
        return
    previous = quest.snapshot()
    enemy, skills, limit = params
    quest.enemy = enemy
    quest.skills = skills
    quest.time_limit = limit
    quest.revision += 1
    history.record_update(store, qid, previous)
    print("OK UPDATE %s %d" % (qid, quest.revision))


def cmd_delete(store, args):
    if len(args) != 1:
        print("ERR BAD_ARGS")
        return
    qid = args[0]
    quest = store.find_active(qid)
    if quest is None:
        print("ERR NO_ENTRY")
        return
    store.mark_deleted(qid, True)
    history.record_delete(store, qid)
    print("OK DELETE %s" % qid)
