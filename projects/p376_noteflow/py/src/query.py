from collections import deque

import parser
import ranking
import store


def fail(code):
    print(f"ERR {code}")


def collect_flow(state, origin, depth):
    queue = deque([(origin, 0)])
    seen = {origin}
    found = []
    while queue:
        current, distance = queue.popleft()
        if distance >= depth:
            continue
        for other in store.neighbors(state, current):
            if other in seen:
                continue
            seen.add(other)
            note = store.get_note(state, other)
            node_degree = store.degree(state, other)
            item = {"id": other, "depth": distance + 1,
                    "score": ranking.flow_score(note, node_degree),
                    "degree": node_degree, "priority": note["priority"]}
            found.append(item)
            queue.append((other, distance + 1))
    return found


def cmd_flow(state, args):
    if len(args) != 2:
        return fail("SYNTAX")
    origin, depth_text = args
    if not parser.valid_id(origin):
        return fail("ID")
    depth = parser.parse_depth(depth_text)
    if depth is None:
        return fail("DEPTH")
    if not store.has_note(state, origin):
        return fail("NO_NOTE")
    items = collect_flow(state, origin, depth)
    ranking.sort_flow(items)
    print(f"FLOW {len(items)}")
    for item in items:
        print(f"NODE {item['id']} {item['depth']} {item['score']} "
              f"{item['degree']} {item['priority']}")
