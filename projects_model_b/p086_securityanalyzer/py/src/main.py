"""Stdin -> stdout loop and command table for SecurityAnalyzer."""

import sys

import domain
from domain import SEV_WEIGHTS
from journal import JournalLog
from lexer import LexError, decode_int, decode_upper, decode_word, parse_line, range_code
from metrics import format_asset, format_finding, format_stats, summarise
from ops import OperationEngine
from registry import Registry
from search import filter_rows, leaderboard, row_totals


class AnalyzerCli:
    """Owns the session state and translates lines into response lines."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.engine = OperationEngine(self.registry, self.journal, domain)
        self.routes = {
            "FILTER": self.cmd_filter,
            "REPORT": self.cmd_report,
            "LEADERBOARD": self.cmd_leaderboard,
            "ROLLBACK": self.cmd_rollback,
        }

    def cmd_filter(self, fields):
        extra = set(fields) - {"sev", "asset", "status", "cvss_min"}
        if extra:
            return "SYNTAX", []
        sev = None
        raw = fields.get("sev")
        if raw is not None:
            sev = decode_upper(raw, SEV_WEIGHTS.keys())
            if sev is None:
                return "ARG", []
        asset_id = None
        raw = fields.get("asset")
        if raw is not None:
            asset_id = decode_word(raw)
            if asset_id is None:
                return "ARG", []
            if self.registry.find(asset_id) is None:
                return "NOT_FOUND", []
        status = None
        raw = fields.get("status")
        if raw is not None:
            status = raw.lower()
            if status not in ("open", "closed"):
                return "ARG", []
        cvss_min = None
        raw = fields.get("cvss_min")
        if raw is not None:
            cvss_min = decode_int(raw)
            if cvss_min is None:
                return "ARG", []
            if range_code(cvss_min, 0, 100) is not None:
                return "RANGE", []
        rows = filter_rows(self.registry, sev, asset_id, status, cvss_min)
        if not rows:
            return None, ["NONE"]
        opened, risk_total = row_totals(rows)
        lines = [format_finding(row) for row in rows]
        lines.append("FILTER count=%d open=%d risk=%d" % (len(rows), opened, risk_total))
        return None, lines

    def cmd_report(self, fields):
        extra = set(fields) - {"asset"}
        if extra:
            return "SYNTAX", []
        raw = fields.get("asset")
        if raw is None:
            lines = []
            for asset_id in self.registry.asset_ids():
                lines.append(format_asset(self.registry.assets[asset_id]))
            lines.append(
                "SUMMARY assets=%d findings=%d open=%d total_risk=%d"
                % (
                    self.registry.count_assets(),
                    self.registry.count_findings(),
                    self.registry.count_open(),
                    self.registry.total_risk(),
                )
            )
            return None, lines
        asset_id = decode_word(raw)
        asset = self.registry.find(asset_id)
        if asset is None:
            return "NOT_FOUND", []
        lines = [format_asset(asset)]
        for cve in sorted(asset.findings):
            lines.append(format_finding(asset.findings[cve]))
        opened, risk_total = row_totals(asset.open_rows())
        lines.append("SUMMARY findings=%d open=%d risk=%d" % (len(asset.findings), opened, risk_total))
        return None, lines

    def cmd_leaderboard(self, fields):
        extra = set(fields) - {"n"}
        if extra:
            return "SYNTAX", []
        raw = fields.get("n")
        limit = 5
        if raw is not None:
            limit = decode_int(raw)
            if limit is None:
                return "ARG", []
            if range_code(limit, 1, 100) is not None:
                return "RANGE", []
        ranked = leaderboard(self.registry, limit)
        lines = []
        position = 1
        for risk, opened, asset_id, asset in ranked:
            lines.append(
                "RANK pos=%d id=%s host=%s risk=%d open=%d posture=%d"
                % (position, asset_id, asset.host, risk, opened, asset.posture())
            )
            position += 1
        values = [item[0] for item in ranked]
        lines.append(format_stats(summarise(values)))
        return None, lines

    def cmd_rollback(self, fields):
        extra = set(fields) - {"n"}
        if extra:
            return "SYNTAX", []
        raw = fields.get("n")
        count = 1
        if raw is not None:
            count = decode_int(raw)
            if count is None:
                return "ARG", []
            if range_code(count, 1, 1000) is not None:
                return "RANGE", []
        available = self.journal.size()
        if available == 0:
            return "EMPTY", []
        if count > available:
            return "RANGE", []
        done = self.journal.rollback(self.registry, count)
        return None, ["ROLLBACK undone=%d remaining=%d" % (done, self.journal.size())]

    def dispatch(self, text):
        """Return (err_code, lines, stop) for one protocol line."""
        try:
            command, fields = parse_line(text)
        except LexError as err:
            return err.code, [], False
        if command is None:
            return None, [], False
        if command in ("EXIT", "QUIT"):
            if fields:
                return "SYNTAX", [], False
            return None, [], True
        handled = self.engine.handle(command, fields)
        if handled is not None:
            code, lines = handled
            return code, lines, False
        handler = self.routes.get(command)
        if handler is None:
            return "SYNTAX", [], False
        code, lines = handler(fields)
        return code, lines, False

    def run(self, stream):
        for line in stream:
            text = line.strip()
            if not text:
                continue
            code, lines, stop = self.dispatch(text)
            if code is not None:
                print("ERR " + code)
            else:
                for out in lines:
                    print(out)
            if stop:
                break


def main():
    AnalyzerCli().run(sys.stdin)


if __name__ == "__main__":
    main()
