"""Listing and filtering queries over the garage."""

from parser import valid_class


def car_line(car):
    return "%s %s p=%d g=%d w=%d lvl=%d slots=%d" % (
        car.cid,
        car.klass,
        car.power,
        car.grip,
        car.weight,
        car.level,
        car.slots,
    )


def cmd_list(garage, args):
    if len(args) > 1:
        return "ERR BAD_ARG"
    wanted = None
    if len(args) == 1:
        if not valid_class(args[0]):
            return "ERR BAD_CLASS"
        wanted = args[0]
    lines = []
    for car in garage.sorted_cars():
        if wanted is not None and car.klass != wanted:
            continue
        lines.append(car_line(car))
    lines.append("END LIST %d" % len(lines))
    return "\n".join(lines)


def find_by_class(garage, klass):
    """Return every car of a class in ascending id order (used by reports)."""
    picked = []
    for car in garage.sorted_cars():
        if car.klass == klass:
            picked.append(car)
    return picked
