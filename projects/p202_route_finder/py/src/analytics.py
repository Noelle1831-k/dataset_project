from query import is_incident

def find(parent, node):
    while parent[node] != node:
        parent[node] = parent[parent[node]]
        node = parent[node]
    return node

def union(parent, rank, left, right):
    root_a = find(parent, left)
    root_b = find(parent, right)
    if root_a == root_b:
        return False
    if rank[root_a] < rank[root_b]:
        root_a, root_b = root_b, root_a
    parent[root_b] = root_a
    if rank[root_a] == rank[root_b]:
        rank[root_a] += 1
    return True

def components(store):
    nodes = store.node_ids()
    if not nodes:
        return 0
    parent = {node: node for node in nodes}
    rank = {node: 0 for node in nodes}
    for road in store.all():
        union(parent, rank, road["a"], road["b"])
    roots = {find(parent, node) for node in nodes}
    return len(roots)

def network_stats(store):
    roads = store.all()
    count = len(roads)
    if count == 0:
        return {"roads": 0, "nodes": 0, "total": 0, "avg": 0,
                "min": 0, "max": 0, "incidents": 0, "components": 0}
    total = sum(road["distance"] for road in roads)
    distances = [road["distance"] for road in roads]
    return {"roads": count, "nodes": len(store.node_ids()), "total": total,
            "avg": total // count, "min": min(distances), "max": max(distances),
            "incidents": sum(1 for road in roads if is_incident(road)),
            "components": components(store)}
