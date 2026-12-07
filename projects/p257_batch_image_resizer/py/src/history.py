from parser import CliError
import store

HISTORY_LIMIT = 128


def snapshot(state):
    return store.clone_images(state.images)


def record(state, label, saved_images):
    state.history.append((saved_images, label))
    while len(state.history) > HISTORY_LIMIT:
        del state.history[0]


def undo(state):
    if not state.history:
        raise CliError("EMPTY_HISTORY")
    saved_images, label = state.history.pop()
    state.images = saved_images
    return label


def depth(state):
    return len(state.history)


def latest_label(state):
    if not state.history:
        return "NONE"
    return state.history[-1][1]


def replay_labels(state):
    labels = []
    for entry in state.history:
        labels.append(entry[1])
    return labels


def clear(state):
    state.history = []
