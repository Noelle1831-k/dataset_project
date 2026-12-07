"""Aggregate statistics: luma, channel means, extremes, checksum and report lines."""

CHECKSUM_MOD = 1000009


def luma(red, green, blue):
    return (red * 299 + green * 587 + blue * 114) // 1000


def channel_sums(image):
    sum_r = 0
    sum_g = 0
    sum_b = 0
    for idx in range(image.count):
        base = idx * 3
        sum_r += image.pixels[base]
        sum_g += image.pixels[base + 1]
        sum_b += image.pixels[base + 2]
    return (sum_r, sum_g, sum_b)


def channel_means(image):
    sums = channel_sums(image)
    return (sums[0] // image.count, sums[1] // image.count, sums[2] // image.count)


def mean_luma(image):
    total = 0
    for idx in range(image.count):
        base = idx * 3
        total += luma(image.pixels[base], image.pixels[base + 1], image.pixels[base + 2])
    return total // image.count


def lum_extremes(image):
    low = 256
    high = -1
    for idx in range(image.count):
        base = idx * 3
        tone = luma(image.pixels[base], image.pixels[base + 1], image.pixels[base + 2])
        if tone < low:
            low = tone
        if tone > high:
            high = tone
    return (low, high)


def checksum(image):
    acc = 0
    total = image.count * 3
    for idx in range(total):
        acc = (acc + (idx + 1) * image.pixels[idx]) % CHECKSUM_MOD
    return acc


def preview_line(image):
    means = channel_means(image)
    ext = lum_extremes(image)
    return "OK PREVIEW %s %d %d %d %d %d %d %d %d %d" % (
        image.ident,
        image.width,
        image.height,
        means[0],
        means[1],
        means[2],
        mean_luma(image),
        ext[0],
        ext[1],
        checksum(image),
    )
