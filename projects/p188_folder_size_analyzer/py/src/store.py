"""Entity container, id/path lookup and tree shape helpers."""

MAX_FOLDERS = 512
MAX_HISTORY = 64
MAX_DEPTH = 1024


def new_state():
    """Create an empty analyzer state with a bounded undo history."""
    return {"folders": [], "history": []}


def find_folder(state, fid):
    """Linear id lookup over live records."""
    for folder in state["folders"]:
        if folder["id"] == fid:
            return folder
    return None


def folder_path(state, folder):
    """Build the absolute path by walking the parent chain."""
    parts = [folder["name"]]
    parent = folder["parent"]
    steps = 0
    while parent != 0 and steps <= MAX_DEPTH:
        holder = find_folder(state, parent)
        if holder is None:
            break
        parts.append(holder["name"])
        parent = holder["parent"]
        steps += 1
    parts.reverse()
    return "/" + "/".join(parts)


def folder_depth(state, folder):
    """Root folders sit at depth 1."""
    depth = 1
    parent = folder["parent"]
    steps = 0
    while parent != 0 and steps <= MAX_DEPTH:
        holder = find_folder(state, parent)
        if holder is None:
            break
        depth += 1
        parent = holder["parent"]
        steps += 1
    return depth


def path_exists(state, path):
    """Return the record owning the path, or None."""
    for folder in state["folders"]:
        if folder_path(state, folder) == path:
            return folder
    return None


def child_count(state, fid):
    total = 0
    for folder in state["folders"]:
        if folder["parent"] == fid:
            total += 1
    return total


def descendant_rows(state, fid):
    """Collect every live record strictly below fid (breadth first)."""
    rows = []
    frontier = [fid]
    while frontier:
        current = frontier.pop(0)
        for folder in state["folders"]:
            if folder["parent"] == current:
                rows.append(folder)
                frontier.append(folder["id"])
    return rows


def insert_folder(state, folder):
    state["folders"].append(folder)


def remove_folder(state, folder):
    state["folders"].remove(folder)
    return folder
