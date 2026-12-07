"""Graph reachability, impact sets and minimal circular-dependency search."""

from store import MAX_NODES


def reverse_reach(store, origin):
    """All transitive dependents of origin, ascending, origin itself excluded."""
    visited = set([origin])
    queue = [origin]
    while queue:
        current = queue.pop(0)
        for pred in store.incoming(current):
            if pred not in visited:
                visited.add(pred)
                queue.append(pred)
    result = []
    for nid in visited:
        if nid != origin:
            result.append(nid)
    result.sort()
    return result


def reaches(store, start, target):
    visited = set()
    stack = [start]
    while stack:
        current = stack.pop()
        if current == target:
            return True
        if current in visited:
            continue
        visited.add(current)
        for nxt in store.outgoing(current):
            if nxt not in visited:
                stack.append(nxt)
    return False


def cycle_through(store, start):
    """Shortest directed cycle through start whose interior ids all exceed start."""
    visited = set([start])
    frontier = [(start, [start])]
    depth = 0
    while frontier and depth < MAX_NODES:
        returning = None
        nxt = {}
        for current, path in frontier:
            for dst in store.outgoing(current):
                if dst == start:
                    if depth + 1 >= 2:
                        candidate = path + [start]
                        if returning is None or candidate < returning:
                            returning = candidate
                    continue
                if dst <= start or dst in visited:
                    continue
                extended = path + [dst]
                if dst not in nxt or extended < nxt[dst]:
                    nxt[dst] = extended
        if returning is not None:
            return returning[:-1]
        for dst in nxt:
            visited.add(dst)
        frontier = [(dst, nxt[dst]) for dst in nxt]
        depth += 1
    return None


def find_cycle(store):
    """Canonical minimal cycle: shortest, then lexicographically smallest ids."""
    best = None
    for nid in store.all_ids():
        cycle = cycle_through(store, nid)
        if cycle is None:
            continue
        if best is None or (len(cycle), cycle) < (len(best), best):
            best = cycle
    return best


def nodes_on_cycle(store):
    count = 0
    for nid in store.all_ids():
        for succ in store.outgoing(nid):
            if reaches(store, succ, nid):
                count += 1
                break
    return count


def ids_of_kind(store, kind):
    result = []
    for node in store.nodes:
        if node.kind == kind:
            result.append(node.id)
    result.sort()
    return result
