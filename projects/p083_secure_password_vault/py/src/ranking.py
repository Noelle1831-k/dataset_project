"""Global deterministic ranking with stable multi-key tie-breaking."""

import parser


def rank(st, tokens):
    if len(tokens) != 2:
        return ["ERR ARG"]
    limit = parser.parse_uint(tokens[1], 1, 100)
    if limit is None:
        return ["ERR ARG"]
    entries = st.all_entries()
    entries.sort(key=lambda item: (-item.score, item.eid))
    top = entries[:limit]
    lines = ["RANK %d" % len(top)]
    position = 0
    for entry in top:
        position += 1
        lines.append(
            "R %d %d %s %d %s"
            % (position, entry.eid, entry.vault, entry.score, entry.grade)
        )
    return lines
