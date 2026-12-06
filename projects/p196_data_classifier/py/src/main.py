"""stdin-to-stdout command router for the data classifier."""

import sys

import analytics
import history
import mutations
import parser
import query
from store import State


def _dataset(state, tokens):
    if len(tokens) < 2:
        return None, ["ERR ARGS"]
    dataset_id = tokens[1]
    if not parser.valid_id(dataset_id):
        return None, ["ERR ID"]
    dataset = state.find_dataset(dataset_id)
    if dataset is None:
        return None, ["ERR NOENT"]
    return dataset, None


def _parse_features(tokens):
    features = []
    for token in tokens:
        value = parser.parse_feature(token)
        if value is None:
            return None
        features.append(value)
    return features


def dispatch(state, tokens):
    command = tokens[0].upper()
    if command == "CREATE":
        return mutations.create_dataset(state, tokens)
    if command == "SET":
        dataset, error = _dataset(state, tokens)
        if error is not None:
            return error
        return mutations.set_sample(state, tokens, dataset)
    if command == "DEL":
        dataset, error = _dataset(state, tokens)
        if error is not None:
            return error
        return mutations.delete_sample(state, tokens, dataset)
    if command == "TRAIN":
        dataset, error = _dataset(state, tokens)
        if error is not None:
            return error
        return mutations.train_model(state, tokens, dataset)
    if command == "PREDICT":
        dataset, error = _dataset(state, tokens)
        if error is not None:
            return error
        if len(tokens) != 2 + dataset.feature_count:
            return ["ERR ARGS"]
        features = _parse_features(tokens[2:])
        if features is None:
            return ["ERR NUM"]
        if dataset.model_k <= 0:
            return ["ERR MODEL"]
        result = query.predict(dataset, features)
        if result is None:
            return ["ERR MODEL"]
        label, confidence, mean_distance = result
        return [
            "OK PREDICT {} {} {} {}".format(
                dataset.dataset_id, label, confidence, mean_distance
            )
        ]
    if command == "EVAL":
        dataset, error = _dataset(state, tokens)
        if error is not None:
            return error
        if len(tokens) != 2:
            return ["ERR ARGS"]
        if dataset.model_k <= 0 or len(dataset.samples) < 2:
            return ["ERR MODEL"]
        return analytics.evaluate(dataset)
    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR ARGS"]
        action, error = history.undo(state)
        if error is not None:
            return ["ERR " + error]
        return ["OK UNDO " + action]
    return ["ERR CMD"]


def main():
    state = State()
    for raw_line in sys.stdin:
        tokens = parser.split_command(raw_line)
        if len(tokens) == 0:
            continue
        if tokens[0].upper() == "QUIT":
            return 0
        for line in dispatch(state, tokens):
            print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
