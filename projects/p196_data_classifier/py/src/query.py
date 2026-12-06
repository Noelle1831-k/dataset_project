"""Deterministic distance, neighbour selection and vote helpers."""

import ranking


def squared_distance(left, right):
    total = 0
    for a, b in zip(left, right):
        diff = a - b
        total += diff * diff
    return total


def build_neighbors(dataset, features, exclude_id=None):
    neighbors = []
    for sample in dataset.sample_list():
        if exclude_id is not None and sample.sample_id == exclude_id:
            continue
        distance = squared_distance(features, sample.features)
        neighbors.append((distance, sample.sample_id, sample.label))
    return neighbors


def select_neighbors(dataset, features, exclude_id=None):
    neighbors = build_neighbors(dataset, features, exclude_id)
    return ranking.nearest(neighbors, dataset.model_k)


def vote(selected):
    counts = {}
    sums = {}
    for distance, _sample_id, label in selected:
        counts[label] = counts.get(label, 0) + 1
        sums[label] = sums.get(label, 0) + distance
    winner = min(counts, key=lambda label: (-counts[label], label))
    votes = counts[winner]
    confidence = votes * 10000 // len(selected)
    mean_distance = sums[winner] // votes
    return winner, confidence, mean_distance


def predict(dataset, features):
    selected = select_neighbors(dataset, features)
    if len(selected) == 0:
        return None
    return vote(selected)
