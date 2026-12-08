"""Integer value-noise rendering, statistical rollups and output formatters."""

GRID = 32
MOD = 2147483647
BINS = 8


def noise_hash(a, b, c):
    """Three-round mixed linear-congruential hash kept below 2^31-1."""
    x = (a * 1103515245 + b * 12345 + c * 7919) % MOD
    x = (x * 48271 + 12345) % MOD
    x = (x * 16807 + 7) % MOD
    return x


def raw_sample(tex, index):
    """One pre-tiling sample in 0..255 (contrast applied with sign split)."""
    base = noise_hash(tex.seed, index, tex.scale)
    grain = noise_hash(tex.seed + 31, index, tex.octaves)
    value = base % 256
    value += ((grain % 128) * tex.octaves) // 8
    delta = value - 128
    if delta >= 0:
        delta = (delta * tex.contrast) // 100
    else:
        delta = -(((-delta) * tex.contrast) // 100)
    value = 128 + delta
    if value < 0:
        return 0
    if value > 255:
        return 255
    return value


def render_pixels(tex):
    """Materialise the 32-sample profile, mirror-averaged when seamless."""
    raw = [raw_sample(tex, i) for i in range(GRID)]
    if tex.tiling != "SEAMLESS":
        return raw
    out = []
    for i in range(GRID):
        out.append((raw[i] + raw[(i + 1) % GRID]) // 2)
    return out


def compute_metrics(pixels):
    """Integer statistics over one pixel profile."""
    ordered = sorted(pixels)
    total = 0
    energy = 0
    covered = 0
    checksum = 0
    for i in range(GRID):
        total += pixels[i]
        energy += pixels[i] * pixels[i]
        if pixels[i] >= 128:
            covered += 1
        checksum += pixels[i] * (i + 1)
    return {
        "mean": total // GRID,
        "median": ordered[(GRID - 1) // 2],
        "min": ordered[0],
        "max": ordered[GRID - 1],
        "spread": ordered[GRID - 1] - ordered[0],
        "energy": energy // GRID,
        "coverage_bp": covered * 10000 // GRID,
        "unique": len(set(pixels)),
        "checksum": checksum % 1000000,
    }


def histogram(pixels):
    """Eight-bin basis-point distribution of the profile."""
    counts = [0] * BINS
    for value in pixels:
        counts[(value * BINS) // 256] += 1
    return [count * 10000 // GRID for count in counts]


def format_report(tex):
    """Three-line REPORT block for a single texture."""
    pixels = render_pixels(tex)
    met = compute_metrics(pixels)
    bins = histogram(pixels)
    lines = ["REPORT id=%s blend=%s tiling=%s" % (tex.tid, tex.blend, tex.tiling)]
    lines.append(
        "METRICS mean=%d median=%d min=%d max=%d spread=%d energy=%d coverage_bp=%d unique=%d checksum=%d"
        % (met["mean"], met["median"], met["min"], met["max"], met["spread"],
           met["energy"], met["coverage_bp"], met["unique"], met["checksum"]))
    parts = []
    for i in range(BINS):
        parts.append("b%d=%d" % (i, bins[i]))
    lines.append("HISTOGRAM " + " ".join(parts))
    return lines


def format_report_all(registry):
    """Aggregate roll-up over every stored texture."""
    count = registry.count()
    seam = 0
    checksum = 0
    for tex in registry.values():
        if tex.tiling == "SEAMLESS":
            seam += 1
        checksum += compute_metrics(render_pixels(tex))["checksum"]
    return [
        "REPORT ALL count=%d" % count,
        "STATS avg_contrast=%d avg_scale=%d avg_octaves=%d seam_bp=%d checksum=%d"
        % (registry.total_of("contrast") // count,
           registry.total_of("scale") // count,
           registry.total_of("octaves") // count,
           seam * 10000 // count,
           checksum % 1000000),
    ]


def format_filter(items):
    """FILTER header plus one ITEM line per surviving texture."""
    lines = ["FILTER count=%d" % len(items)]
    for tex in items:
        lines.append("ITEM " + tex.render_key())
    return lines


def format_leaderboard(key, items):
    """LEADERBOARD header plus ranked RANK lines."""
    lines = ["LEADERBOARD key=%s top=%d" % (key, len(items))]
    pos = 1
    while pos <= len(items):
        tex = items[pos - 1]
        lines.append("RANK pos=%d id=%s value=%d" % (pos, tex.tid, tex.value_of(key)))
        pos += 1
    return lines
