"""State transitions, password construction and deterministic shuffling."""

from analytics import analyze_password
from store import MAX_PROFILES, Profile, class_pool, combined_pool


def add_profile(store, history, name, length, classes, noambig):
    """Create a profile or report a duplicate/capacity error."""
    if store.find(name) is not None:
        return "ERR EXISTS"
    if len(store.profiles) >= MAX_PROFILES:
        return "ERR FULL"
    profile = Profile(name, length, classes, noambig)
    store.profiles.append(profile)
    history.record("ADD", name, None)
    return None


def update_profile(store, history, name, length, classes, noambig):
    """Replace configuration fields while preserving the profile name."""
    current = store.find(name)
    if current is None:
        return "ERR NOTFOUND"
    before = current.copy()
    current.length = length
    current.classes = classes
    current.noambig = noambig
    history.record("UPDATE", name, before)
    return None


def delete_profile(store, history, name):
    """Delete one profile and retain its prior value for undo."""
    current = store.find(name)
    if current is None:
        return "ERR NOTFOUND"
    before = current.copy()
    store.remove(name)
    history.record("DEL", name, before)
    return None


def generate_passwords(store, name, count, stats):
    """Generate count passwords with class coverage and a seeded shuffle."""
    profile = store.find(name)
    if profile is None:
        return None, "ERR NOTFOUND"
    passwords = []
    for unused_index in range(count):
        chars = []
        for bit in (1, 2, 4, 8):
            pool = class_pool(profile.classes, bit, profile.noambig)
            if len(pool) > 0:
                chars.append(pool[store.rand_below(len(pool))])
        pool = combined_pool(profile.classes, profile.noambig)
        while len(chars) < profile.length:
            chars.append(pool[store.rand_below(len(pool))])
        index = len(chars) - 1
        while index > 0:
            swap_at = store.rand_below(index + 1)
            temporary = chars[index]
            chars[index] = chars[swap_at]
            chars[swap_at] = temporary
            index -= 1
        password = "".join(chars)
        passwords.append(password)
        stats.record(analyze_password(password))
    return passwords, None
