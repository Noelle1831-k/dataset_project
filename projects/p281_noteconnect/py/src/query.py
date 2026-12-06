"""Graph reading queries, deterministic search and recommendations."""

import analytics
import ranking


def note_lines(store, note_id):
    note = store.find(note_id)
    if note is None:
        return ["ERR NOT_FOUND"]
    degree = len(note.nbrs)
    lines = ["NOTE %d %s %s %d %d" % (note.id, note.title, note.tag, note.score, degree)]
    if note.nbrs:
        lines.append("NBRS %d %s" % (len(note.nbrs), " ".join(str(x) for x in note.nbrs)))
    else:
        lines.append("NBRS 0")
    return lines


def list_tag(store, tag):
    notes = [n for n in store.all_notes() if tag == "*" or n.tag == tag]
    notes = ranking.sort_notes(notes)
    lines = ["LIST %d" % len(notes)]
    for note in notes:
        lines.append("ITEM %d %s %s %d %d" % (note.id, note.title, note.tag,
                                               note.score, len(note.nbrs)))
    return lines


def top_notes(store, limit):
    notes = ranking.top_k(store.all_notes(), limit)
    lines = ["RANK %d" % len(notes)]
    for note in notes:
        lines.append("ITEM %d %s %s %d %d" % (note.id, note.title, note.tag,
                                               note.score, len(note.nbrs)))
    return lines


def path_lines(store, first, second):
    if store.find(first) is None or store.find(second) is None:
        return ["ERR NOT_FOUND"]
    if first == second:
        return ["PATH 0 1 %d" % first]
    previous = {first: 0}
    queue = [first]
    head = 0
    found = False
    while head < len(queue) and not found:
        current = queue[head]
        head += 1
        node = store.find(current)
        if node is None:
            continue
        for neighbor in node.nbrs:
            if neighbor in previous:
                continue
            previous[neighbor] = current
            if neighbor == second:
                found = True
                break
            queue.append(neighbor)
    if not found:
        return ["PATH -1 0"]
    route = []
    cursor = second
    while cursor != 0:
        route.append(cursor)
        if cursor == first:
            break
        cursor = previous[cursor]
    route.reverse()
    return ["PATH %d %d %s" % (len(route) - 1, len(route), " ".join(str(x) for x in route))]


def suggest_lines(store, note_id, limit):
    origin = store.find(note_id)
    if origin is None:
        return ["ERR NOT_FOUND"]
    origin_neighbors = set(origin.nbrs)
    candidates = []
    for note in store.all_notes():
        if note.id == note_id or note.id in origin_neighbors:
            continue
        shared = len(origin_neighbors.intersection(note.nbrs))
        affinity = shared * 3 + (5 if note.tag == origin.tag else 0)
        candidates.append((affinity, note))
    candidates.sort(key=lambda pair: (-pair[0], pair[1].id))
    chosen = candidates[:min(limit, len(candidates))]
    lines = ["SUGGEST %d" % len(chosen)]
    for affinity, note in chosen:
        lines.append("SUGGEST-ITEM %d %s %s %d %d %d" % (note.id, note.title, note.tag,
                                                        note.score, len(note.nbrs), affinity))
    return lines


def stats_lines(store):
    return [analytics.stats_line(store)]
