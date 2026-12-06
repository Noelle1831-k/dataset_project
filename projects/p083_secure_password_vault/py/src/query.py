"""Vault-scoped filtering and range-free substring scans."""

import parser


def search(st, tokens):
    if len(tokens) != 3:
        return ["ERR ARG"]
    name = tokens[1]
    needle = tokens[2]
    if not parser.valid_vault_name(name):
        return ["ERR NAME"]
    vault = st.find_vault(name)
    if vault is None:
        return ["ERR NOVAULT"]
    if not parser.valid_search(needle):
        return ["ERR ARG"]
    matches = []
    target = "" if needle == "*" else needle.lower()
    for entry in st.vault_entries(name):
        site = entry.site.lower()
        if target == "" or target in site:
            matches.append(entry)
    matches.sort(key=lambda item: (-item.score, item.eid))
    lines = ["LIST %d" % len(matches)]
    for entry in matches:
        lines.append("E %d %s %d %s" % (entry.eid, entry.site, entry.score, entry.grade))
    return lines
