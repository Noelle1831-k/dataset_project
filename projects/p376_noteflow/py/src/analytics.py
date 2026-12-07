import parser
import ranking
import store


def fail(code):
    print(f"ERR {code}")


def connected_components(state):
    seen = set()
    components = 0
    for origin in store.sorted_ids(state):
        if origin in seen:
            continue
        components += 1
        stack = [origin]
        seen.add(origin)
        while stack:
            current = stack.pop()
            for other in store.neighbors(state, current):
                if other not in seen:
                    seen.add(other)
                    stack.append(other)
    return components


def enum_counts(state, notes, field, size):
    counts = [0] * size
    for note in notes:
        index = note[field]
        if 0 <= index < size:
            counts[index] += 1
    return counts


def cmd_stats(state, args):
    if len(args) != 0:
        return fail("SYNTAX")
    notes = store.all_notes(state)
    count = len(notes)
    total = 0
    for note in notes:
        total += note["priority"]
    average = total // count if count > 0 else 0
    priorities = sorted(note["priority"] for note in notes)
    median = priorities[(count - 1) // 2] if count > 0 else 0
    pairs = [(note["id"], store.degree(state, note["id"])) for note in notes]
    hub_id, hub_degree = ranking.pick_hub(pairs)
    templates = enum_counts(state, notes, "template", 3)
    colors = enum_counts(state, notes, "color", 5)
    fonts = enum_counts(state, notes, "font", 3)
    print("STATS")
    print(f"NOTES {count}")
    print(f"LINKS {store.edge_count(state)}")
    print(f"AVGPRI {average}")
    print(f"MEDIAN {median}")
    print(f"HUB {hub_id} {hub_degree}")
    print(f"COMPONENTS {connected_components(state)}")
    print("TEMPLATES " + " ".join(str(value) for value in templates))
    print("COLORS " + " ".join(str(value) for value in colors))
    print("FONTS " + " ".join(str(value) for value in fonts))
