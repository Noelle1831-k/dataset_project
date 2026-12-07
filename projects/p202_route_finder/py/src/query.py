def edge_cost(road):
    factor = 10000 + (road["traffic"] - 1) * 600 + (10 - road["quality"]) * 400
    return (road["distance"] * factor) // 10000

def matches_filters(road, min_quality, max_traffic):
    return road["quality"] >= min_quality and road["traffic"] <= max_traffic

def is_incident(road):
    return road["traffic"] >= 8 or road["quality"] <= 3

def shortest_path(store, src, dst):
    nodes = store.node_ids()
    if src not in nodes or dst not in nodes:
        return None, "NOT_FOUND"
    if src == dst:
        return (0, 0, (src,)), None
    graph = store.adjacency()
    best = {src: (0, 0, (src,))}
    done = set()
    while len(done) < len(nodes):
        open_nodes = [node for node in nodes if node not in done and node in best]
        if not open_nodes:
            break
        current = min(open_nodes, key=lambda node: best[node])
        done.add(current)
        if current == dst:
            break
        for neighbor, road in graph.get(current, []):
            if neighbor in done:
                continue
            cost, hops, path = best[current]
            candidate = (cost + edge_cost(road), hops + 1, path + (neighbor,))
            if neighbor not in best or candidate < best[neighbor]:
                best[neighbor] = candidate
    if dst not in best or dst not in done:
        return None, "NO_ROUTE"
    cost, hops, path = best[dst]
    return (cost, hops, path), None
