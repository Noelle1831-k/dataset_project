"""Undo stack recording inverse actions for every successful mutation."""

MAX_HISTORY = 4096


def can_record(state):
    return len(state.history) < MAX_HISTORY


def record_create(state, dataset_id):
    state.history.append(("CREATE", dataset_id))


def record_set(state, dataset_id, old_sample):
    copy = None if old_sample is None else old_sample.copy()
    state.history.append(("SET", dataset_id, old_sample.sample_id if old_sample else None, copy))


def record_del(state, dataset_id, old_sample):
    state.history.append(("DEL", dataset_id, old_sample.sample_id, old_sample.copy()))


def record_train(state, dataset_id, old_k):
    state.history.append(("TRAIN", dataset_id, old_k))


def undo(state):
    """Replay exactly one inverse action, newest first."""
    if len(state.history) == 0:
        return None, "NOHIST"
    entry = state.history.pop()
    action = entry[0]
    dataset = state.find_dataset(entry[1])
    if action == "CREATE":
        state.remove_dataset(entry[1])
        return action, None
    if dataset is None:
        return action, "NOENT"
    if action == "SET":
        sample_id = entry[2]
        old_sample = entry[3]
        if old_sample is None:
            state.remove_sample(dataset, sample_id)
        else:
            state.set_sample(dataset, old_sample.copy())
        return action, None
    if action == "DEL":
        state.set_sample(dataset, entry[3].copy())
        return action, None
    if action == "TRAIN":
        dataset.model_k = entry[2]
        return action, None
    return action, "CMD"
