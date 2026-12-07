from dataclasses import dataclass

CHANNELS = {"JPEG": 3, "PNG": 4, "GIF": 3}
FORMAT_BP = {"JPEG": 3500, "PNG": 6000, "GIF": 5000}
ALGO_BP = {"NEAREST": 10000, "BILINEAR": 11000, "LANCZOS": 12500}


@dataclass
class Image:
    image_id: int
    fmt: str
    src_w: int
    src_h: int
    box_w: int
    box_h: int
    mode: str
    algo: str
    status: str
    out_w: int
    out_h: int
    out_bytes: int
    saved: int


class State:
    def __init__(self):
        self.images = {}
        self.history = []


def new_state():
    return State()


def clone_images(images):
    copied = {}
    for image_id, item in images.items():
        copied[image_id] = Image(
            item.image_id, item.fmt, item.src_w, item.src_h,
            item.box_w, item.box_h, item.mode, item.algo,
            item.status, item.out_w, item.out_h,
            item.out_bytes, item.saved,
        )
    return copied


def find_image(state, image_id):
    return state.images.get(image_id)


def create_image(image_id, fmt, src_w, src_h, box_w, box_h, out_w, out_h):
    return Image(
        image_id, fmt, src_w, src_h, box_w, box_h,
        "FIT", "BILINEAR", "PENDING", out_w, out_h, 0, 0,
    )


def source_bytes(item):
    return item.src_w * item.src_h * CHANNELS[item.fmt]


def estimate_bytes(item):
    pixels = item.out_w * item.out_h
    channels = CHANNELS[item.fmt]
    value = pixels * channels * FORMAT_BP[item.fmt] * ALGO_BP[item.algo]
    value //= 100000000
    return value if value > 0 else 1


def sorted_images(state):
    return [state.images[key] for key in sorted(state.images)]
