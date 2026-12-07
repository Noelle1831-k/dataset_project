"""Creating entities and deterministic pixel transform transitions."""

import analytics
import history
import parser
import store

SEED_MAX = 1000000


def transform_grid(grid, width, height, preset):
    count = len(grid)
    stage = []
    for value in grid:
        stage.append(analytics.clamp_pixel(value + preset["brightness"]))
    factor = 100 + preset["contrast"]
    for index in range(count):
        delta = (stage[index] - 128) * factor
        stage[index] = analytics.clamp_pixel(128 + analytics.trunc_div(delta, 100))
    total = analytics.grid_sum(stage)
    mean = total // count if count > 0 else 0
    sat = preset["saturation"]
    for index in range(count):
        delta = (stage[index] - mean) * sat
        stage[index] = analytics.clamp_pixel(mean + analytics.trunc_div(delta, 100))
    radius = preset["blur"]
    if radius <= 0:
        return stage
    result = [0] * count
    for y in range(height):
        y0 = max(0, y - radius)
        y1 = min(height - 1, y + radius)
        for x in range(width):
            x0 = max(0, x - radius)
            x1 = min(width - 1, x + radius)
            acc = 0
            cnt = 0
            for yy in range(y0, y1 + 1):
                base = yy * width
                for xx in range(x0, x1 + 1):
                    acc += stage[base + xx]
                    cnt += 1
            result[y * width + x] = acc // cnt
    return result


def create_image(state, tokens):
    if len(tokens) != 5:
        return "ERR SYNTAX"
    image_id = tokens[1]
    if not parser.valid_id(image_id):
        return "ERR ARG"
    width = parser.parse_int(tokens[2])
    height = parser.parse_int(tokens[3])
    seed = parser.parse_int(tokens[4])
    if width is None or height is None or seed is None:
        return "ERR ARG"
    if not parser.in_range(width, 1, 64):
        return "ERR DOMAIN"
    if not parser.in_range(height, 1, 64):
        return "ERR DOMAIN"
    if width * height > store.MAX_PIXELS:
        return "ERR DOMAIN"
    if not parser.in_range(seed, 0, SEED_MAX):
        return "ERR DOMAIN"
    if store.find_image(state, image_id) is not None:
        return "ERR EXISTS"
    if len(state["images"]) >= store.MAX_IMAGES:
        return "ERR CAPACITY"
    grid = store.gen_grid(width, height, seed)
    store.add_image(state, image_id, width, height, grid)
    history.record_image(state, image_id)
    return "OK IMAGE %s %d %d %d" % (
        image_id, width, height, analytics.grid_checksum(grid))


def define_filter(state, tokens):
    if len(tokens) != 6:
        return "ERR SYNTAX"
    filter_id = tokens[1]
    if not parser.valid_id(filter_id):
        return "ERR ARG"
    values = []
    for index in range(2, 6):
        number = parser.parse_int(tokens[index])
        if number is None:
            return "ERR ARG"
        values.append(number)
    brightness, contrast, saturation, blur = values
    if not parser.in_range(brightness, -100, 100):
        return "ERR DOMAIN"
    if not parser.in_range(contrast, -100, 100):
        return "ERR DOMAIN"
    if not parser.in_range(saturation, 0, 200):
        return "ERR DOMAIN"
    if not parser.in_range(blur, 0, 5):
        return "ERR DOMAIN"
    if store.find_filter(state, filter_id) is not None:
        return "ERR EXISTS"
    if len(state["filters"]) >= store.MAX_FILTERS:
        return "ERR CAPACITY"
    store.add_filter(state, filter_id, brightness, contrast, saturation, blur)
    history.record_filter(state, filter_id)
    return "OK FILTER %s %d %d %d %d" % (
        filter_id, brightness, contrast, saturation, blur)


def apply_filter(state, tokens):
    if len(tokens) != 3:
        return "ERR SYNTAX"
    image_id = tokens[1]
    filter_id = tokens[2]
    if not parser.valid_id(image_id) or not parser.valid_id(filter_id):
        return "ERR ARG"
    image = store.find_image(state, image_id)
    if image is None:
        return "ERR NOTFOUND"
    preset = store.find_filter(state, filter_id)
    if preset is None:
        return "ERR NOTFOUND"
    old_grid = image["grid"]
    new_grid = transform_grid(old_grid, image["w"], image["h"], preset)
    history.record_apply(state, image_id, old_grid)
    image["grid"] = new_grid
    state["applies"] += 1
    metrics = analytics.grid_metrics(new_grid)
    return "OK APPLY %s %s %d %d %d %d" % (
        image_id, filter_id, metrics["checksum"], metrics["mean"],
        metrics["min"], metrics["max"])
