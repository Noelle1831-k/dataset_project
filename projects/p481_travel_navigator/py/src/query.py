"""Graph scans: undirected adjacency, Dijkstra, path and nearby queries."""

import heapq

INF = 1 << 60


def build_adj(store):
    adj = {}
    for pid in store.places:
        adj[pid] = []
    for route in store.routes.values():
        if route.src in adj and route.dst in adj:
            adj[route.src].append((route.dst, route.minutes))
            adj[route.dst].append((route.src, route.minutes))
    return adj


def shortest(store, start):
    """Dijkstra keyed by (minutes, hops, node) with smallest-predecessor ties."""
    adj = build_adj(store)
    dist = {pid: INF for pid in adj}
    hops = {pid: INF for pid in adj}
    prev = {pid: 0 for pid in adj}
    if start not in adj:
        return dist, hops, prev
    dist[start] = 0
    hops[start] = 0
    heap = [(0, 0, start)]
    while heap:
        cur, used, node = heapq.heappop(heap)
        if cur > dist[node] or (cur == dist[node] and used > hops[node]):
            continue
        for nxt, weight in adj[node]:
            nd = cur + weight
            nh = used + 1
            better = nd < dist[nxt] or (nd == dist[nxt] and nh < hops[nxt])
            if better:
                dist[nxt] = nd
                hops[nxt] = nh
                prev[nxt] = node
                heapq.heappush(heap, (nd, nh, nxt))
            elif nd == dist[nxt] and nh == hops[nxt] and node < prev[nxt]:
                prev[nxt] = node
    return dist, hops, prev


def route(store, src, dst):
    if src == dst:
        return "ROUTE 0 0 " + str(src)
    dist, hops, prev = shortest(store, src)
    if dist.get(dst, INF) >= INF:
        return "ERR NO_PATH"
    path = []
    node = dst
    guard = 0
    while node != 0 and guard <= len(store.places) + 1:
        path.append(node)
        if node == src:
            break
        node = prev.get(node, 0)
        guard += 1
    if not path or path[-1] != src:
        return "ERR NO_PATH"
    path.reverse()
    body = " ".join(str(pid) for pid in path)
    return "ROUTE " + str(dist[dst]) + " " + str(hops[dst]) + " " + body


def nearby(store, pid, k):
    dist, hops, prev = shortest(store, pid)
    found = []
    for other in dist:
        if other == pid:
            continue
        if dist[other] < INF:
            found.append((dist[other], other))
    found.sort()
    if len(found) > k:
        found = found[:k]
    if not found:
        return "NEARBY 0"
    parts = [str(pid) + ":" + str(d) for d, pid in found]
    return "NEARBY " + str(len(found)) + " " + " ".join(parts)
