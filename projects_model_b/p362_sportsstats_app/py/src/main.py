"""Command router and stdin-to-stdout CLI loop."""
import sys

from lexer import ProtocolError, parse_fields, split_line
from journal import JournalLog
from metrics import render_player, render_ranking, render_summary, summarize
from ops import OperationEngine
from registry import Registry
from search import filter_players, parse_leaderboard, parse_report, rank_players

COMMANDS = ("REGISTER", "RECORD", "UPDATE", "REMOVE", "ROLLBACK",
            "LEADERBOARD", "REPORT")


class Application:
    """Coordinates the registry, journal, mutation engine, and read queries."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.engine = OperationEngine(self.registry, self.journal)

    def execute(self, command, fields):
        if command == "REGISTER":
            return [self.engine.register(fields)]
        if command == "RECORD":
            return [self.engine.record(fields)]
        if command == "UPDATE":
            return [self.engine.update(fields)]
        if command == "REMOVE":
            return [self.engine.remove(fields)]
        if command == "ROLLBACK":
            return [self.engine.rollback(fields)]
        if command == "LEADERBOARD":
            return self.leaderboard(fields)
        if command == "REPORT":
            return self.report(fields)
        raise ProtocolError("SYNTAX", "command=" + command)

    def leaderboard(self, fields):
        metric_name, top, sport, min_games = parse_leaderboard(fields)
        players = filter_players(self.registry, sport, min_games)
        if not players:
            raise ProtocolError("EMPTY", "leaderboard")
        rows = rank_players(players, metric_name, top)
        lines = ["LEADERBOARD metric={} top={}".format(metric_name, top)]
        lines.extend(render_ranking(rows, metric_name))
        lines.append("END count={}".format(len(rows)))
        return lines

    def report(self, fields):
        query = parse_report(fields)
        if query["kind"] == "player":
            player = self.registry.get(query["id"])
            if player is None:
                raise ProtocolError("NOT_FOUND", "id=" + query["id"])
            return [render_player(player)]
        players = filter_players(self.registry, query["sport"], query["min_games"])
        data = summarize(players)
        if data is None:
            raise ProtocolError("EMPTY", "report")
        return render_summary(data)


def main():
    app = Application()
    for line in sys.stdin:
        tokens = split_line(line)
        if not tokens:
            continue
        try:
            command, fields = parse_fields(tokens)
            if command in ("EXIT", "QUIT"):
                if fields:
                    raise ProtocolError("SYNTAX", "exit_fields")
                break
            for output in app.execute(command, fields):
                print(output)
        except ProtocolError as fault:
            message = "ERR " + fault.code
            if fault.detail:
                message += " " + fault.detail
            print(message)
    return 0


if __name__ == "__main__":
    sys.exit(main())
