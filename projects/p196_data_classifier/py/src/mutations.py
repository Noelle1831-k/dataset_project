"""State transitions for CREATE, SET, DEL and TRAIN commands."""

from parser import parse_int, parse_feature, valid_id
from store import Dataset, Sample
import history


def _bounded(token, low, high):
    value = parse_int(token)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def create_dataset(state, tokens):
    if len(tokens) != 4:
        return ["ERR ARGS"]
    dataset_id = tokens[1]
    if not valid_id(dataset_id):
        return ["ERR ID"]
    feature_count = _bounded(tokens[2], 1, 8)
    class_count = _bounded(tokens[3], 2, 8)
    if feature_count is None or class_count is None:
        return ["ERR NUM"]
    if state.find_dataset(dataset_id) is not None:
        return ["ERR EXISTS"]
    if len(state.datasets) >= 64:
        return ["ERR CAP"]
    dataset = Dataset(dataset_id, feature_count, class_count)
    if not state.add_dataset(dataset):
        return ["ERR CAP"]
    history.record_create(state, dataset_id)
    return ["OK CREATE {} {} {}".format(dataset_id, feature_count, class_count)]


def set_sample(state, tokens, dataset):
    if len(tokens) < 4:
        return ["ERR ARGS"]
    sample_id = tokens[2]
    if not valid_id(sample_id):
        return ["ERR ID"]
    expected = 4 + dataset.feature_count
    if len(tokens) != expected:
        return ["ERR ARGS"]
    label = _bounded(tokens[3], 0, dataset.class_count - 1)
    if label is None:
        return ["ERR NUM"]
    features = []
    for token in tokens[4:]:
        value = parse_feature(token)
        if value is None:
            return ["ERR NUM"]
        features.append(value)
    if not history.can_record(state):
        return ["ERR HIST"]
    old = dataset.samples.get(sample_id)
    if old is None and len(dataset.samples) >= 256:
        return ["ERR CAP"]
    history.record_set(state, dataset.dataset_id, old)
    sample = Sample(sample_id, label, features)
    state.set_sample(dataset, sample)
    kind = "UPDATE" if old is not None else "ADD"
    return ["OK {} {} {}".format(kind, dataset.dataset_id, sample_id)]


def delete_sample(state, tokens, dataset):
    if len(tokens) != 3:
        return ["ERR ARGS"]
    sample_id = tokens[2]
    if not valid_id(sample_id):
        return ["ERR ID"]
    old = dataset.samples.get(sample_id)
    if old is None:
        return ["ERR NOENT"]
    if not history.can_record(state):
        return ["ERR HIST"]
    history.record_del(state, dataset.dataset_id, old)
    state.remove_sample(dataset, sample_id)
    return ["OK DEL {} {}".format(dataset.dataset_id, sample_id)]


def train_model(state, tokens, dataset):
    if len(tokens) != 3:
        return ["ERR ARGS"]
    k = parse_int(tokens[2])
    if k is None:
        return ["ERR NUM"]
    if k < 1 or k > 20:
        return ["ERR RANGE"]
    rows = dataset.sample_list()
    if len(rows) < 2 or len(dataset.used_classes()) < 2:
        return ["ERR MODEL"]
    if k > len(rows):
        return ["ERR RANGE"]
    if not history.can_record(state):
        return ["ERR HIST"]
    history.record_train(state, dataset.dataset_id, dataset.model_k)
    dataset.model_k = k
    return ["OK TRAIN {} {} {}".format(dataset.dataset_id, k, len(rows))]
