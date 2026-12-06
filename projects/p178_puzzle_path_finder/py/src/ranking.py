"""Deterministic shortest-path ranking over the puzzle grid."""

import heapq


def ranked_moves(state, x, y):
    """Order legal neighbours by manhattan distance, row, then column."""
    options = []
    for direction in ("U", "R", "D", "L"):
        nx, ny = x, y
        if direction == "U":
            ny -= 1
        elif direction == "R":
            nx += 1
        elif direction == "D":
            ny += 1
        else:
            nx -= 1
        if not state.in_bounds(nx, ny) or state.wall_at(nx, ny):
            continue
        distance = abs(nx - state.goal[0]) + abs(ny - state.goal[1])
        options.append((distance, ny, nx, direction))
    options.sort(key=lambda item: (item[0], item[1], item[2]))
    return [(item[3], item[2], item[1]) for item in options]


def optimal_distance(state):
    """Dijkstra/BFS shortest move count with explicit coordinate tie-breaking."""
    if not state.active:
        return -1
    distance = [[-1 for _ in range(state.width)] for _ in range(state.height)]
    sx, sy = state.start
    heap = [(0, sy, sx)]
    while len(heap) > 0:
        current, y, x = heapq.heappop(heap)
        if distance[y][x] != -1:
            continue
        distance[y][x] = current
        if state.is_goal(x, y):
            return current
        for direction, nx, ny in ranked_moves(state, x, y):
            if distance[ny][nx] == -1:
                heapq.heappush(heap, (current + 1, ny, nx))
    return -1
