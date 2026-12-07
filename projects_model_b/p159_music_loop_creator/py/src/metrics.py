"""Integer rollups and canonical output formatting for loops."""


def render_filter(loops):
    """Format a ranked collection as LOOP rows plus a total."""
    lines = []
    for loop in loops:
        lines.append(
            f"LOOP {loop.id} instrument={loop.instrument} tempo={loop.tempo} "
            f"steps={loop.steps} hits={loop.hits()} "
            f"density_bp={loop.density_bp()} energy={loop.energy()}")
    lines.append(f"TOTAL {len(loops)}")
    return "\n".join(lines)


def detail(loop):
    """Render one loop's metadata and its ordered occupied cells."""
    lines = [
        f"REPORT {loop.id} instrument={loop.instrument} tempo={loop.tempo} "
        f"steps={loop.steps} hits={loop.hits()} "
        f"density_bp={loop.density_bp()} energy={loop.energy()}",
    ]
    energy = loop.energy()
    weighted = 0
    peak = 0
    low = 128
    high = -1
    for step, note in enumerate(loop.notes):
        if note < 0:
            continue
        vel = loop.vels[step]
        weighted += note * vel
        peak = max(peak, vel)
        low = min(low, note)
        high = max(high, note)
        lines.append(f"CELL {step} note={note} vel={vel}")
    mean_note = weighted // energy if energy else 0
    span = high - low if high >= 0 else 0
    lines.append(f"STATS mean_note={mean_note} peak={peak} span={span}")
    lines.append(f"END {loop.id}")
    return "\n".join(lines)


def aggregate(registry):
    """Render repository-wide integer statistics."""
    loops = registry.all_loops()
    count = len(loops)
    total_hits = sum(loop.hits() for loop in loops)
    avg_tempo = sum(loop.tempo for loop in loops) // count if count else 0
    densities = sum(loop.density_bp() for loop in loops) // count if count else 0
    tempos = sorted(loop.tempo for loop in loops)
    if not tempos:
        median = 0
    elif len(tempos) % 2:
        median = tempos[len(tempos) // 2]
    else:
        median = (tempos[len(tempos) // 2 - 1] + tempos[len(tempos) // 2]) // 2
    winner = sorted(loops, key=lambda loop: (-loop.energy(), loop.id))
    top_id = winner[0].id if winner else "-"
    top_energy = winner[0].energy() if winner else 0
    return (
        f"REPORT loops={count} hits={total_hits} avg_tempo={avg_tempo} "
        f"median_tempo={median} avg_density_bp={densities}\n"
        f"TOP_ENERGY {top_id} {top_energy}")
