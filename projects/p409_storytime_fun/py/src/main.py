"""Command dispatcher and stdin -> stdout execution loop."""

import sys

import mutations
from analytics import stats_line
from history import History
from parser import parse_int, tokenize, valid_id, valid_theme
from query import find_scenes, quiz_points, total_words
from ranking import rank_stories, readiness
from store import get_story, init_state, scene_count


def dispatch(state, history, tokens):
    cmd = tokens[0].upper()
    args = tokens[1:]
    if cmd == "CREATE":
        return mutations.create_story(state, history, args)
    if cmd == "ADD":
        return mutations.add_scene(state, history, args)
    if cmd == "EDIT":
        return mutations.edit_scene(state, history, args)
    if cmd == "QUIZ":
        return mutations.attach_quiz(state, history, args)
    if cmd == "REMOVE":
        return mutations.remove_scene(state, history, args)
    if cmd == "UNDO":
        depth = history.undo(state)
        if depth is None:
            return "ERR EMPTY"
        return "UNDO " + str(depth)
    if cmd == "PLAY":
        if len(args) != 1 or not valid_id(args[0]):
            return "ERR ARG"
        story = get_story(state, args[0])
        if story is None:
            return "ERR NOENT"
        total = total_words(story)
        quiz = quiz_points(story)
        return "PLAY " + story["id"] + " " + str(readiness(story)) + " " + str(total) + " " + \
            str(scene_count(story)) + " " + str(quiz)
    if cmd == "RANK":
        if len(args) != 1:
            return "ERR ARG"
        limit = parse_int(args[0], 1, 10)
        if limit is None:
            return "ERR ARG"
        rows = rank_stories(state, limit)
        lines = ["RANK " + str(len(rows))]
        for row in rows:
            lines.append("R " + row["id"] + " " + str(row["score"]) + " " + str(row["words"]))
        lines.append("END")
        return "\n".join(lines)
    if cmd == "STATS":
        if len(args) != 1 or not valid_id(args[0]):
            return "ERR ARG"
        story = get_story(state, args[0])
        if story is None:
            return "ERR NOENT"
        return stats_line(story)
    if cmd == "FIND":
        if len(args) != 2 or not valid_theme(args[0]):
            return "ERR ARG"
        floor = parse_int(args[1], 0, 5000)
        if floor is None:
            return "ERR ARG"
        matches = find_scenes(state, args[0], floor)
        lines = ["FIND " + str(len(matches))]
        for match in matches:
            lines.append("F " + match["story"] + " " + match["scene"] + " " + str(match["words"]))
        lines.append("END")
        return "\n".join(lines)
    if cmd == "QUIT":
        return None
    return "ERR CMD"


def main():
    state = init_state()
    history = History()
    for line in sys.stdin:
        tokens = tokenize(line)
        if not tokens:
            continue
        output = dispatch(state, history, tokens)
        if output is None:
            break
        print(output)
    return 0


if __name__ == "__main__":
    sys.exit(main())
