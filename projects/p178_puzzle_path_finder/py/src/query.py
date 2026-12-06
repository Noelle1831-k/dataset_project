"""Arrow-chain traversal and destination helpers."""


def destination(x, y, direction):
    """Return the adjacent cell an arrow points to."""
    nx, ny = x, y
    if direction == "U":
        ny -= 1
    elif direction == "D":
        ny += 1
    elif direction == "L":
        nx -= 1
    else:
        nx += 1
    return nx, ny


def trace_chain(state):
    """Follow arrows from the start, returning reachability and path length."""
    if not state.active:
        return 0, -1
    visited = [[False for _ in range(state.width)] for _ in range(state.height)]
    x, y = state.start
    path_length = 0
    limit = state.width * state.height
    while path_length <= limit:
        if not state.in_bounds(x, y) or state.wall_at(x, y):
            return 0, -1
        if visited[y][x]:
            return 0, -1
        visited[y][x] = True
        direction = state.arrow_at(x, y)
        if direction is None:
            return 0, -1
        x, y = destination(x, y, direction)
        path_length += 1
        if state.is_goal(x, y):
            return 1, path_length
    return 0, -1

