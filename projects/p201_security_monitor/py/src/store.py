"""Flow container, flag bitmasks and the integer risk model."""

FLAG_INBOUND = 1
FLAG_AUTHFAIL = 2
FLAG_EXTERNAL = 4
FLAG_BULK = 8

BAND_LOW = "LOW"
BAND_MEDIUM = "MEDIUM"
BAND_HIGH = "HIGH"
BAND_CRITICAL = "CRITICAL"


def make_flow(flow_id, src, dst, port, nbytes, flags):
    return {
        "id": flow_id,
        "src": src,
        "dst": dst,
        "port": port,
        "bytes": nbytes,
        "flags": flags,
    }


def volume_component(nbytes):
    volume = nbytes // 4096
    if volume > 40:
        volume = 40
    return volume


def risk_score(flow):
    score = volume_component(flow["bytes"])
    flags = flow["flags"]
    if flags & FLAG_AUTHFAIL:
        score += 30
    if flags & FLAG_EXTERNAL:
        score += 20
    if flags & FLAG_BULK:
        score += 10
    if flow["port"] <= 1023:
        score += 10
    if flags & FLAG_INBOUND:
        score += 5
    if score > 100:
        score = 100
    return score


def risk_band(score):
    if score >= 70:
        return BAND_CRITICAL
    if score >= 45:
        return BAND_HIGH
    if score >= 20:
        return BAND_MEDIUM
    return BAND_LOW


class Store:
    def __init__(self):
        self.flows = {}
        self.order = 0

    def clear(self):
        self.flows = {}
        self.order = 0

    def count(self):
        return len(self.flows)

    def has(self, flow_id):
        return flow_id in self.flows

    def get(self, flow_id):
        return self.flows.get(flow_id)

    def insert(self, flow):
        self.flows[flow["id"]] = flow
        self.order += 1
        return flow

    def remove(self, flow_id):
        flow = self.flows.get(flow_id)
        if flow is None:
            return None
        del self.flows[flow_id]
        return flow

    def all_flows(self):
        return list(self.flows.values())

    def id_list(self):
        ids = []
        for flow_id in self.flows:
            ids.append(flow_id)
        ids.sort()
        return ids
