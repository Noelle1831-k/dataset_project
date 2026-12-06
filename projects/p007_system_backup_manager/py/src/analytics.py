"""Exact integer accounting: payload sizes, chains, checksums, aggregates."""

MOD_CHECKSUM = 1000003


def applied_ratio(vol):
    if vol.comp == 1:
        return 35
    return 0


def stored_bytes(logical, ratio):
    """Compressed payload size; ratio is a percentage in 0..100."""
    return (logical * (100 - ratio)) // 100


def savings_of(logical, stored):
    if logical <= stored:
        return 0
    return logical - stored


def compression_gain(size, ratio):
    """Estimated bytes saved if the whole volume were packed once."""
    packed = stored_bytes(size, ratio)
    return size - packed


def restore_cost(snaps, sid):
    """Chain-aware restore size for a 1-based snapshot index."""
    if sid < 1 or sid > len(snaps):
        return None
    index = sid - 1
    cost = snaps[index].logical
    cursor = index - 1
    while cursor >= 0:
        prev = snaps[cursor]
        if prev.kind == "incr":
            cost += prev.stored
            cursor -= 1
            continue
        break
    return cost


def checksum(cost, logical):
    return (cost * 31 + logical) % MOD_CHECKSUM


def vault_totals(vols):
    logical = 0
    stored = 0
    for vol in vols:
        part_logic, part_store = vol.totals()
        logical += part_logic
        stored += part_store
    return logical, stored


def volume_line(vol, best):
    """One indented row for the STATS report."""
    logical, stored = vol.totals()
    mark = "-"
    if best is not None and vol.vid == best.vid:
        mark = "*"
    return "  %s name=%s comp=%d snaps=%d logical=%d saving=%d %s" % (
        vol.vid,
        vol.name,
        vol.comp,
        len(vol.snaps),
        logical,
        logical - stored,
        mark,
    )
