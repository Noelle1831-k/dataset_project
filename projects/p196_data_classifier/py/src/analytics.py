"""Aggregate leave-one-out evaluation and class ranking reports."""

import query
import ranking


def evaluate(dataset):
    rows = dataset.sample_list()
    metrics = {}
    for label in dataset.used_classes():
        metrics[label] = {
            "label": label,
            "support": 0,
            "correct": 0,
            "distance_sum": 0,
        }
    correct = 0
    for sample in rows:
        selected = query.select_neighbors(
            dataset, sample.features, exclude_id=sample.sample_id
        )
        if len(selected) == 0:
            continue
        predicted, _confidence, mean_distance = query.vote(selected)
        metric = metrics[sample.label]
        metric["support"] += 1
        metric["distance_sum"] += mean_distance
        if predicted == sample.label:
            metric["correct"] += 1
            correct += 1
    total = len(rows)
    accuracy = correct * 10000 // total if total > 0 else 0
    lines = ["EVAL {} {} {} {}".format(dataset.dataset_id, correct, total, accuracy)]
    report_rows = []
    for metric in metrics.values():
        support = metric["support"]
        precision = metric["correct"] * 10000 // support if support > 0 else 0
        mean_distance = metric["distance_sum"] // support if support > 0 else 0
        report_rows.append(
            {
                "label": metric["label"],
                "support": support,
                "correct": metric["correct"],
                "precision": precision,
                "mean_distance": mean_distance,
            }
        )
    for row in ranking.rank_classes(report_rows):
        lines.append(
            "CLASS {} {} {} {} {}".format(
                row["label"],
                row["support"],
                row["correct"],
                row["precision"],
                row["mean_distance"],
            )
        )
    return lines
