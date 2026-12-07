import sys

from store import Store
from parser import (ParseError, parse_add, parse_update, parse_delete,
                    parse_route, parse_rank)
from mutations import add_road, update_road, delete_road
from query import shortest_path
from ranking import rank_roads
from analytics import network_stats
from history import undo

def execute(store, history, tokens):
    command = tokens[0]
    args = tokens[1:]
    if command == "ADD_ROAD":
        fields = parse_add(args)
        error = add_road(store, history, *fields)
        return "ERR " + error if error else "OK ADD " + fields[0]
    if command == "UPDATE_ROAD":
        fields = parse_update(args)
        error = update_road(store, history, *fields)
        return "ERR " + error if error else "OK UPDATE " + fields[0]
    if command == "DELETE_ROAD":
        road_id = parse_delete(args)
        error = delete_road(store, history, road_id)
        return "ERR " + error if error else "OK DELETE " + road_id
    if command == "ROUTE":
        src, dst = parse_route(args)
        result, error = shortest_path(store, src, dst)
        if error:
            return "ERR " + error
        cost, hops, path = result
        return "ROUTE %d %d %s" % (cost, hops, " ".join(str(node) for node in path))
    if command == "RANK":
        limit, min_quality, max_traffic = parse_rank(args)
        rows = rank_roads(store, limit, min_quality, max_traffic)
        lines = ["RANK %d" % len(rows)]
        for position, road, road_score in rows:
            lines.append("%d %s %d %d %d %d" % (position, road["id"], road_score,
                         road["distance"], road["traffic"], road["quality"]))
        return "\n".join(lines)
    if command == "STATS":
        if args:
            raise ParseError("BAD_ARGS")
        stats = network_stats(store)
        return ("STATS roads=%d nodes=%d total_distance=%d avg_distance=%d "
                "min_distance=%d max_distance=%d incidents=%d components=%d" %
                (stats["roads"], stats["nodes"], stats["total"], stats["avg"],
                 stats["min"], stats["max"], stats["incidents"], stats["components"]))
    if command == "UNDO":
        if args:
            raise ParseError("BAD_ARGS")
        action = undo(store, history)
        return "ERR EMPTY" if action is None else "UNDO %s %s" % action
    return "ERR UNKNOWN"

def main():
    store = Store()
    history = []
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        tokens = line.split()
        if tokens[0] == "QUIT":
            break
        try:
            print(execute(store, history, tokens))
        except ParseError as error:
            print("ERR " + error.code)

if __name__ == "__main__":
    main()
