def clamp(value):
    if value < 0:
        return 0
    if value > 255:
        return 255
    return value


def div_trunc(numerator, denominator):
    """Divide positive-denominator integers with truncation toward zero."""
    if numerator >= 0:
        return numerator // denominator
    return -((-numerator) // denominator)


def luma(r, g, b):
    return (299 * r + 587 * g + 114 * b) // 1000


def image_stats(image):
    count = image.w * image.h
    sum_r = sum_g = sum_b = sum_l = 0
    min_l = 255
    max_l = 0
    checksum = 0
    luma_values = []
    for pos in range(0, len(image.pix), 3):
        r = image.pix[pos]
        g = image.pix[pos + 1]
        b = image.pix[pos + 2]
        value = luma(r, g, b)
        sum_r += r
        sum_g += g
        sum_b += b
        sum_l += value
        checksum += r + g * 256 + b * 65536
        luma_values.append(value)
        if value < min_l:
            min_l = value
        if value > max_l:
            max_l = value
    luma_values.sort()
    if count % 2 == 1:
        median = luma_values[count // 2]
    else:
        median = (luma_values[count // 2 - 1] + luma_values[count // 2]) // 2
    return {
        "n": count,
        "sumR": sum_r, "sumG": sum_g, "sumB": sum_b,
        "avgR": sum_r // count, "avgG": sum_g // count,
        "avgB": sum_b // count, "avgL": sum_l // count,
        "medL": median, "minL": min_l, "maxL": max_l,
        "check": checksum,
    }


def histogram(image):
    bins = [0] * 8
    for pos in range(0, len(image.pix), 3):
        value = luma(image.pix[pos], image.pix[pos + 1], image.pix[pos + 2])
        bins[value // 32] += 1
    return bins
