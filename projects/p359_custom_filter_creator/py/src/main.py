"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def stats_report(state):
    images = len(state["images"])
    filters = len(state["filters"])
    pixels = 0
    for image in state["images"].values():
        pixels += image["w"] * image["h"]
    avg_mean = 0
    if images > 0:
        avg_mean = analytics.sum_of_means(state) // images
    return "OK STATS %d %d %d %d %d %d" % (
        images, filters, pixels, state["applies"], state["undos"], avg_mean)


def dispatch(state, tokens):
    command = tokens[0]
    if command == "IMAGE":
        return mutations.create_image(state, tokens)
    if command == "FILTER":
        return mutations.define_filter(state, tokens)
    if command == "APPLY":
        return mutations.apply_filter(state, tokens)
    if command == "PREVIEW":
        return query.preview(state, tokens)
    if command == "QUERY":
        return query.query_image(state, tokens)
    if command == "HIST":
        return query.histogram(state, tokens)
    if command == "RANK":
        return ranking.rank_images(state, tokens)
    if command == "UNDO":
        if len(tokens) != 1:
            return "ERR SYNTAX"
        entry = history.undo_last(state)
        if entry is None:
            return "ERR EMPTY_HISTORY"
        return "OK UNDO %s %s" % (entry["kind"], entry["id"])
    if command == "STATS":
        if len(tokens) != 1:
            return "ERR SYNTAX"
        return stats_report(state)
    return "ERR UNKNOWN_CMD"


def run(lines):
    state = store.init_state()
    for raw in lines:
        tokens = parser.split_tokens(raw)
        if len(tokens) == 0:
            continue
        if parser.is_quit(tokens):
            break
        output = dispatch(state, tokens)
        if output is not None:
            print(output)


def main():
    run(sys.stdin)


if __name__ == "__main__":
    main()
