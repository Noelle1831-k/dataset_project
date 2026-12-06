def out_neighbors(st, mid):
    out = []
    for e in st.edges:
        if e[0] == mid:
            out.append(e[1])
    out.sort()
    return out


def in_neighbors(st, mid):
    out = []
    for e in st.edges:
        if e[1] == mid:
            out.append(e[0])
    out.sort()
    return out


def bfs_path(st, a, b):
    if a == b:
        return [a]
    prev = {a: None}
    queue = [a]
    head = 0
    while head < len(queue):
        cur = queue[head]
        head += 1
        for nb in out_neighbors(st, cur):
            if nb in prev:
                continue
            prev[nb] = cur
            if nb == b:
                path = [nb]
                node = cur
                while node is not None:
                    path.append(node)
                    node = prev[node]
                path.reverse()
                return path
            queue.append(nb)
    return None


def impact(st, mid):
    seen = {mid: True}
    queue = [mid]
    head = 0
    while head < len(queue):
        cur = queue[head]
        head += 1
        for nb in in_neighbors(st, cur):
            if nb in seen:
                continue
            seen[nb] = True
            queue.append(nb)
    out = []
    for mid2 in seen:
        if mid2 != mid:
            out.append(mid2)
    out.sort()
    return out


def degrees(st, mid):
    ind = 0
    outd = 0
    for e in st.edges:
        if e[1] == mid:
            ind += 1
        if e[0] == mid:
            outd += 1
    return ind, outd


def list_mods(st, kind):
    rows = []
    for mid in st.ids():
        m = st.get(mid)
        if kind != "ALL" and m["kind"] != kind:
            continue
        rows.append(m)
    return rows
