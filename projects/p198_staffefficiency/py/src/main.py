import sys

import analytics
import history
import mutations
import query
import ranking
import store
from parser import ParseError, parse_int, parse_word, require_count, split_line


def run():
    state = None
    for raw in sys.stdin:
        line = raw.strip()
        if line == "":
            continue
        tokens = split_line(line)
        command = tokens[0].upper()
        try:
            if command == "QUIT":
                require_count(tokens, 1)
                print("OK QUIT")
                return
            if command == "INIT":
                require_count(tokens, 3)
                budget = parse_int(tokens[1], 0, 1000000000)
                capacity = parse_int(tokens[2], 1, 16)
                state = store.create_state(budget, capacity)
                print(f"OK INIT {budget} {capacity}")
                continue
            if state is None:
                print("ERR NOT_INIT")
                continue
            if command == "HIRE":
                require_count(tokens, 5)
                emp_id = parse_int(tokens[1], 1, 1000000000)
                role = parse_word(tokens[2])
                skill = parse_int(tokens[3], 0, 100)
                wage = parse_int(tokens[4], 1, 10000)
                mutations.hire(state, emp_id, role, skill, wage)
                print(f"OK HIRE {emp_id}")
            elif command == "ASSIGN":
                require_count(tokens, 5)
                emp_id = parse_int(tokens[1], 1, 1000000000)
                task = parse_word(tokens[2])
                priority = parse_int(tokens[3], 1, 5)
                effort = parse_int(tokens[4], 1, 100)
                mutations.assign(state, emp_id, task, priority, effort)
                print(f"OK ASSIGN {emp_id} {task} {priority} {effort}")
            elif command == "FEEDBACK":
                require_count(tokens, 3)
                emp_id = parse_int(tokens[1], 1, 1000000000)
                delta = parse_int(tokens[2], -20, 20)
                perf = mutations.feedback(state, emp_id, delta)
                print(f"OK FEEDBACK {emp_id} {perf}")
            elif command == "TRAIN":
                require_count(tokens, 3)
                emp_id = parse_int(tokens[1], 1, 1000000000)
                program = parse_int(tokens[2], 1, 3)
                skill = mutations.train(state, emp_id, program)
                print(f"OK TRAIN {emp_id} {skill} {state['budget']}")
            elif command == "FIRE":
                require_count(tokens, 2)
                emp_id = parse_int(tokens[1], 1, 1000000000)
                mutations.fire(state, emp_id)
                print(f"OK FIRE {emp_id}")
            elif command == "TICK":
                require_count(tokens, 1)
                completed = mutations.tick(state)
                print(f"OK TICK {state['step']} {state['budget']} {completed}")
            elif command == "UNDO":
                require_count(tokens, 1)
                label = history.undo(state)
                if label is None:
                    print("ERR STATE")
                else:
                    print(f"OK UNDO {label}")
            elif command == "LIST":
                require_count(tokens, 1)
                records = query.list_records(state)
                print(f"OK LIST {len(records)}")
                for record in records:
                    print(record)
            elif command == "QUERY":
                require_count(tokens, 2)
                role = parse_word(tokens[1])
                matches = query.query_role(state, role)
                print(f"OK QUERY {len(matches)}")
                for emp in matches:
                    print(query.employee_line(emp))
            elif command == "RANK":
                require_count(tokens, 2)
                limit = parse_int(tokens[1], 1, 100)
                entries = ranking.ranked(state, limit)
                print(f"OK RANK {len(entries)}")
                place = 1
                for emp, score in entries:
                    print(f"R {place} {emp.id} {score}")
                    place += 1
            elif command == "STATS":
                require_count(tokens, 1)
                print(analytics.stats_line(state))
            else:
                print("ERR CMD")
        except ParseError as err:
            print(f"ERR {err.code}")
        except mutations.MutationError as err:
            print(f"ERR {err.code}")


if __name__ == "__main__":
    run()
