import query


def ranked_entries(ds):
    table, matched = query.freq_table(ds, None, None)
    entries = list(table)
    n = len(entries)
    i = 0
    while i < n - 1:
        best = i
        j = i + 1
        while j < n:
            if entries[j][1] > entries[best][1]:
                best = j
            elif entries[j][1] == entries[best][1] and entries[j][0] < entries[best][0]:
                best = j
            j += 1
        if best != i:
            entries[i], entries[best] = entries[best], entries[i]
        i += 1
    return entries, matched


def print_top(ds, name, count):
    entries, matched = ranked_entries(ds)
    returned = count
    if returned > len(entries):
        returned = len(entries)
    print(f"TOP {name} {returned}")
    rank = 1
    while rank <= returned:
        value, amount = entries[rank - 1]
        print(f"r {rank} v {value} c {amount}")
        rank += 1
