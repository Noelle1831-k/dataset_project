"""CLI router and stdin-to-stdout event loop."""

import sys

import lexer
import metrics
import search
from lexer import LexError
from ops import OperationEngine


class Cli:
    """Thin command adapter around the stateful operation engine."""

    def __init__(self):
        self.engine = OperationEngine()

    def handle(self, command, pairs):
        if command in ("EXIT", "QUIT"):
            lexer.no_args(pairs)
            return [], True
        if command == "INIT":
            return self.handle_init(pairs), False
        if command == "LINK":
            return self.handle_link(pairs), False
        if command == "UNDO":
            return self.handle_undo(pairs), False
        if command == "QUERY":
            return self.handle_query(pairs), False
        if command == "EVAL":
            lexer.no_args(pairs)
            board = self.engine.require_board()
            stats = metrics.compute_metrics(self.engine.registry.all_links())
            return metrics.render_eval(board, self.engine.registry, stats), False
        if command == "STATE":
            lexer.no_args(pairs)
            board = self.engine.require_board()
            return metrics.render_state(board, self.engine.registry), False
        raise LexError("SYNTAX")

    def handle_init(self, pairs):
        lexer.ensure_allowed(pairs, {"rows", "cols", "level", "colors"})
        rows = lexer.in_range(lexer.get_int(pairs, "rows", 6), 4, 8)
        cols = lexer.in_range(lexer.get_int(pairs, "cols", 6), 4, 8)
        level = lexer.in_range(lexer.get_int(pairs, "level", 1), 1, 5)
        colors = lexer.in_range(lexer.get_int(pairs, "colors", 3), 2, 4)
        board = self.engine.start(rows, cols, level, colors)
        return ["INIT rows={} cols={} level={} colors={} moves={} target={}".format(
            rows, cols, level, colors, board.moves, board.target)]

    def handle_link(self, pairs):
        lexer.ensure_allowed(pairs, {"r1", "c1", "r2", "c2"})
        r1 = lexer.get_required(pairs, "r1") - 1
        c1 = lexer.get_required(pairs, "c1") - 1
        r2 = lexer.get_required(pairs, "r2") - 1
        c2 = lexer.get_required(pairs, "c2") - 1
        event = self.engine.link(r1, c1, r2, c2)
        lines = ["LINK id={} color={} size={} combo={} gain={} score={} moves={}".format(
            event["id"], event["color"], event["size"], event["combo"],
            event["gain"], event["score"], event["moves"])]
        if event["combo"] >= 3:
            lines.append("ALERT COMBO combo={}".format(event["combo"]))
        if event["crossed"]:
            lines.append("ALERT TARGET score={} target={}".format(event["score"], event["target"]))
        if event["moves"] == 0:
            lines.append("ALERT MOVES_LEFT moves=0")
        return lines

    def handle_undo(self, pairs):
        lexer.ensure_allowed(pairs, {"n"})
        count = lexer.in_range(lexer.get_int(pairs, "n", 1), 1, 100)
        result = self.engine.undo(count)
        return ["UNDO count={} depth={} score={} moves={}".format(
            result["count"], result["depth"], result["score"], result["moves"])]

    def handle_query(self, pairs):
        board = self.engine.require_board()
        lexer.ensure_allowed(pairs, {"id", "color", "min_size", "sort", "limit"})
        link_id = pairs.get("id")
        color = lexer.in_range(lexer.get_int(pairs, "color"), 1, board.colors) if "color" in pairs else None
        min_size = lexer.in_range(lexer.get_int(pairs, "min_size"), 1, 64) if "min_size" in pairs else None
        mode = pairs.get("sort", "score").lower()
        if not search.is_valid_sort(mode):
            raise LexError("ARG")
        limit = lexer.in_range(lexer.get_int(pairs, "limit", 10), 1, 100)
        links = self.engine.registry.all_links()
        if link_id is not None:
            chosen = self.engine.registry.get(link_id)
            if chosen is None:
                raise LexError("NOT_FOUND")
            links = [chosen]
        filtered = search.filter_links(links, color, min_size)
        selected = search.select_links(filtered, mode, limit)
        lines = ["QUERY matched={} returned={}".format(len(filtered), len(selected))]
        for link in selected:
            lines.append("CHAIN id={} color={} size={} score={} combo={}".format(
                link.id, link.color, link.size, link.score, link.combo))
        return lines


def main():
    cli = Cli()
    for raw in sys.stdin:
        if not raw.strip():
            continue
        try:
            command, pairs = lexer.tokenize(raw)
            lines, stop = cli.handle(command, pairs)
            for line in lines:
                print(line)
            if stop:
                break
        except LexError as error:
            print("ERR " + error.code)
        except Exception:
            print("ERR INTERNAL")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
