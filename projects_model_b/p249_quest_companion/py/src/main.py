"""Command router and stdin-to-stdout event loop for Quest Companion."""

import sys

import metrics
import search
from domain import DomainError
from journal import JournalLog
from lexer import LexError, lex_line, valid_token
from ops import OperationEngine, require_fields, require_only
from registry import QuestRegistry


def error_line(code):
    """Render the one canonical error form."""
    return "ERR " + code


def handle(command, fields, registry, journal, engine):
    """Execute one command and return (output lines, stop flag)."""
    if command in ("EXIT", "QUIT"):
        if fields:
            raise LexError("ARG")
        return [], True
    if command == "REGISTER":
        quest = engine.register(fields)
        return [metrics.render_register(quest, journal.history_size(quest.id))], False
    if command == "UPDATE":
        quest = engine.update(fields)
        return [metrics.render_update(quest, journal.history_size(quest.id))], False
    if command == "ROLLBACK":
        quest, steps = engine.rollback(fields)
        return [metrics.render_rollback(quest, steps, journal.history_size(quest.id))], False
    if command == "FILTER":
        selected = search.filter_quests(registry.all_quests(), fields)
        lines = ["OK FILTER count=%d" % len(selected)]
        for quest in selected:
            lines.append(metrics.render_match(quest))
        return lines, False
    if command == "LEADERBOARD":
        rows, metric = search.leaderboard(registry.all_quests(), fields)
        lines = ["OK LEADERBOARD count=%d metric=%s" % (len(rows), metric)]
        for index, quest in enumerate(rows, 1):
            lines.append(metrics.render_rank(index, quest, metric))
        lines.append(metrics.render_stats(metrics.compute_stats(registry.all_quests())))
        return lines, False
    if command == "INSPECT":
        require_only(fields, {"id"})
        require_fields(fields, ("id",))
        quest_id = fields["id"]
        if not valid_token(quest_id, 24):
            raise LexError("ID")
        quest = registry.get(quest_id)
        if quest is None:
            raise LexError("NOT_FOUND")
        return [metrics.render_quest(quest, journal.history_size(quest_id))], False
    raise LexError("CMD")


def run(stdin):
    """Consume the line protocol until EXIT, QUIT, or EOF."""
    registry = QuestRegistry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in stdin:
        line = raw.rstrip("\n")
        try:
            parsed = lex_line(line)
            if parsed is None:
                continue
            command, fields = parsed
            lines, stop = handle(command, fields, registry, journal, engine)
            for output in lines:
                print(output)
            if stop:
                break
        except (LexError, DomainError) as exc:
            print(error_line(exc.code))
    return 0


def main():
    """CLI entry point."""
    return run(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
