"""stdin-to-stdout command router for Ultra Blaster."""

import sys
from typing import Dict, List

import lexer
from metrics import MetricsCalculator
from ops import OperationEngine
from search import SearchQuery


def handle(command: str, args: Dict[str, str], engine: OperationEngine,
           metrics: MetricsCalculator) -> List[str]:
    """Execute one command and return all response lines."""
    if command == "INIT":
        return [engine.init(args)]
    if command == "DEPLOY":
        return [engine.deploy(args)]
    if command == "FIRE":
        return [engine.fire(args)]
    if command == "BOOST":
        return [engine.boost(args)]
    if command == "STEP":
        return [engine.step(args)]
    if command == "UNDO":
        return [engine.undo(args)]
    if command == "REPORT":
        if not engine.active:
            return ["ERR STATE"]
        query = SearchQuery(args)
        world, registry = engine.context()
        enemies = registry.ordered()
        matching = query.matches(enemies)
        selected = query.select(enemies)
        summary = metrics.summarize(enemies)
        lines = [metrics.header(world, summary, len(matching), len(selected))]
        for enemy in selected:
            lines.append(metrics.row(enemy))
        return lines
    return ["ERR UNKNOWN"]


def main() -> None:
    """Consume commands until EOF or an explicit EXIT/QUIT."""
    engine = OperationEngine()
    metrics = MetricsCalculator()
    for raw in sys.stdin:
        try:
            parsed = lexer.tokenize(raw)
            if parsed is None:
                continue
            command, args = parsed
            if command in ("EXIT", "QUIT"):
                break
            for line in handle(command, args, engine, metrics):
                print(line)
        except lexer.LexError as error:
            print(str(error))
        except Exception:
            print("ERR SYNTAX")


if __name__ == "__main__":
    main()
