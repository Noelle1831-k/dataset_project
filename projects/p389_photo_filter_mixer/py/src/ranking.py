"""Deterministic top-K selection by luma with pixel-index tie-breaking."""

from analytics import luma

def pixel_lumas(img):
    vals = []
    i = 0
    while i < img.n:
        base = i * 3
        vals.append(luma(img.px[base], img.px[base + 1], img.px[base + 2]))
        i += 1
    return vals

def _better(lum, left, right):
    """True when pixel `left` outranks `right`: higher luma, then lower index."""
    if lum[left] > lum[right]:
        return True
    if lum[left] == lum[right] and left < right:
        return True
    return False

def top_indices(img, k):
    lum = pixel_lumas(img)
    result = []
    for idx in range(img.n):
        if len(result) < k:
            result.append(idx)
            j = len(result) - 1
            while j > 0:
                a = result[j - 1]
                b = result[j]
                if not _better(lum, a, b):
                    break
                result[j - 1] = b
                result[j] = a
                j -= 1
            continue
        last = result[-1]
        if not _better(lum, idx, last):
            continue
        result[-1] = idx
        j = k - 1
        while j > 0:
            a = result[j - 1]
            b = result[j]
            if not _better(lum, a, b):
                break
            result[j - 1] = b
            result[j] = a
            j -= 1
    return result, lum

def render_top(img, k):
    idxs, lum = top_indices(img, k)
    rows = ["TOP %s k=%d" % (img.id, k)]
    rank = 1
    for idx in idxs:
        base = idx * 3
        rows.append("PIX %d %d %d %d %d %d" % (
            rank, idx, lum[idx], img.px[base], img.px[base + 1], img.px[base + 2]))
        rank += 1
    return rows
