def flow_score(note, node_degree):
    priority = note["priority"]
    return priority * 3 + node_degree * 5


def flow_key(item):
    return item["depth"], -item["score"], item["id"]


def sort_flow(items):
    items.sort(key=flow_key)


def pick_hub(pairs):
    best_id = "-"
    best_degree = 0
    have_best = False
    for note_id, node_degree in pairs:
        if not have_best or node_degree > best_degree:
            best_id = note_id
            best_degree = node_degree
            have_best = True
        elif node_degree == best_degree and note_id < best_id:
            best_id = note_id
    return best_id, best_degree


def sort_ids(ids):
    return sorted(ids)
