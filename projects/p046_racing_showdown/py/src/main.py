"""stdin -> stdout command router for the Racing Showdown engine."""

import sys

from parser import parse_command
from store import Garage
from history import Timeline
from mutations import cmd_car, cmd_upgrade, cmd_race, cmd_feat
from query import cmd_list
from ranking import cmd_rank
from analytics import cmd_stats


def dispatch(garage, timeline, verb, args):
    """Route one parsed command; returns the printable block or an ERR code."""
    if verb == "CAR":
        text, record = cmd_car(garage, args)
    elif verb == "UPGRADE":
        text, record = cmd_upgrade(garage, args)
    elif verb == "RACE":
        text, record = cmd_race(garage, args)
    elif verb == "FEAT":
        text, record = cmd_feat(garage, args)
    elif verb == "UNDO":
        if len(args) != 0:
            return "ERR BAD_ARG"
        action = timeline.undo(garage)
        if action is None:
            return "ERR NO_UNDO"
        return "OK UNDO " + action
    elif verb == "LIST":
        return cmd_list(garage, args)
    elif verb == "RANK":
        return cmd_rank(garage, args)
    elif verb == "STATS":
        return cmd_stats(garage, args)
    else:
        return "ERR BAD_CMD"
    timeline.push(record)
    return text


def run(lines, out):
    garage = Garage()
    timeline = Timeline()
    for raw in lines:
        verb, args = parse_command(raw)
        if verb is None:
            continue
        if verb == "QUIT":
            break
        block = dispatch(garage, timeline, verb, args)
        out.write(block + "\n")


def main():
    data = sys.stdin.read()
    run(data.split("\n"), sys.stdout)


if __name__ == "__main__":
    main()
