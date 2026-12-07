"""Stateful domain operations: enroll, posture update, threat intake, scans."""

import domain
import lexer
import metrics

ENROLL_ALLOWED = ("id", "type", "posture")
UPDATE_ALLOWED = ("id", "posture")
THREAT_ALLOWED = ("id", "sev")
SCAN_ALLOWED = ("id", "depth")


class OperationEngine:
    """Mutating command surface bound to one registry and one journal."""

    __slots__ = ("registry", "journal", "seq")

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal
        self.seq = 0

    def _next_seq(self):
        self.seq += 1
        return self.seq

    def _decode(self, fields, key, low, high):
        """Return (value, err) for a bounded integer field."""
        value = lexer.decode_int(fields[key])
        if value is None:
            return None, "ARG"
        if value < low or value > high:
            return None, "RANGE"
        return value, None

    def enroll(self, fields):
        """ENROLL id=<id> type=<t> posture=<0..100>."""
        err = lexer.check_shape(fields, ENROLL_ALLOWED, ENROLL_ALLOWED)
        if err is not None:
            return ["ERR " + err]
        dev_id = lexer.decode_id(fields["id"])
        if dev_id is None:
            return ["ERR ARG"]
        if self.registry.has(dev_id):
            return ["ERR DUP"]
        posture, err = self._decode(fields, "posture", domain.POSTURE_MIN, domain.POSTURE_MAX)
        if err is not None:
            return ["ERR " + err]
        device = domain.build_device(dev_id, fields["type"], posture, self._next_seq())
        if device is None:
            return ["ERR ARG"]
        self.journal.record(dev_id, None)
        self.registry.add(device)
        return ["OK ENROLL id=%s risk=%d" % (dev_id, device.risk)]

    def update(self, fields):
        """UPDATE id=<id> posture=<0..100>."""
        err = lexer.check_shape(fields, UPDATE_ALLOWED, UPDATE_ALLOWED)
        if err is not None:
            return ["ERR " + err]
        dev_id = lexer.decode_id(fields["id"])
        if dev_id is None:
            return ["ERR ARG"]
        device = self.registry.get(dev_id)
        if device is None:
            return ["ERR NOTFOUND"]
        posture, err = self._decode(fields, "posture", domain.POSTURE_MIN, domain.POSTURE_MAX)
        if err is not None:
            return ["ERR " + err]
        self.journal.record(dev_id, domain.to_state(device))
        domain.apply_posture(device, posture, self._next_seq())
        return ["OK UPDATE id=%s risk=%d" % (dev_id, device.risk)]

    def threat(self, fields):
        """THREAT id=<id> sev=<1..5>."""
        err = lexer.check_shape(fields, THREAT_ALLOWED, THREAT_ALLOWED)
        if err is not None:
            return ["ERR " + err]
        dev_id = lexer.decode_id(fields["id"])
        if dev_id is None:
            return ["ERR ARG"]
        device = self.registry.get(dev_id)
        if device is None:
            return ["ERR NOTFOUND"]
        sev, err = self._decode(fields, "sev", domain.SEV_MIN, domain.SEV_MAX)
        if err is not None:
            return ["ERR " + err]
        self.journal.record(dev_id, domain.to_state(device))
        domain.apply_threat(device, sev, self._next_seq())
        line = "OK THREAT id=%s risk=%d blocked=%d" % (dev_id, device.risk, device.blocked)
        return [line]

    def scan(self, fields):
        """SCAN id=<id> depth=<1..3>."""
        err = lexer.check_shape(fields, SCAN_ALLOWED, SCAN_ALLOWED)
        if err is not None:
            return ["ERR " + err]
        dev_id = lexer.decode_id(fields["id"])
        if dev_id is None:
            return ["ERR ARG"]
        device = self.registry.get(dev_id)
        if device is None:
            return ["ERR NOTFOUND"]
        depth, err = self._decode(fields, "depth", domain.DEPTH_MIN, domain.DEPTH_MAX)
        if err is not None:
            return ["ERR " + err]
        profile = metrics.scan_profile(device, depth)
        return [
            "SCAN id=%s exposure=%d verdict=%s coverage=%d"
            % (dev_id, profile["exposure"], profile["verdict"], profile["coverage"])
        ]
