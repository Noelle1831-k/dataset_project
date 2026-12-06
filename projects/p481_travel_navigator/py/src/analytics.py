"""Aggregate statistics: counts, connected components, integer mean minutes."""

def find_root(parent, node):
    root = node
    while parent[root] != root:
        root = parent[root]
    while parent[node] != root:
        parent[node], node = root, parent[node]
    return root


def component_count(store):
    parent = {}
    for pid in store.places:
        parent[pid] = pid
    for route in store.routes.values():
        if route.src not in parent or route.dst not in parent:
            continue
        left = find_root(parent, route.src)
        right = find_root(parent, route.dst)
        if left == right:
            continue
        if left < right:
            parent[right] = left
        else:
            parent[left] = right
    roots = 0
    for pid in parent:
        if find_root(parent, pid) == pid:
            roots += 1
    return roots


def mean_minutes(store):
    total = 0
    count = 0
    for route in store.routes.values():
        total += route.minutes
        count += 1
    if count == 0:
        return 0
    return total // count


def stats(store):
    line = "STATS places=" + str(store.place_count())
    line += " routes=" + str(store.route_count())
    line += " landmarks=" + str(store.landmark_count())
    line += " contacts=" + str(store.contact_count())
    line += " components=" + str(component_count(store))
    line += " avgmin=" + str(mean_minutes(store))
    return line

