from parser import CliError, MODES, ALGOS
import store


def filter_images(state, status):
    if status is not None:
        status = status.upper()
        if status not in ("PENDING", "DONE"):
            raise CliError("BAD_STATUS")
    selected = store.sorted_images(state)
    result = []
    for item in selected:
        if status is None or item.status == status:
            result.append(item)
    return result


def format_item(item):
    return (
        "ITEM {} {} {} {} {} {} {} {} {} {} {} {} {}".format(
            item.image_id, item.fmt, item.src_w, item.src_h,
            item.box_w, item.box_h, item.mode, item.algo,
            item.status, item.out_w, item.out_h,
            item.out_bytes, item.saved,
        )
    )


def list_lines(state, status):
    items = filter_images(state, status)
    lines = ["LIST {}".format(len(items))]
    for item in items:
        lines.append(format_item(item))
    return lines


def pending_ids(state):
    result = []
    for item in store.sorted_images(state):
        if item.status == "PENDING":
            result.append(item.image_id)
    return result


def count_status(state, status):
    total = 0
    for item in state.images.values():
        if item.status == status:
            total += 1
    return total


def valid_mode(mode):
    return mode in MODES


def valid_algo(algo):
    return algo in ALGOS
