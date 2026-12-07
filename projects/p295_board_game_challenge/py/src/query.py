"""Rectangle aggregation scans and minimum-cost path search."""

from parser import in_board

NEIGHBOURS = ((-1, 0), (1, 0), (0, -1), (0, 1))
INF = 1 << 30


def normalise_box(r1, c1, r2, c2):
    """Swap corners so the box is always expressed low..high on both axes."""
    if r1 > r2:
        r1, r2 = r2, r1
    if c1 > c2:
        c1, c2 = c2, c1
    return r1, c1, r2, c2


def range_query(board, r1, c1, r2, c2):
    """Aggregate costs, tokens and visits over an inclusive rectangle."""
    r1, c1, r2, c2 = normalise_box(r1, c1, r2, c2)
    if not in_board(board.rows, board.cols, r1, c1):
        return "ERR RANGE"
    if not in_board(board.rows, board.cols, r2, c2):
        return "ERR RANGE"
    cells = 0
    total = 0
    minc = 10
    maxc = 0
    tokens = 0
    toksum = 0
    visited = 0
    for r in range(r1, r2 + 1):
        for c in range(c1, c2 + 1):
            cells += 1
            cost = board.cost[r][c]
            total += cost
            if cost < minc:
                minc = cost
            if cost > maxc:
                maxc = cost
            if board.tok[r][c] != 0:
                tokens += 1
                toksum += board.tok[r][c]
            if board.vis[r][c] != 0:
                visited += 1
    return "OK QUERY %d %d %d %d %d %d %d" % (
        cells, total, minc, maxc, tokens, toksum, visited)


def shortest_path(board, tr, tc):
    """Dijkstra over cell entry costs; ties broken by fewest steps."""
    if not in_board(board.rows, board.cols, tr, tc):
        return "ERR RANGE"
    rows = board.rows
    cols = board.cols
    count = rows * cols
    dist = [INF] * count
    hops = [INF] * count
    settled = [0] * count
    start = board.pr * cols + board.pc
    dist[start] = 0
    hops[start] = 0
    while True:
        best = -1
        best_dist = INF
        best_hops = INF
        for idx in range(count):
            if settled[idx]:
                continue
            if dist[idx] < best_dist:
                best = idx
                best_dist = dist[idx]
                best_hops = hops[idx]
            elif dist[idx] == best_dist and hops[idx] < best_hops:
                best = idx
                best_hops = hops[idx]
        if best < 0 or best_dist >= INF:
            break
        settled[best] = 1
        br = best // cols
        bc = best % cols
        for step in NEIGHBOURS:
            nr = br + step[0]
            nc = bc + step[1]
            if nr < 0 or nr >= rows or nc < 0 or nc >= cols:
                continue
            nidx = nr * cols + nc
            if settled[nidx]:
                continue
            candidate = best_dist + board.cost[nr][nc]
            chops = best_hops + 1
            if candidate < dist[nidx] or (
                    candidate == dist[nidx] and chops < hops[nidx]):
                dist[nidx] = candidate
                hops[nidx] = chops
    target = tr * cols + tc
    if dist[target] >= INF:
        return "ERR UNREACHABLE"
    feasible = 1 if dist[target] <= board.energy else 0
    return "OK PATH %d %d %d" % (dist[target], hops[target], feasible)
