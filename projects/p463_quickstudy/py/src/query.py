"""Case-insensitive search and listing queries."""

import parser
import store


def matches(record, needle):
    title = record["title"].lower()
    category = record["category"].lower()
    if needle in title:
        return True
    if needle in category:
        return True
    return False


def search(payload):
    keyword = parser.trim(payload)
    if keyword == "":
        return ["ERR SYNTAX"]
    needle = keyword.lower()
    found = []
    for record in store.items:
        if matches(record, needle):
            found.append(record)
    found.sort(key=lambda record: record["id"])
    lines = ["RESULTS " + str(len(found))]
    for record in found:
        line = "S " + record["id"]
        line += "|" + record["title"]
        line += "|" + record["category"]
        line += "|" + str(record["minutes"])
        line += "|" + str(record["rating"])
        lines.append(line)
    return lines
