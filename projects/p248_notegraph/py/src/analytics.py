"""Aggregate graph statistics and single-line report formatting."""


def undirected_adjacency(graph):
    ids = graph.node_ids()
    adj = {}
    for node_id in ids:
        adj[node_id] = []
    for key in graph.edge_keys():
        src, dst = key
        adj[src].append(dst)
        adj[dst].append(src)
    for node_id in ids:
        adj[node_id].sort()
    return adj


def component_count(graph):
    adj = undirected_adjacency(graph)
    seen = set()
    total = 0
    for start in graph.node_ids():
        if start in seen:
            continue
        total += 1
        queue = [start]
        seen.add(start)
        head = 0
        while head < len(queue):
            cur = queue[head]
            head += 1
            for nxt in adj[cur]:
                if nxt not in seen:
                    seen.add(nxt)
                    queue.append(nxt)
    return total


def median_weight(graph):
    weights = []
    for node_id in graph.node_ids():
        weights.append(graph.nodes[node_id]["weight"])
    if len(weights) == 0:
        return 0
    weights.sort()
    mid = len(weights) // 2
    if len(weights) % 2 == 1:
        return weights[mid]
    return (weights[mid - 1] + weights[mid]) // 2


def stats_line(graph):
    ids = graph.node_ids()
    n = len(ids)
    m = len(graph.edges)
    total_weight = 0
    isolated = 0
    max_indeg = 0
    for node_id in ids:
        weight = graph.nodes[node_id]["weight"]
        total_weight += weight
        if graph.degree(node_id) == 0:
            isolated += 1
        if graph.indeg[node_id] > max_indeg:
            max_indeg = graph.indeg[node_id]
    mean = 0 if n == 0 else total_weight // n
    components = component_count(graph)
    median = median_weight(graph)
    return "STATS nodes=%d edges=%d total_weight=%d mean=%d median=%d components=%d isolated=%d max_indegree=%d" % (
        n, m, total_weight, mean, median, components, isolated, max_indeg)
