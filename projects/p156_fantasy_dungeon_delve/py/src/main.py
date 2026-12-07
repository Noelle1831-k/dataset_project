import analytics
import history
import mutations
import parser
import query
import ranking
import store
import sys


def _integer(text):
    try:
        return parser.parse_int(text)
    except ValueError:
        return None


def execute(game, tokens):
    cmd = tokens[0].upper()
    if cmd == "INIT":
        if len(tokens) != 4:
            return ["ERR SYNTAX"]
        values = [_integer(token) for token in tokens[1:]]
        if any(value is None for value in values):
            return ["ERR SYNTAX"]
        gold, hp, capacity = values
        if gold < 0 or gold > 1000000000 or hp < 1 or hp > 1000000000 or capacity < 1 or capacity > 1000:
            return ["ERR DOMAIN"]
        game.reset(gold, hp, capacity)
        return ["OK INIT"]
    if cmd == "ADD":
        if len(tokens) != 5 or not parser.is_identifier(tokens[1]):
            return ["ERR SYNTAX"]
        values = [_integer(token) for token in tokens[2:]]
        if any(value is None for value in values):
            return ["ERR SYNTAX"]
        depth, threat, reward = values
        if not parser.in_range(depth, 1, 100) or not parser.in_range(threat, 1, 1000) or not parser.in_range(reward, 0, 100000):
            return ["ERR DOMAIN"]
        return [mutations.add_room(game, tokens[1], depth, threat, reward)]
    if cmd == "UPDATE":
        if len(tokens) != 4 or not parser.is_identifier(tokens[1]):
            return ["ERR SYNTAX"]
        values = [_integer(token) for token in tokens[2:]]
        if any(value is None for value in values):
            return ["ERR SYNTAX"]
        threat, reward = values
        if not parser.in_range(threat, 1, 1000) or not parser.in_range(reward, 0, 100000):
            return ["ERR DOMAIN"]
        return [mutations.update_room(game, tokens[1], threat, reward)]
    if cmd == "REMOVE":
        if len(tokens) != 2 or not parser.is_identifier(tokens[1]):
            return ["ERR SYNTAX"]
        return [mutations.remove_room(game, tokens[1])]
    if cmd == "DELVE":
        if len(tokens) != 3 or not parser.is_identifier(tokens[1]):
            return ["ERR SYNTAX"]
        power = _integer(tokens[2])
        if power is None:
            return ["ERR SYNTAX"]
        if power < 0 or power > 1000000000:
            return ["ERR DOMAIN"]
        return [mutations.delve(game, tokens[1], power)]
    if cmd == "UNDO":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        return [history.undo(game)]
    if cmd == "QUERY":
        return query.query_rooms(game, tokens[1:])
    if cmd == "RANK":
        if len(tokens) != 2:
            return ["ERR SYNTAX"]
        limit = _integer(tokens[1])
        if limit is None:
            return ["ERR SYNTAX"]
        return ranking.rank_rooms(game, limit)
    if cmd == "STATS":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        return [analytics.build_stats(game)]
    return ["ERR SYNTAX"]


def main():
    game = store.Game()
    for line in sys.stdin:
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        for output in execute(game, tokens):
            print(output)
    return 0


if __name__ == "__main__":
    main()
