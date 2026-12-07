"""Rectangle range scans over silhouette, coverage and empty regions."""

from store import is_target


def scan_rect(engine, x1, y1, x2, y2):
    targets = 0
    covered = 0
    free = 0
    y = y1
    while y <= y2:
        x = x1
        while x <= x2:
            if is_target(engine, x, y):
                targets += 1
                if engine.occupied[y][x] is not None:
                    covered += 1
            elif engine.occupied[y][x] is None:
                free += 1
            x += 1
        y += 1
    gaps = targets - covered
    if targets > 0:
        cov_bp = covered * 10000 // targets
    else:
        cov_bp = 0
    return {
        "targets": targets,
        "covered": covered,
        "gaps": gaps,
        "free": free,
        "cov_bp": cov_bp,
    }
