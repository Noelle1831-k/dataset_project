"""Lookup, filtering, masking, and risk-flag queries."""


def count_same_password(vault, target):
    matches = 0
    for entry in vault.entries.values():
        if entry.password == target.password:
            matches += 1
    return matches


def risk_flags(vault, entry):
    flags = ""
    if entry.score < 50:
        flags += "W"
    if count_same_password(vault, entry) > 1:
        flags += "R"
    return flags if flags else "-"


def show_account(vault, ident):
    entry = vault.get(ident)
    if entry is None:
        return "ERR NOT_FOUND"
    flags = risk_flags(vault, entry)
    return f"ACCOUNT {entry.id} {entry.service} {entry.username} ******** {entry.score} {flags}"


def matches(entry, min_score, prefix):
    if entry.score < min_score:
        return False
    if prefix is not None and not entry.service.startswith(prefix):
        return False
    return True


def list_accounts(vault, min_score, prefix):
    selected = [item for item in vault.all_entries() if matches(item, min_score, prefix)]
    lines = [f"LIST {len(selected)}"]
    for entry in selected:
        flags = risk_flags(vault, entry)
        lines.append(f"ITEM {entry.id} {entry.service} {entry.username} {entry.score} {flags}")
    return lines
