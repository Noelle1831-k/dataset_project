"""CLI command router and stdin-to-stdout execution loop."""

import sys

from parser import split_line, parse_command
from store import Store
from mutations import add_vehicle, service_vehicle, drive_vehicle, due_status
from history import undo
from query import due_list, history_rows
from ranking import ranked_rows
from analytics import history_header, rank_header


def run(stream):
    store = Store()
    for raw in stream:
        tokens = split_line(raw)
        if len(tokens) == 0:
            continue
        cmd, args = parse_command(tokens)
        if cmd == "QUIT":
            break
        if cmd == "ERR":
            print("ERR " + args)
            continue
        if cmd == "ADD":
            err, vehicle = add_vehicle(store, args["vid"], args["interval"],
                                       args["odometer"])
            if err is not None:
                print("ERR " + err)
            else:
                print("OK ADD %s %d" % (vehicle.vid, vehicle.next_due))
        elif cmd == "SERVICE":
            err, vehicle = service_vehicle(store, args["vid"], args["mileage"],
                                           args["cost"], args["stype"])
            if err is not None:
                print("ERR " + err)
            else:
                print("OK SERVICE %s %d %d %d" % (
                    vehicle.vid, vehicle.next_due, vehicle.total_cost,
                    vehicle.service_count))
        elif cmd == "DRIVE":
            err, vehicle = drive_vehicle(store, args["vid"], args["miles"])
            if err is not None:
                print("ERR " + err)
            else:
                print("OK DRIVE %s %d %s" % (
                    vehicle.vid, vehicle.odometer, due_status(vehicle)))
        elif cmd == "DUE":
            rows = due_list(store, args["window"])
            print("DUE %d" % len(rows))
            for remaining, vid, next_due in rows:
                print("D %s %d %d" % (vid, remaining, next_due))
        elif cmd == "HIST":
            vehicle = store.find(args["vid"])
            if vehicle is None:
                print("ERR NOENT")
            else:
                print(history_header(vehicle))
                for event in history_rows(vehicle):
                    print("E %d %d %s" % (event.mileage, event.cost,
                                          event.stype))
        elif cmd == "RANK":
            rows = ranked_rows(store, args["top"])
            print(rank_header(len(rows), store))
            for row in rows:
                print("V %d %s %d %d %d" % row)
        elif cmd == "UNDO":
            kind = undo(store)
            if kind is None:
                print("ERR EMPTY")
            else:
                print("OK UNDO " + kind)
    return 0


def main():
    code = run(sys.stdin)
    return code


if __name__ == "__main__":
    sys.exit(main())
