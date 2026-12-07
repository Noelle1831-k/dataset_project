"""Entity containers, lookup helpers and deterministic grid generation."""

MAX_IMAGES = 64
MAX_FILTERS = 64
LCG_MOD = 2147483647
LCG_MUL = 48271
MAX_PIXELS = 1024


def init_state():
    return {
        "images": {},
        "filters": {},
        "history": [],
        "applies": 0,
        "undos": 0,
    }


def gen_grid(width, height, seed):
    state = seed % (LCG_MOD - 1) + 1
    total = width * height
    grid = []
    step = 0
    while step < total:
        state = (state * LCG_MUL) % LCG_MOD
        grid.append(state % 256)
        step += 1
    return grid


def find_image(state, image_id):
    if image_id in state["images"]:
        return state["images"][image_id]
    return None


def find_filter(state, filter_id):
    if filter_id in state["filters"]:
        return state["filters"][filter_id]
    return None


def add_image(state, image_id, width, height, grid):
    state["images"][image_id] = {
        "id": image_id,
        "w": width,
        "h": height,
        "grid": grid,
    }


def add_filter(state, filter_id, brightness, contrast, saturation, blur):
    state["filters"][filter_id] = {
        "id": filter_id,
        "brightness": brightness,
        "contrast": contrast,
        "saturation": saturation,
        "blur": blur,
    }


def remove_image(state, image_id):
    if image_id in state["images"]:
        del state["images"][image_id]


def remove_filter(state, filter_id):
    if filter_id in state["filters"]:
        del state["filters"][filter_id]
