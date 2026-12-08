"""Predicate filtering, range scans, and deterministic multi-key ordering."""
from __future__ import annotations

from domain import COND_WEIGHTS, Card, normalize_condition
from lexer import LexError
from registry import Repository


def _matches(card: Card, query: dict[str, str]) -> bool:
    """Test every exact and range predicate without short-circuit surprises."""
    if "id" in query and card.card_id != query["id"]:
        return False
    if "name" in query and card.name != query["name"]:
        return False
    if "folder" in query and card.folder != query["folder"]:
        return False
    if "tag" in query and card.tag != query["tag"]:
        return False
    if "cond" in query and card.condition != normalize_condition(query["cond"]):
        return False
    if card.qty < int(query.get("minqty", "1")):
        return False
    if card.qty > int(query.get("maxqty", "999")):
        return False
    if card.value < int(query.get("minvalue", "0")):
        return False
    if card.value > int(query.get("maxvalue", "9999")):
        return False
    return True


def _sort_value(card: Card, key: str) -> object:
    """Return the comparable primary value for a requested sort key."""
    if key == "name":
        return card.name
    if key == "value":
        return card.value
    if key == "qty":
        return card.qty
    if key == "cond":
        return COND_WEIGHTS[card.condition]
    if key == "score":
        return card.score()
    return card.card_id


def search_cards(repository: Repository, query: dict[str, str]) -> list[str]:
    """Filter the repository, order it, and render the bounded result set."""
    key = query.get("sort", "id")
    if key not in {"id", "name", "value", "qty", "cond", "score"}:
        raise LexError("ARG")
    order = query.get("order", "asc")
    if order not in {"asc", "desc"}:
        raise LexError("ARG")
    hits = [card for card in repository.all_cards() if _matches(card, query)]
    hits.sort(key=lambda card: card.card_id)
    hits.sort(key=lambda card: _sort_value(card, key), reverse=order == "desc")
    limit = int(query.get("limit", "100"))
    hits = hits[:limit]
    lines = [f"SEARCH count={len(hits)}"]
    lines.extend(card.line() for card in hits)
    return lines
