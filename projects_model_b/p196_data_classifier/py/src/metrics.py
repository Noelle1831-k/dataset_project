"""Classifier scoring and canonical stdout formatting."""

import search


def accuracy_bps(samples, model):
    """Compute resubstitution accuracy in basis points."""
    if not samples:
        return 0
    correct = 0
    for item in samples:
        predicted, _ = search.nearest_centroid(model, item.x, item.y)
        if predicted == item.label:
            correct += 1
    return (correct * 10000) // len(samples)


def format_error(code):
    """Render the single canonical error line."""
    return ["ERR " + str(code)]


def format_result(result):
    """Convert an operation result into zero or more output lines."""
    if not result.get("ok"):
        return format_error(result.get("error", "INTERNAL"))
    kind = result["kind"]
    if kind == "REGISTER":
        return [f"REGISTER id={result['id']} class={result['label']} "
                f"total={result['total']}"]
    if kind == "UPDATE":
        return [f"UPDATE id={result['id']} class={result['label']} "
                f"total={result['total']}"]
    if kind == "REMOVE":
        return [f"REMOVE id={result['id']} total={result['total']}"]
    if kind == "TRAIN":
        return [f"TRAIN classes={result['classes']} samples={result['samples']} "
                f"accuracy_bps={result['accuracy_bps']}"]
    if kind == "PREDICT":
        return [f"PREDICT class={result['label']} distance={result['distance']} "
                f"centroids={result['centroids']}"]
    if kind == "ROLLBACK":
        trained = 1 if result["trained"] else 0
        return [f"ROLLBACK restored={result['restored']} total={result['total']} "
                f"trained={trained}"]
    if kind == "LEADERBOARD":
        lines = []
        for index, row in enumerate(result["rows"], 1):
            lines.append(
                f"LEADERBOARD rank={index} class={row['label']} "
                f"count={row['count']} centroid={row['cx']},{row['cy']} "
                f"spread={row['spread']}"
            )
        return lines
    return format_error("INTERNAL")
