"""Integer-only notebook aggregates and connected-component counting."""


def component_count(store):
    seen = set()
    components = 0
    for note in store.all_notes():
        if note.id in seen:
            continue
        components += 1
        seen.add(note.id)
        stack = [note.id]
        while stack:
            current = stack.pop()
            node = store.find(current)
            if node is None:
                continue
            for neighbor in node.nbrs:
                if neighbor not in seen:
                    seen.add(neighbor)
                    stack.append(neighbor)
    return components


def truncated_mean(total, count):
    """Divide toward zero, avoiding Python's negative floor bias."""
    if count <= 0:
        return 0
    if total >= 0:
        return total // count
    return -((-total) // count)


def density_ppm(note_count, link_count):
    if note_count < 2:
        return 0
    numerator = 2000000 * link_count
    denominator = note_count * (note_count - 1)
    return numerator // denominator


def stats_line(store):
    notes = store.all_notes()
    note_count = len(notes)
    total_score = 0
    max_degree = 0
    isolated = 0
    for note in notes:
        total_score += note.score
        degree = len(note.nbrs)
        if degree > max_degree:
            max_degree = degree
        if degree == 0:
            isolated += 1
    average = truncated_mean(total_score, note_count)
    components = component_count(store)
    density = density_ppm(note_count, store.link_count)
    return "STATS %d %d %d %d %d %d %d" % (note_count, store.link_count, components,
                                           average, max_degree, isolated, density)
