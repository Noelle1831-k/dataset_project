"""Core entity container: shape records, indexes and geometry predicates."""

MAX_SHAPES = 512
COORD_MAX = 100000
SIZE_MAX = 100000
GRID_MAX = 4096
LAYER_MAX = 9
ID_FIELD = 0
X_FIELD = 1
Y_FIELD = 2
W_FIELD = 3
H_FIELD = 4
L_FIELD = 5


def new_state():
    return {"grid": 0, "shapes": [], "undo": []}


def shape(id_value, x, y, w, h, layer):
    return [id_value, x, y, w, h, layer]


def find_index(shapes, target):
    index = 0
    while index < len(shapes):
        if shapes[index][ID_FIELD] == target:
            return index
        index += 1
    return -1


def find_shape(shapes, target):
    index = find_index(shapes, target)
    if index < 0:
        return None
    return shapes[index]


def area(item):
    return item[W_FIELD] * item[H_FIELD]


def layer_of(item):
    return item[L_FIELD]


def capacity_left(shapes):
    return MAX_SHAPES - len(shapes)


def bbox_contains(item, x, y, w, h):
    if item[X_FIELD] < x or item[Y_FIELD] < y:
        return False
    if item[X_FIELD] + item[W_FIELD] > x + w:
        return False
    if item[Y_FIELD] + item[H_FIELD] > y + h:
        return False
    return True


def boxes_overlap(first, second):
    left = max(first[X_FIELD], second[X_FIELD])
    right = min(first[X_FIELD] + first[W_FIELD], second[X_FIELD] + second[W_FIELD])
    if right - left <= 0:
        return False
    top = max(first[Y_FIELD], second[Y_FIELD])
    bottom = min(first[Y_FIELD] + first[H_FIELD], second[Y_FIELD] + second[H_FIELD])
    if bottom - top <= 0:
        return False
    return True


def sorted_ids(shapes):
    ids = []
    for item in shapes:
        ids.append(item[ID_FIELD])
    ids.sort()
    return ids
