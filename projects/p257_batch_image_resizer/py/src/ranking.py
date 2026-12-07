from parser import CliError
import store


def done_rows(state):
    rows = []
    for item in store.sorted_images(state):
        if item.status == "DONE":
            rows.append(item)
    rows.sort(key=lambda item: (-item.saved, item.image_id))
    return rows


def rank_images(state, limit):
    if limit < 1:
        raise CliError("BAD_K")
    rows = done_rows(state)
    if not rows:
        raise CliError("NO_DATA")
    lines = []
    selected = rows[:limit]
    lines.append("RANK {}".format(len(selected)))
    position = 1
    for item in selected:
        source = store.source_bytes(item)
        ratio_bp = item.out_bytes * 10000 // source
        lines.append("R {} {} {} {}".format(
            position, item.image_id, item.saved, ratio_bp
        ))
        position += 1
    return lines


def best_saved(state):
    rows = done_rows(state)
    if not rows:
        return 0, 0
    winner = rows[0]
    return winner.image_id, winner.saved


def rank_depth(state):
    return len(done_rows(state))
