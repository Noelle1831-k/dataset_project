"""Deterministic quality scoring, preview encoding and aggregate reports."""

from parser import parse_format
from store import get_asset
import history

GRID = 32
CELLS = GRID * GRID
MOD = 1000000007


def luminance(color):
    return (299 * color[0] + 587 * color[1] + 114 * color[2]) // 1000


def coverage_units(asset):
    mask = [0] * CELLS
    for layer in asset["layers"]:
        x0 = (layer["x"] * GRID) // asset["width"]
        x1 = ((layer["x"] + layer["w"]) * GRID) // asset["width"]
        y0 = (layer["y"] * GRID) // asset["height"]
        y1 = ((layer["y"] + layer["h"]) * GRID) // asset["height"]
        if x1 <= x0:
            x1 = min(GRID, x0 + 1)
        if y1 <= y0:
            y1 = min(GRID, y0 + 1)
        for py in range(y0, y1):
            base = py * GRID
            for px in range(x0, x1):
                mask[base + px] = 1
    return sum(mask)


def asset_score(asset):
    area = asset["width"] * asset["height"]
    covered = coverage_units(asset)
    coverage = (covered * 10000) // CELLS
    low = luminance(asset["bg"])
    high = low
    for layer in asset["layers"]:
        value = luminance(layer["color"])
        low = min(low, value)
        high = max(high, value)
    contrast = high - low
    text_count = 0
    shape_count = 0
    label_total = 0
    for layer in asset["layers"]:
        if layer["kind"] == "text":
            text_count += 1
            label_total += len(layer["label"])
        else:
            shape_count += 1
    detail = min(300, text_count * 55 + shape_count * 25 + label_total * 8)
    a = asset["width"] * 9
    b = asset["height"] * 16
    ratio = (abs(a - b) * 1000) // max(a, b)
    balance = abs(coverage - 4000) // 8
    bonus = min(35, asset["filters"] * 7)
    score = 480 + contrast * 2 + detail - ratio // 3 - balance // 2 + bonus
    return max(0, min(1000, score))


def preview(asset):
    width = asset["width"]
    height = asset["height"]
    bg = asset["bg"]
    pixels = [[bg[0], bg[1], bg[2]] for _ in range(CELLS)]
    for layer in asset["layers"]:
        x0 = (layer["x"] * GRID) // width
        x1 = ((layer["x"] + layer["w"]) * GRID) // width
        y0 = (layer["y"] * GRID) // height
        y1 = ((layer["y"] + layer["h"]) * GRID) // height
        if x1 <= x0:
            x1 = min(GRID, x0 + 1)
        if y1 <= y0:
            y1 = min(GRID, y0 + 1)
        shift = 0
        if layer["kind"] == "text":
            for ch in layer["label"]:
                shift = (shift * 31 + ord(ch)) % 251
            shift = shift % 17 - 8
        color = layer["color"]
        for py in range(y0, y1):
            for px in range(x0, x1):
                jitter = (px + py) % 3 - 1
                r = max(0, min(255, color[0] + shift + jitter))
                g = max(0, min(255, color[1] + shift + jitter))
                b = max(0, min(255, color[2] + shift + jitter))
                pixels[py * GRID + px] = [r, g, b]
    return pixels


def quantized(pixels):
    codes = []
    for rgb in pixels:
        code = ((rgb[0] >> 4) << 8) | ((rgb[1] >> 4) << 4) | (rgb[2] >> 4)
        codes.append(code)
    return codes


def export_values(asset, fmt):
    codes = quantized(preview(asset))
    runs = 1
    for index in range(1, CELLS):
        if codes[index] != codes[index - 1]:
            runs += 1
    payload = runs * 5 + CELLS // 4
    label_total = sum(len(layer["label"] or "") for layer in asset["layers"])
    if fmt == "png":
        size = 200 + payload + label_total * 11 + len(asset["layers"]) * 7
    elif fmt == "jpg":
        size = 120 + payload // 2 + len(asset["layers"]) * 13 + asset["filters"] * 9
    else:
        size = 100 + (payload * 3) // 4 + label_total * 5 + asset["filters"] * 11
    checksum = 17
    for index in range(CELLS):
        checksum = (checksum * 131 + codes[index] * 7 + index * 3) % MOD
    salt = {"png": 0, "jpg": 11, "webp": 29}[fmt]
    checksum = (checksum + salt * 1000003) % MOD
    return size, checksum


def cmd_export(state, tokens):
    if len(tokens) != 3:
        return "ERR SYNTAX"
    asset = get_asset(state, tokens[1])
    if asset is None:
        return "ERR NOTFOUND"
    fmt = parse_format(tokens[2])
    if fmt is None:
        return "ERR FORMAT"
    size, checksum = export_values(asset, fmt)
    history.record_state(state)
    asset["last_format"] = fmt
    asset["exports"] += 1
    return "EXPORTED {} {} {} {}".format(asset["id"], fmt, size, checksum)


def stats_report(state):
    assets = state["assets"]
    total_area = 0
    total_layers = 0
    total_exports = 0
    scores = []
    counts = {"png": 0, "jpg": 0, "webp": 0}
    for asset in assets:
        total_area += asset["width"] * asset["height"]
        total_layers += len(asset["layers"])
        total_exports += asset["exports"]
        scores.append(asset_score(asset))
        if asset["exports"] > 0:
            counts[asset["last_format"]] += 1
    if not assets:
        return "STATS assets=0 layers=0 area=0 avg=0 median=0 top=- exports=0 png=0 jpg=0 webp=0"
    scores.sort()
    avg = sum(scores) // len(scores)
    median = scores[len(scores) // 2]
    best = min(assets, key=lambda item: (-asset_score(item), item["id"]))
    return "STATS assets={} layers={} area={} avg={} median={} top={} exports={} png={} jpg={} webp={}".format(
        len(assets), total_layers, total_area, avg, median, best["id"], total_exports,
        counts["png"], counts["jpg"], counts["webp"])
