"""Deterministic SecurePort case generator (seed 7777)."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
PROTOS = ("TCP", "UDP")
TIERS = ("TRUSTED", "GUEST", "UNKNOWN")


def reg(ident, port, proto, peer, tier, risk):
    return "REGISTER %s %d %s %s %s %d" % (ident, port, proto, peer, tier, risk)


def build_cases():
    """Return the complete 20-case specification."""
    specs = []
    specs.append(("01_smoke_basic", "smoke", "Basic registration, policy report and ranking.",
                  [reg("edge-gw", 443, "TCP", "10.0.0.8", "TRUSTED", 420),
                   reg("admin-ssh", 22, "TCP", "bastion", "GUEST", 760),
                   "REPORT", "LEADERBOARD 2", "EXIT"]))
    specs.append(("02_smoke_workflow", "smoke", "Create, update, remove and multi-step rollback.",
                  [reg("dns", 53, "UDP", "resolver", "TRUSTED", 100),
                   reg("db", 5432, "TCP", "app01", "TRUSTED", 500),
                   "UPDATE db tier GUEST", "REMOVE dns", "FILTER status = removed",
                   "REPORT", "ROLLBACK 2", "REPORT", "EXIT"]))
    specs.append(("03_func_lifecycle", "functional", "Duplicate rejection followed by filtered reads.",
                  [reg("alpha", 8080, "TCP", "host-a", "TRUSTED", 120),
                   reg("beta", 8443, "UDP", "host-b", "GUEST", 640),
                   reg("alpha", 80, "UDP", "host-c", "UNKNOWN", 900),
                   "FILTER proto = tcp", "FILTER tier = guest", "LEADERBOARD 3", "EXIT"]))
    specs.append(("04_func_update", "functional", "Update each mutable field and read it back.",
                  [reg("svc", 80, "TCP", "origin", "TRUSTED", 50),
                   "UPDATE svc port 8443", "UPDATE svc proto UDP",
                   "UPDATE svc peer edge-node", "UPDATE svc tier UNKNOWN",
                   "UPDATE svc risk 999", "FILTER status = active", "REPORT", "EXIT"]))
    specs.append(("05_func_remove", "functional", "Soft removal and one-level undo restore records.",
                  [reg("one", 1001, "TCP", "n1", "TRUSTED", 10),
                   reg("two", 1002, "TCP", "n2", "GUEST", 20),
                   "REMOVE one", "REMOVE two", "FILTER status = removed",
                   "REMOVE one", "ROLLBACK 1", "FILTER status = active", "EXIT"]))
    specs.append(("06_func_filter", "functional", "Every comparison operator over numeric fields.",
                  [reg("p1", 1, "TCP", "peer1", "TRUSTED", 10),
                   reg("p2", 100, "UDP", "peer2", "GUEST", 700),
                   reg("p3", 65535, "TCP", "peer3", "UNKNOWN", 1000),
                   "FILTER port >= 100", "FILTER port <= 100", "FILTER port > 1",
                   "FILTER port < 100", "FILTER risk = 700", "FILTER risk >= 700", "EXIT"]))
    specs.append(("07_func_leaderboard", "functional", "Risk ranking with port and id tie-breaks.",
                  [reg("zulu", 9000, "TCP", "peer", "GUEST", 600),
                   reg("alpha", 9000, "TCP", "peer", "GUEST", 600),
                   reg("mike", 80, "TCP", "peer", "GUEST", 600),
                   reg("bravo", 1, "UDP", "peer", "TRUSTED", 100),
                   "LEADERBOARD 3", "LEADERBOARD 0", "EXIT"]))
    specs.append(("08_func_report", "functional", "Integer mean, lower median and p90 rollup.",
                  [reg("r0", 10, "TCP", "p", "TRUSTED", 0),
                   reg("r1", 20, "TCP", "p", "TRUSTED", 100),
                   reg("r2", 30, "TCP", "p", "GUEST", 500),
                   reg("r3", 40, "TCP", "p", "GUEST", 700),
                   reg("r4", 50, "TCP", "p", "UNKNOWN", 700),
                   reg("r5", 60, "TCP", "p", "UNKNOWN", 1000), "REPORT", "EXIT"]))
    specs.append(("09_func_rollback_chain", "functional", "Three mutations replayed backwards in one call.",
                  [reg("a", 1, "TCP", "p", "TRUSTED", 1),
                   reg("b", 2, "TCP", "p", "TRUSTED", 2),
                   "UPDATE a risk 300", "REMOVE b", "ROLLBACK 3",
                   "FILTER status = active", "REPORT", "EXIT"]))
    specs.append(("10_func_tokens", "functional", "Case folding of commands and enum tokens.",
                  [reg("mixed", 53, "udp", "NameService", "guest", 699),
                   "filter PROTO = tcp", "filter tier = GUEST",
                   "leaderboard 1", "report", "quit"]))
    specs.append(("11_edge_empty", "boundary", "Empty registry queries and rollback exhaustion.",
                  ["REPORT", "LEADERBOARD", "LEADERBOARD 0", "FILTER port >= 0",
                   "ROLLBACK", "ROLLBACK 2", "EXIT"]))
    specs.append(("12_edge_thresholds", "boundary", "Exact 699/700/701 policy boundary sweeps.",
                  [reg("low", 1, "TCP", "p", "TRUSTED", 699),
                   reg("hit", 2, "TCP", "p", "GUEST", 700),
                   reg("high", 3, "TCP", "p", "UNKNOWN", 701),
                   "FILTER risk < 700", "FILTER risk <= 700", "FILTER risk >= 700",
                   "FILTER risk > 700", "FILTER risk = 700", "REPORT", "LEADERBOARD 2", "EXIT"]))
    specs.append(("13_edge_extremes", "boundary", "Minimum and maximum ports and scores.",
                  [reg("zero", 0, "TCP", "p", "TRUSTED", 0),
                   reg("max", 65535, "UDP", "p", "UNKNOWN", 1000),
                   "UPDATE zero port 65535", "UPDATE max risk 0",
                   "FILTER port >= 65535", "FILTER risk <= 0", "REPORT", "EXIT"]))
    specs.append(("14_edge_single_ties", "boundary", "Single record and identical-key ranking ties.",
                  [reg("solo", 443, "TCP", "p", "TRUSTED", 500), "REPORT",
                   "LEADERBOARD 1", reg("tie-b", 443, "TCP", "p", "TRUSTED", 500),
                   reg("tie-a", 443, "TCP", "p", "TRUSTED", 500), "LEADERBOARD 2", "EXIT"]))
    specs.append(("15_cf_early_exits", "control_flow", "EXIT short-circuits all trailing commands.",
                  [reg("live", 80, "TCP", "p", "TRUSTED", 400), "REPORT", "EXIT",
                   reg("ghost", 81, "TCP", "p", "GUEST", 800), "REPORT", "QUIT"]))
    specs.append(("16_cf_loop_alternation", "control_flow", "Blank lines, alternating guards and QUIT.",
                  ["", reg("loop", 7000, "TCP", "p", "TRUSTED", 200), "",
                   "FILTER tier = TRUSTED", "UPDATE loop risk 701", "",
                   "FILTER risk >= 700", "UPDATE loop tier GUEST",
                   "ROLLBACK 1", "FILTER tier = TRUSTED", "REPORT", "quit"]))
    specs.append(("17_err_syntax_args", "error_handling", "Bad arity, types, enums and operators recover.",
                  ["REGISTER onlyid", reg("bad1", 99999, "TCP", "p", "GUEST", 5),
                   reg("bad2", -1, "TCP", "p", "GUEST", 5), reg("bad3", 80, "SCTP", "p", "GUEST", 5),
                   reg("bad4", 80, "TCP", "p", "VIP", 5), reg("bad5", 80, "TCP", "p", "GUEST", 1001),
                   "UPDATE missing risk 1", "UPDATE missing field value",
                   "FILTER bogus = 1", "FILTER risk ?? 1", "LEADERBOARD 1 2", "REPORT extra",
                   reg("good", 80, "TCP", "p", "GUEST", 5), reg("good", 80, "TCP", "p", "GUEST", 5),
                   "REPORT", "EXIT"]))
    specs.append(("18_err_domain_recovery", "error_handling", "Missing ids and empty undo recover to valid state.",
                  ["REMOVE ghost", "UPDATE ghost risk 1", "ROLLBACK", "ROLLBACK 5",
                   "FILTER status = removed",
                   reg("alpha", 443, "TCP", "p", "TRUSTED", 100),
                   "UPDATE alpha tier BAD", "UPDATE alpha risk 900",
                   "FILTER risk >= 700", "REMOVE alpha", "ROLLBACK 2",
                   "REPORT", "ROLLBACK 99", reg("beta", 53, "UDP", "p", "GUEST", 300),
                   "REPORT", "EXIT"]))
    specs.append(("19_stress_scale", "stress", "560 deterministic commands over a large registry.",
                  stress_lines()))
    specs.append(("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/undo/query churn.",
                  churn_lines()))
    return specs


def stress_lines():
    """Build a 500+ command scale workload from the fixed RNG."""
    lines = []
    for index in range(400):
        ident = "S%04d" % index
        lines.append(reg(ident, RNG.randrange(0, 65536), RNG.choice(PROTOS),
                         "peer%d" % RNG.randrange(20), RNG.choice(TIERS),
                         RNG.randrange(0, 1001)))
    for index in range(0, 400, 4):
        lines.append("UPDATE S%04d risk %d" % (index, RNG.randrange(0, 1001)))
    for index in range(0, 400, 20):
        lines.append("REMOVE S%04d" % index)
    for _ in range(5):
        lines.append("FILTER risk >= %d" % RNG.randrange(0, 1001))
    for _ in range(10):
        lines.append("ROLLBACK 1")
        lines.append("LEADERBOARD 5")
        lines.append("REPORT")
    lines.append("EXIT")
    return lines


def churn_lines():
    """Build an interleaved 500-command adversarial churn workload."""
    lines = []
    for index in range(80):
        ident = "C%03d" % index
        lines.append(reg(ident, RNG.randrange(0, 65536), RNG.choice(PROTOS),
                         "node%d" % RNG.randrange(10), RNG.choice(TIERS),
                         RNG.randrange(0, 1001)))
        lines.append("UPDATE %s risk %d" % (ident, RNG.randrange(0, 1001)))
        lines.append("REMOVE %s" % ident)
        lines.append("ROLLBACK 1")
        lines.append("FILTER risk >= %d" % RNG.choice((0, 300, 700, 999)))
        lines.append("LEADERBOARD 2")
        if index % 8 == 0:
            lines.append("REPORT")
    lines.append("EXIT")
    return lines


def main():
    """Write all input files and the smoke-runner manifest."""
    CASES.mkdir(parents=True, exist_ok=True)
    cases = []
    for ident, tag, description, lines in build_cases():
        name = ident + ".in"
        (CASES / name).write_text("\n".join(lines) + "\n", encoding="utf-8")
        cases.append({
            "id": ident, "tag": tag, "in_file": "cases/" + name,
            "out_file": "cases/" + ident + ".out",
            "expected_exit_code": 0, "timeout_ms": 2000,
            "description": description,
        })
    manifest = {"schema_version": "2.0", "task_id": "p105_secureport",
                "default_timeout_ms": 2000, "float_tol": None, "cases": cases}
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated", len(cases), "cases")


if __name__ == "__main__":
    main()
