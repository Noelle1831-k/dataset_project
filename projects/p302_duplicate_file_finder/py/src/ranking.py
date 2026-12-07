"""Multi-key ordering and duplicate-group ranking."""


def sort_files(files):
    return sorted(files, key=lambda item: (-item["size"], item["name"], item["id"]))


def group_key(item, kind):
    if kind == "content":
        return "%d:%s" % (item["size"], item["hash"])
    if kind == "name":
        return item["name"]
    return str(item["size"])


def group_duplicates(files, kind):
    buckets = {}
    for item in files:
        key = group_key(item, kind)
        if key not in buckets:
            buckets[key] = []
        buckets[key].append(item)
    groups = []
    for key in buckets:
        members = buckets[key]
        if len(members) < 2:
            continue
        total = 0
        largest = 0
        for item in members:
            total += item["size"]
            if item["size"] > largest:
                largest = item["size"]
        groups.append({"key": key, "files": members, "wasted": total - largest})
    groups.sort(key=lambda group: (-group["wasted"], group["key"]))
    return groups


def format_duplicates(files, kind):
    groups = group_duplicates(files, kind)
    wasted = 0
    for group in groups:
        wasted += group["wasted"]
    lines = ["GROUPS %d wasted=%d" % (len(groups), wasted)]
    for group in groups:
        ids = sorted(item["id"] for item in group["files"])
        lines.append(
            "GROUP %s files=%d wasted=%d"
            % (group["key"], len(group["files"]), group["wasted"])
        )
        lines.append("MEMBERS " + " ".join(str(value) for value in ids))
    return lines
