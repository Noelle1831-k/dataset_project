"""State transitions for series, observations, alerts, and acknowledgement."""
import history
import parser
import store


def trunc_div(num, den):
    if den == 0:
        return 0
    negative = num < 0
    absolute = abs(num) // abs(den)
    return -absolute if negative else absolute


def create_series(state, parts):
    if len(parts) != 4:
        return "ERR SYNTAX"
    series_id = parts[1]
    window = parser.parse_int(parts[2])
    threshold = parser.parse_int(parts[3])
    if not parser.valid_id(series_id) or window is None or threshold is None:
        return "ERR ARG"
    if window < 2 or window > 50 or threshold < 0 or threshold > 100000:
        return "ERR RANGE"
    history.snapshot(state)
    if series_id in state["series"]:
        state["series"][series_id]["window"] = window
        state["series"][series_id]["threshold_bp"] = threshold
    else:
        if len(state["series"]) >= store.MAX_SERIES:
            state["snapshots"].pop()
            return "ERR FULL"
        state["series"][series_id] = store.new_series(series_id, window, threshold)
    return "OK SERIES " + series_id


def delete_series(state, parts):
    if len(parts) != 2:
        return "ERR SYNTAX"
    series_id = parts[1]
    if series_id not in state["series"]:
        return "ERR NOT_FOUND"
    history.snapshot(state)
    del state["series"][series_id]
    kept = []
    for anomaly in state["anomalies"]:
        if anomaly["sid"] != series_id:
            kept.append(anomaly)
    state["anomalies"] = kept
    return "OK DELETE " + series_id


def observe(state, parts):
    if len(parts) != 4:
        return "ERR SYNTAX"
    series_id = parts[1]
    timestamp = parser.parse_int(parts[2])
    value = parser.parse_int(parts[3])
    if timestamp is None or value is None:
        return "ERR ARG"
    if timestamp < 0 or timestamp > 1000000000 or abs(value) > 1000000:
        return "ERR RANGE"
    series = state["series"].get(series_id)
    if series is None:
        return "ERR NOT_FOUND"
    index = store.find_point(series["points"], timestamp)
    if index < 0 and len(series["points"]) >= store.MAX_POINTS:
        return "ERR FULL"
    history.snapshot(state)
    if index >= 0:
        series["points"][index]["value"] = value
    else:
        store.insert_point(series["points"], {"ts": timestamp, "value": value})
    return "OK OBSERVE {} {}".format(series_id, timestamp)


def analyze(state, parts):
    if len(parts) != 2:
        return "ERR SYNTAX"
    series_id = parts[1]
    series = state["series"].get(series_id)
    if series is None:
        return "ERR NOT_FOUND"
    points = series["points"]
    if len(points) < 2:
        return "ERR STATE"
    count = min(series["window"], len(points))
    window = points[-count:]
    total = 0
    for point in window:
        total += point["value"]
    mean = trunc_div(total, count)
    mad = 0
    for point in window:
        mad += abs(point["value"] - mean)
    mad = mad // count
    latest = window[-1]
    deviation = abs(latest["value"] - mean)
    existing = store.find_anomaly_at(state, series_id, latest["ts"])
    if existing is not None:
        return "ANOMALY {} {} {} {} {}".format(existing["aid"], series_id,
            latest["ts"], latest["value"], existing["score"])
    anomalous = (mad == 0 and deviation > 0) or (
        mad > 0 and deviation * 10000 > series["threshold_bp"] * mad)
    if not anomalous:
        return "OK ANALYZE {} normal".format(series_id)
    history.snapshot(state)
    score = deviation * 10000
    if mad > 0:
        score = score // mad
    anomaly = {
        "aid": "A" + str(state["next_anomaly"]), "sid": series_id,
        "ts": latest["ts"], "value": latest["value"], "score": score,
        "acked": False,
    }
    state["next_anomaly"] += 1
    state["anomalies"].append(anomaly)
    return "ANOMALY {} {} {} {} {}".format(anomaly["aid"], series_id,
        anomaly["ts"], anomaly["value"], score)


def acknowledge(state, parts):
    if len(parts) != 2:
        return "ERR SYNTAX"
    anomaly = store.find_anomaly(state, parts[1])
    if anomaly is None:
        return "ERR NOT_FOUND"
    if anomaly["acked"]:
        return "ERR EXISTS"
    history.snapshot(state)
    anomaly["acked"] = True
    return "OK ACK " + anomaly["aid"]
