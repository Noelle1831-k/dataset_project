import store


def collect_stats(state):
    total = len(state.images)
    pending = 0
    done = 0
    done_pixels = 0
    done_bytes = 0
    source_total = 0
    for item in state.images.values():
        if item.status == "PENDING":
            pending += 1
            continue
        done += 1
        done_pixels += item.out_w * item.out_h
        done_bytes += item.out_bytes
        source_total += store.source_bytes(item)
    saved = source_total - done_bytes
    if source_total > 0:
        avg_bp = done_bytes * 10000 // source_total
    else:
        avg_bp = 0
    best_id = 0
    best_value = 0
    for item in state.images.values():
        if item.status != "DONE":
            continue
        if best_id == 0 or item.saved > best_value:
            best_id = item.image_id
            best_value = item.saved
        elif item.saved == best_value and item.image_id < best_id:
            best_id = item.image_id
    return {
        "total": total,
        "pending": pending,
        "done": done,
        "done_pixels": done_pixels,
        "done_bytes": done_bytes,
        "source_bytes": source_total,
        "saved": saved,
        "avg_bp": avg_bp,
        "best_id": best_id,
    }


def stats_line(state):
    values = collect_stats(state)
    return (
        "STATS total={} pending={} done={} done_pixels={} done_bytes={} "
        "source_bytes={} saved={} avg_bp={} best_id={}".format(
            values["total"], values["pending"], values["done"],
            values["done_pixels"], values["done_bytes"],
            values["source_bytes"], values["saved"],
            values["avg_bp"], values["best_id"],
        )
    )


def average_pixels(state):
    values = collect_stats(state)
    if values["done"] == 0:
        return 0
    return values["done_pixels"] // values["done"]


def saving_band(state):
    values = collect_stats(state)
    if values["source_bytes"] == 0:
        return "EMPTY"
    if values["saved"] > 0:
        return "POSITIVE"
    if values["saved"] < 0:
        return "NEGATIVE"
    return "ZERO"
