"""Predicate filtering and deterministic multi-key leaderboards."""

from typing import Dict, List

import domain
import lexer

FILTERS = ("all", "alive", "destroyed", "critical")
SORTS = ("id", "hull", "threat", "bounty")
ORDERS = ("asc", "desc")


class SearchQuery:
    """An immutable report filter/sort specification."""

    def __init__(self, args: Dict[str, str]) -> None:
        lexer.no_extra_args(args, ("filter", "sort", "order", "limit"))
        self.filter = lexer.choice_arg(args, "filter", "all", FILTERS)
        self.sort_key = lexer.choice_arg(args, "sort", "id", SORTS)
        self.order = lexer.choice_arg(args, "order", "asc", ORDERS)
        self.limit = lexer.int_arg(args, "limit", 10, 1, 50)

    def accepts(self, enemy: Dict[str, object]) -> bool:
        hull = int(enemy["hull"])
        if self.filter == "alive":
            return hull > 0
        if self.filter == "destroyed":
            return hull <= 0
        if self.filter == "critical":
            return hull > 0 and hull <= int(enemy["threat"]) * 5
        return True

    def matches(self, enemies: List[Dict[str, object]]) -> List[Dict[str, object]]:
        return [enemy for enemy in enemies if self.accepts(enemy)]

    def rank(self, enemies: List[Dict[str, object]]) -> List[Dict[str, object]]:
        rows = self.matches(enemies)
        if self.sort_key == "id":
            rows.sort(key=lambda enemy: str(enemy["id"]), reverse=self.order == "desc")
        elif self.order == "desc":
            rows.sort(key=lambda enemy: (-int(enemy[self.sort_key]), str(enemy["id"])))
        else:
            rows.sort(key=lambda enemy: (int(enemy[self.sort_key]), str(enemy["id"])))
        return rows

    def select(self, enemies: List[Dict[str, object]]) -> List[Dict[str, object]]:
        return self.rank(enemies)[:self.limit]
