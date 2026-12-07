"""Stateful mutation handlers and their policy gates."""

from domain import CLOSED, MAX_ASSETS, MAX_FINDINGS, OPEN, validate_asset, validate_finding
from registry import ensure_asset
from lexer import decode_int, decode_upper, decode_word, range_code


class OperationEngine:
    """Applies REGISTER / FINDING / PATCH against registry and journal."""

    def __init__(self, registry, journal, domain_module):
        self.registry = registry
        self.journal = journal
        self.domain = domain_module

    def register(self, fields):
        extra = set(fields) - {"id", "host", "crit"}
        if extra:
            return "SYNTAX", []
        asset_id = decode_word(fields.get("id"))
        host = decode_word(fields.get("host"))
        raw_crit = fields.get("crit")
        crit = 50
        if raw_crit is not None:
            crit = decode_int(raw_crit)
            if crit is None:
                return "ARG", []
        if asset_id is None or host is None:
            return "ARG", []
        if range_code(crit, 0, 100) is not None:
            return "RANGE", []
        if self.registry.find(asset_id) is not None:
            return "DUPLICATE", []
        if self.registry.count_assets() >= MAX_ASSETS:
            return "FULL", []
        asset = validate_asset(asset_id, host, crit)
        self.registry.add_asset(asset)
        self.journal.record_register(asset_id)
        return None, ["OK asset=%s crit=%d" % (asset_id, crit)]

    def finding(self, fields):
        extra = set(fields) - {"asset", "cve", "sev", "cvss"}
        if extra:
            return "SYNTAX", []
        asset_id = decode_word(fields.get("asset"))
        cve = decode_word(fields.get("cve"), 32)
        sev = decode_upper(fields.get("sev"), self.domain.SEV_WEIGHTS.keys())
        cvss = decode_int(fields.get("cvss"))
        if asset_id is None or cve is None or sev is None or cvss is None:
            return "ARG", []
        if range_code(cvss, 0, 100) is not None:
            return "RANGE", []
        asset, code = ensure_asset(self.registry, asset_id)
        if code is not None:
            return code, []
        if cve in asset.findings:
            return "DUPLICATE", []
        if self.registry.count_findings() >= MAX_FINDINGS:
            return "FULL", []
        row = validate_finding(asset_id, cve, sev, cvss)
        asset.findings[cve] = row
        self.journal.record_finding(asset_id, cve)
        return None, ["OK finding=%s risk=%d" % (cve, row.risk())]

    def patch(self, fields):
        extra = set(fields) - {"asset", "cve"}
        if extra:
            return "SYNTAX", []
        asset_id = decode_word(fields.get("asset"))
        cve = decode_word(fields.get("cve"), 32)
        if asset_id is None or cve is None:
            return "ARG", []
        asset, code = ensure_asset(self.registry, asset_id)
        if code is not None:
            return code, []
        row = asset.findings.get(cve)
        if row is None:
            return "NOT_FOUND", []
        if row.status == CLOSED:
            return "STATE", []
        row.status = CLOSED
        self.journal.record_patch(asset_id, cve)
        return None, ["OK closed=%s" % cve]

    def handle(self, command, fields):
        """Route a mutating verb; None means unknown verb."""
        if command == "REGISTER":
            return self.register(fields)
        if command == "FINDING":
            return self.finding(fields)
        if command == "PATCH":
            return self.patch(fields)
        return None


def status_of(row):
    return OPEN if row.status == OPEN else CLOSED
