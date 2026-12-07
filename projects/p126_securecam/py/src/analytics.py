"""Aggregate statistics over cameras and the recorded severity log."""

import store

BYTES_PER_MB = 1000000


def footprint_total(state):
    """Sum retained bytes across every camera using integer arithmetic."""
    total = 0
    for key in state.cams:
        total += state.cams[key].footprint()
    return total


def lower_median(values):
    """Insertion sort the severities then read the lower median."""
    arr = list(values)
    i = 1
    while i < len(arr):
        key = arr[i]
        j = i - 1
        while j >= 0 and arr[j] > key:
            arr[j + 1] = arr[j]
            j -= 1
        arr[j + 1] = key
        i += 1
    if not arr:
        return 0
    return arr[(len(arr) - 1) // 2]


def do_stats(state, tokens):
    if len(tokens) != 1:
        return ["ERR ARG_COUNT"]
    online = 0
    alert_cams = 0
    warn_cams = 0
    for key in state.cams:
        cam = state.cams[key]
        if cam.active == 1:
            online += 1
        label = store.cam_state(cam)
        if label == store.STATE_ALERT:
            alert_cams += 1
        elif label == store.STATE_WARN:
            warn_cams += 1
    event_count = len(state.events)
    severity_sum = 0
    for value in state.events:
        severity_sum += value
    mean = 0
    if event_count > 0:
        mean = severity_sum // event_count
    total_bytes = footprint_total(state)
    megabytes = total_bytes // BYTES_PER_MB
    median = lower_median(state.events)
    line = "STATS cams=%d online=%d alerts=%d warns=%d events=%d severity=%d bytes=%d mb=%d mean=%d median=%d" % (
        len(state.cams), online, alert_cams, warn_cams, event_count,
        severity_sum, total_bytes, megabytes, mean, median)
    return [line]
