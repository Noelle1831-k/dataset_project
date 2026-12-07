"""State transitions: canvas creation, background detection, selection, crop."""

from parser import Err, in_range, need_argc, need_id, parse_int
from store import MAX_DIM, MAX_IMAGES, bbox_of, corners_tone


def cmd_def(store, history, args):
    """Create a fresh canvas and record its absence for undo."""
    need_argc(args, 4)
    image_id = need_id(args[0])
    width = parse_int(args[1])
    height = parse_int(args[2])
    seed = parse_int(args[3])
    in_range(width, 1, MAX_DIM)
    in_range(height, 1, MAX_DIM)
    in_range(seed, 0, 1000)
    if image_id in store.images:
        raise Err("EXISTS", image_id)
    if store.count() >= MAX_IMAGES:
        raise Err("RANGE")
    history.push("DEF", image_id, None)
    image = store.create(image_id, width, height, seed)
    return ["OK DEF " + image.image_id + " " + str(image.width) + " " + str(image.height)]


def cmd_bg(store, history, args):
    """Detect background by corner tone proximity and rewrite the mask."""
    need_argc(args, 2)
    image_id = need_id(args[0])
    tolerance = parse_int(args[1])
    in_range(tolerance, 0, 255)
    image = store.lookup(image_id)
    history.push("BG", image_id, image.clone())
    tone = corners_tone(image)
    image.bg_tone = tone
    bgcount = 0
    for i in range(len(image.pixels)):
        diff = image.pixels[i] - tone
        if diff < 0:
            diff = -diff
        if diff <= tolerance:
            image.mask[i] = 1
            bgcount += 1
        else:
            image.mask[i] = 0
    return ["OK BG " + image_id + " " + str(tone) + " " + str(bgcount)]


def cmd_select(store, history, args):
    """Force a clipped rectangle of pixels back into the subject layer."""
    need_argc(args, 5)
    image_id = need_id(args[0])
    x1 = parse_int(args[1])
    y1 = parse_int(args[2])
    x2 = parse_int(args[3])
    y2 = parse_int(args[4])
    if x1 > x2 or y1 > y2:
        raise Err("RANGE")
    image = store.lookup(image_id)
    if x1 >= image.width or y1 >= image.height or x2 < 0 or y2 < 0:
        raise Err("RANGE")
    if x1 < 0:
        x1 = 0
    if y1 < 0:
        y1 = 0
    if x2 >= image.width:
        x2 = image.width - 1
    if y2 >= image.height:
        y2 = image.height - 1
    history.push("SELECT", image_id, image.clone())
    for y in range(y1, y2 + 1):
        for x in range(x1, x2 + 1):
            image.mask[image.index(x, y)] = 0
    subj = image.subject_count()
    coords = [x1, y1, x2, y2, subj]
    text = "OK SELECT " + image_id
    for value in coords:
        text += " " + str(value)
    return [text]


def cmd_replace(store, history, args):
    """Choose the compositing colour used for background pixels."""
    need_argc(args, 2)
    image_id = need_id(args[0])
    color = parse_int(args[1])
    in_range(color, -1, 255)
    image = store.lookup(image_id)
    history.push("REPLACE", image_id, image.clone())
    image.replace_color = color
    return ["OK REPLACE " + image_id + " " + str(color)]


def cmd_crop(store, history, args):
    """Crop the canvas down to the subject bounding box."""
    need_argc(args, 1)
    image_id = need_id(args[0])
    image = store.lookup(image_id)
    box = bbox_of(image)
    if box is None:
        raise Err("EMPTY", image_id)
    x1, y1, x2, y2 = box
    new_w = x2 - x1 + 1
    new_h = y2 - y1 + 1
    history.push("CROP", image_id, image.clone())
    pixels = []
    mask = []
    for y in range(y1, y2 + 1):
        for x in range(x1, x2 + 1):
            old = image.index(x, y)
            pixels.append(image.pixels[old])
            mask.append(image.mask[old])
    image.width = new_w
    image.height = new_h
    image.pixels = pixels
    image.mask = mask
    parts = ["OK CROP", image_id, str(x1), str(y1), str(x2), str(y2), str(new_w), str(new_h)]
    return [" ".join(parts)]
