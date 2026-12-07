"""Command dispatcher and deterministic stdin-to-stdout execution loop."""

import sys

import analytics
import history as history_module
import mutations
import parser
import query
import ranking
from store import Store


def require_count(tokens, expected):
    """Reject arity drift before any argument parsing takes place."""
    if len(tokens) != expected:
        raise parser.CommandError("ERR SYNTAX")


def execute(tokens, store, journal):
    """Run one command and return zero or more output lines."""
    if not tokens:
        return []
    command = tokens[0]
    if command == "INIT":
        require_count(tokens, 1)
        store.clear()
        journal.clear()
        return ["OK INIT"]
    if command == "ADD":
        require_count(tokens, 6)
        skill = mutations.create_skill(store, journal, tokens[1], tokens[2], tokens[3], tokens[4], tokens[5])
        score = analytics.difficulty(skill)
        return ["OK ADD %d %d %s" % (skill.skill_id, score, analytics.tier_for(score))]
    if command == "UPDATE":
        require_count(tokens, 5)
        _old, fresh = mutations.update_skill(store, journal, tokens[1], tokens[2], tokens[3], tokens[4])
        score = analytics.difficulty(fresh)
        return ["OK UPDATE %d %d %s" % (fresh.skill_id, score, analytics.tier_for(score))]
    if command == "DEL":
        require_count(tokens, 2)
        removed = mutations.delete_skill(store, journal, tokens[1])
        return ["OK DEL %d" % removed.skill_id]
    if command == "EVAL":
        require_count(tokens, 2)
        skill_id = parser.parse_positive(tokens[1])
        skill = store.get(skill_id)
        if skill is None:
            raise parser.CommandError("ERR NOT_FOUND")
        score = analytics.difficulty(skill)
        return ["EVAL %d %d %s" % (skill_id, score, analytics.tier_for(score))]
    if command == "STATE":
        require_count(tokens, 2)
        skill_id = parser.parse_positive(tokens[1])
        skill = store.get(skill_id)
        if skill is None:
            raise parser.CommandError("ERR NOT_FOUND")
        score = analytics.difficulty(skill)
        return ["STATE %d %s %d %d %d %d %s" % (skill_id, skill.name, skill.attr, skill.complexity, skill.progression, score, analytics.tier_for(score))]
    if command == "QUERY":
        require_count(tokens, 2)
        wanted = parser.parse_tier(tokens[1])
        found = query.query_tier(store, wanted)
        lines = ["QUERY %d" % len(found)]
        for skill in found:
            score = analytics.difficulty(skill)
            lines.append("ITEM %d %s %d %s" % (skill.skill_id, skill.name, score, analytics.tier_for(score)))
        return lines
    if command == "RANK":
        require_count(tokens, 2)
        limit = parser.parse_positive(tokens[1])
        rows = ranking.position_rows(store, limit)
        lines = ["RANK %d" % len(rows)]
        for position, skill, score, tier in rows:
            lines.append("RANK %d %d %s %d %s" % (position, skill.skill_id, skill.name, score, tier))
        return lines
    if command == "STATS":
        require_count(tokens, 1)
        values = analytics.statistics(store)
        return ["STATS %d %d %d %d %d %d %d %d %d %d" % values]
    if command == "UNDO":
        require_count(tokens, 1)
        result = journal.undo(store)
        if result is None:
            raise parser.CommandError("ERR EMPTY")
        return ["OK UNDO %s %d" % result]
    if command == "QUIT":
        require_count(tokens, 1)
        return None
    raise parser.CommandError("ERR CMD")


def run():
    """Consume lines until QUIT or EOF, always keeping the process alive."""
    store = Store()
    journal = history_module.History()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        tokens = parser.split_line(line)
        try:
            result = execute(tokens, store, journal)
        except parser.CommandError as error:
            print(error.code)
            continue
        if result is None:
            break
        for output_line in result:
            print(output_line)


if __name__ == "__main__":
    run()
