import sys

import analytics
import history
import mutations
import parser
import ranking
import store


def process(parts, session):
    command = parts[0]
    if command == "INIT":
        if len(parts) != 3:
            return ["ERR BAD_ARGS"], session
        track = parser.parse_bounded(parts[1], 1000, 9000)
        level = parser.parse_bounded(parts[2], 1, 5)
        if track is None or level is None:
            return ["ERR BAD_ARGS"], session
        session = store.new_session(track, level)
        return ["OK INIT"], session
    if command == "QUIT":
        return None, session
    if session is None:
        return ["ERR NO_INIT"], session
    if command == "ADD":
        if len(parts) != 5 or not parser.valid_id(parts[1]):
            return ["ERR BAD_ARGS"], session
        power = parser.parse_bounded(parts[2], 100, 900)
        grip = parser.parse_bounded(parts[3], 100, 900)
        weight = parser.parse_bounded(parts[4], 800, 2000)
        if power is None or grip is None or weight is None:
            return ["ERR BAD_ARGS"], session
        return [mutations.add(session, parts[1], power, grip, weight)], session
    if command == "TUNE":
        if len(parts) != 5 or not parser.valid_id(parts[1]):
            return ["ERR BAD_ARGS"], session
        power = parser.parse_bounded(parts[2], 100, 900)
        grip = parser.parse_bounded(parts[3], 100, 900)
        weight = parser.parse_bounded(parts[4], 800, 2000)
        if power is None or grip is None or weight is None:
            return ["ERR BAD_ARGS"], session
        return [mutations.tune(session, parts[1], power, grip, weight)], session
    if command == "DEL":
        if len(parts) != 2 or not parser.valid_id(parts[1]):
            return ["ERR BAD_ARGS"], session
        return [mutations.delete(session, parts[1])], session
    if command == "RUN":
        if len(parts) < 3 or len(parts) > 7:
            return ["ERR BAD_ARGS"], session
        if not parser.valid_id(parts[1]) or not parser.valid_id(parts[2]):
            return ["ERR BAD_ARGS"], session
        angles = []
        for token in parts[3:]:
            angle = parser.parse_bounded(token, -180, 180)
            if angle is None or angle == 0:
                return ["ERR BAD_ARGS"], session
            angles.append(angle)
        return [mutations.run_drift(session, parts[1], parts[2], angles)], session
    if command == "UNDO":
        if len(parts) != 2:
            return ["ERR BAD_ARGS"], session
        steps = parser.parse_bounded(parts[1], 1, 100)
        if steps is None:
            return ["ERR BAD_ARGS"], session
        count = history.undo(session, steps)
        return ["OK UNDO " + str(count)], session
    if command == "TOP":
        if len(parts) != 2 and len(parts) != 3:
            return ["ERR BAD_ARGS"], session
        limit = parser.parse_bounded(parts[1], 1, 100)
        minimum = 0
        if len(parts) == 3:
            minimum = parser.parse_bounded(parts[2], 0, 1000000)
        if limit is None or minimum is None:
            return ["ERR BAD_ARGS"], session
        return ranking.top_lines(session, limit, minimum), session
    if command == "STATS":
        if len(parts) != 1:
            return ["ERR BAD_ARGS"], session
        return [analytics.stats_line(session)], session
    return ["ERR UNKNOWN_CMD"], session


def main():
    session = None
    for line in sys.stdin:
        parts = parser.split_line(line)
        if not parts:
            continue
        lines, session = process(parts, session)
        if lines is None:
            break
        for text in lines:
            print(text)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
