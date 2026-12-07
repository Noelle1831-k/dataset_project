"""Deterministic multi-key ranking with stable tie-breaking."""

RANK_KEYS = ("revenue", "nights", "rating")


def room_revenue(hotel, room):
    total = 0
    for booking in hotel.bookings:
        if booking["room"] != room["id"]:
            continue
        if booking["state"] != "CLOSED":
            continue
        total += booking["nights"] * booking["price"]
    return total


def room_nights(hotel, room):
    total = 0
    for booking in hotel.bookings:
        if booking["room"] != room["id"]:
            continue
        if booking["state"] != "CLOSED":
            continue
        total += booking["nights"]
    return total


def room_rating(hotel, room):
    total = 0
    count = 0
    for booking in hotel.bookings:
        if booking["room"] != room["id"]:
            continue
        if booking["state"] != "CLOSED":
            continue
        if booking["rating"] <= 0:
            continue
        total += booking["rating"]
        count += 1
    if count == 0:
        return 0
    return (total * 100) // count


def score_for(hotel, room, key):
    if key == "revenue":
        return room_revenue(hotel, room)
    if key == "nights":
        return room_nights(hotel, room)
    return room_rating(hotel, room)


def room_number(rid):
    digits = ""
    for ch in rid:
        if ch.isdigit():
            digits += ch
    if digits == "":
        return 0
    return int(digits)


def build_rows(hotel, key):
    rows = []
    for room in hotel.rooms:
        rows.append({
            "id": room["id"],
            "num": room_number(room["id"]),
            "score": score_for(hotel, room, key),
        })
    return rows


def sort_rows(rows):
    """Descending score, then ascending room number, then ascending id text."""
    pos = 0
    while pos < len(rows):
        scan = pos + 1
        while scan < len(rows):
            left = rows[pos]
            right = rows[scan]
            swap = False
            if right["score"] > left["score"]:
                swap = True
            elif right["score"] == left["score"]:
                if right["num"] < left["num"]:
                    swap = True
                elif right["num"] == left["num"] and right["id"] < left["id"]:
                    swap = True
            if swap:
                rows[pos] = right
                rows[scan] = left
            scan += 1
        pos += 1
    return rows


def do_rank(hotel, tokens):
    if len(tokens) != 3:
        return ["ERR ARG"]
    key = tokens[1]
    if key not in RANK_KEYS:
        return ["ERR ARG"]
    k_text = tokens[2]
    if not k_text.isdigit():
        return ["ERR ARG"]
    k = int(k_text)
    if k < 1 or k > 40:
        return ["ERR ARG"]
    rows = sort_rows(build_rows(hotel, key))
    limit = k
    if limit > len(rows):
        limit = len(rows)
    lines = []
    pos = 0
    while pos < limit:
        row = rows[pos]
        lines.append(
            "RANK " + str(pos + 1) + " " + key + " " + row["id"] + " " + str(row["score"])
        )
        pos += 1
    return lines
