"""Indexed flow repository with insertion-order preservation."""

import domain


class Registry:
    """Owns the live flow table and aggregate counters."""

    def __init__(self):
        self._flows = {}
        self._order = []
        self.bytes_seen = 0
        self.register_events = 0

    def get(self, flow_id):
        """Look up one flow or None."""
        return self._flows.get(flow_id)

    def add(self, flow):
        """Insert a new flow; caller guarantees id uniqueness."""
        self._flows[flow.flow_id] = flow
        self._order.append(flow.flow_id)
        self.bytes_seen += flow.nbytes
        self.register_events += 1
        return flow

    def replace(self, flow):
        """Replace an existing flow in place, keeping table order."""
        previous = self._flows[flow.flow_id]
        self.bytes_seen += flow.nbytes - previous.nbytes
        self._flows[flow.flow_id] = flow
        return flow

    def remove(self, flow_id):
        """Delete a flow; returns False when absent."""
        flow = self._flows.get(flow_id)
        if flow is None:
            return False
        del self._flows[flow_id]
        self._order.remove(flow_id)
        self.bytes_seen -= flow.nbytes
        return True

    def ids(self):
        """Insertion-ordered identifier list."""
        return list(self._order)

    def all_flows(self):
        """Insertion-ordered live flow list."""
        return [self._flows[key] for key in self._order]

    def count(self):
        return len(self._order)

    def alerts(self):
        """Number of live flows currently in alert state."""
        total = 0
        for flow in self.all_flows():
            total += flow.alert
        return total

    def snapshot(self):
        """Deep copy of the table for journaling."""
        return [(flow.flow_id, domain.clone_flow(flow)) for flow in self.all_flows()]

    def restore(self, snapshot):
        """Replace the table with a journalled snapshot."""
        self._flows = {}
        self._order = []
        self.bytes_seen = 0
        for flow_id, flow in snapshot:
            self._flows[flow_id] = domain.clone_flow(flow)
            self._order.append(flow_id)
            self.bytes_seen += flow.nbytes
        return self


def proto_counts(flows):
    """Histogram of transport protocols across a flow list."""
    counts = {"icmp": 0, "tcp": 0, "udp": 0}
    for flow in flows:
        counts[flow.proto] += 1
    return counts
