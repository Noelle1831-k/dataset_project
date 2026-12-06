import query


def stats_line(st):
    m = st.count()
    e = len(st.edges)
    mods = 0
    classes = 0
    total = 0
    mx = 0
    isolated = 0
    for mid in st.ids():
        v = st.get(mid)
        if v["kind"] == "MOD":
            mods += 1
        else:
            classes += 1
        total += v["lines"]
        if v["lines"] > mx:
            mx = v["lines"]
        ind, outd = query.degrees(st, mid)
        if ind == 0 and outd == 0:
            isolated += 1
    mean = 0
    if m > 0:
        mean = total // m
    return (
        "STATS modules=" + str(m)
        + " edges=" + str(e)
        + " mod=" + str(mods)
        + " class=" + str(classes)
        + " lines=" + str(total)
        + " mean=" + str(mean)
        + " max=" + str(mx)
        + " isolated=" + str(isolated)
    )


def impact_line(st, mid):
    ids = query.impact(st, mid)
    text = "IMPACT " + str(len(ids))
    for one in ids:
        text += " " + one
    return text


def list_lines(st, kind):
    rows = query.list_mods(st, kind)
    out = ["LIST " + str(len(rows))]
    for m in rows:
        ind, outd = query.degrees(st, m["id"])
        out.append(
            m["id"] + " " + m["name"] + " " + m["kind"] + " "
            + str(m["lines"]) + " " + str(ind) + " " + str(outd)
        )
    return out
