"""Profile predicates, deterministic listing and display formatting."""

from parser import classes_text


def matches(profile, mode):
    """Evaluate a list filter without side effects."""
    if mode == "all":
        return True
    if mode == "clean":
        return profile.noambig == 1
    bit = {"u": 1, "l": 2, "d": 4, "s": 8}.get(mode, 0)
    return bit != 0 and (profile.classes & bit) != 0


def filtered(store, mode):
    """Return matching profiles in ascending ASCII name order."""
    selected = []
    for profile in store.profiles:
        if matches(profile, mode):
            selected.append(profile)
    selected.sort(key=lambda item: item.name)
    return selected


def format_item(profile):
    return "ITEM %s %d %s %d" % (
        profile.name,
        profile.length,
        classes_text(profile.classes),
        profile.noambig,
    )
