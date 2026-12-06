"""Deterministic multi-key ordering and top-K ranking."""


def comes_after(left, right):
    if left["threat"] < right["threat"]:
        return True
    if left["threat"] == right["threat"] and left["id"] > right["id"]:
        return True
    return False


def rank_enemies(enemies):
    ordered = list(enemies)
    for index in range(1, len(ordered)):
        current = ordered[index]
        scan = index - 1
        while scan >= 0:
            left = ordered[scan]
            if not comes_after(left, current):
                break
            ordered[scan + 1] = left
            scan -= 1
        ordered[scan + 1] = current
    return ordered


def top_k(state, k):
    living = []
    for enemy in state["enemies"]:
        if enemy["alive"] == 1:
            living.append(enemy)
    if k < 1 or k > len(living):
        return None
    ordered = rank_enemies(living)
    return ordered[:k]
