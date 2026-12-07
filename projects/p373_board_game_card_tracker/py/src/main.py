"""Line-protocol command router and stdin/stdout execution loop."""

import sys

from analytics import compute_stats, format_stats
from history import undo_last
from mutations import add_card, remove_card, update_card
from parser import (
    CliError, parse_condition, parse_ident, parse_int, parse_rank,
    parse_search, parse_tags, parse_update, words,
)
from query import format_card, search_cards
from ranking import metric_for, rank_cards
from store import new_state


def dispatch(state, tokens):
    command = tokens[0].upper()
    if command == "ADD":
        if len(tokens) != 7:
            raise CliError("SYNTAX")
        cid = parse_int(tokens[1], 1, 9999)
        name = parse_ident(tokens[2], 1, 18)
        qty = parse_int(tokens[3], 1, 99)
        cond = parse_condition(tokens[4])
        folder = parse_ident(tokens[5], 1, 12)
        tags = parse_tags(tokens[6])
        return ["OK ADD {} {}".format(cid, add_card(
            state, cid, name, qty, cond, folder, tags
        ))]
    if command == "UPDATE":
        cid, field, value = parse_update(tokens[1:])
        update_card(state, cid, field, value)
        return ["OK UPDATE {}".format(cid)]
    if command == "REMOVE":
        if len(tokens) != 2:
            raise CliError("SYNTAX")
        cid = parse_int(tokens[1], 1, 9999)
        remove_card(state, cid)
        return ["OK REMOVE {}".format(cid)]
    if command == "SEARCH":
        folder, tag, minimum, min_qty = parse_search(tokens[1:])
        cards = search_cards(state, folder, tag, minimum, min_qty)
        return ["RESULT {}".format(len(cards))] + [format_card(c) for c in cards]
    if command == "RANK":
        count, key = parse_rank(tokens[1:])
        cards = rank_cards(state, count, key)
        rows = ["RANK {}".format(len(cards))]
        for pos, card in enumerate(cards, 1):
            rows.append("{} {} {} {}".format(
                pos, card.id, card.name, metric_for(card, key)
            ))
        return rows
    if command == "STATS":
        if len(tokens) != 1:
            raise CliError("SYNTAX")
        return format_stats(compute_stats(state))
    if command == "UNDO":
        if len(tokens) != 1:
            raise CliError("SYNTAX")
        result = undo_last(state)
        if result is None:
            raise CliError("EMPTY")
        return ["UNDO {} {}".format(result[0], result[1])]
    raise CliError("SYNTAX")


def run_stream(stream):
    state = new_state()
    for line in stream:
        tokens = words(line)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT" and len(tokens) == 1:
            break
        try:
            rows = dispatch(state, tokens)
        except CliError as error:
            rows = ["ERR {}".format(error.code)]
        for row in rows:
            print(row)


def main():
    run_stream(sys.stdin)


if __name__ == "__main__":
    main()
