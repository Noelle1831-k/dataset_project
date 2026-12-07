"""Generate the deterministic dependency-viewer protocol corpus."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(7777)
SPECS = []


def add(case_id, tag, description, text):
    """Register one case body, normalizing its final newline."""
    SPECS.append((case_id, tag, description, text.strip("\n") + "\n"))


def smoke_cases():
    """Basic startup and a compact end-to-end workflow."""
    add("01_smoke_basic", "smoke", "register three nodes and inspect the graph",
        """
REGISTER core module 50
REGISTER util module 0
REGISTER api class 80 deps=core,util
FILTER
IMPACT core depth=1
EXIT
""")
    add("02_smoke_workflow", "smoke", "update, guarded removal and rollback",
        """
REGISTER auth module 40
REGISTER db module 30 deps=auth
REGISTER api class 70 deps=auth,db
UPDATE api complexity=90
REMOVE missing
REMOVE db
FILTER kind=module
ROLLBACK 2
FILTER sort=deps
QUIT
""")


def functional_cases():
    """Command coverage, graph scans, ordering and transaction replay."""
    add("03_func_register", "functional", "dependency registration and canonical IDs",
        """
REGISTER app class 100
REGISTER auth module 20
REGISTER db module 30 deps=auth
REGISTER cache module 10 deps=db,app
FILTER sort=id
EXIT
""")
    add("04_func_update", "functional", "patch kind, complexity and replacement edges",
        """
REGISTER base module 10
REGISTER mid class 20 deps=base
REGISTER top class 30 deps=base
UPDATE mid kind=module complexity=55
UPDATE top deps=base,mid
FILTER sort=complexity
UPDATE base complexity=0
FILTER kind=module sort=id
EXIT
""")
    add("05_func_remove", "functional", "reverse-edge removal policy and recovery",
        """
REGISTER a module 1
REGISTER b class 2 deps=a
REGISTER c module 3 deps=b
REMOVE b
REMOVE a
REMOVE c
REMOVE b
IMPACT a
FILTER
EXIT
""")
    add("06_func_impact", "functional", "bounded reverse transitive impact scans",
        """
REGISTER core module 10
REGISTER lib_a module 20 deps=core
REGISTER lib_b class 30 deps=core
REGISTER app class 40 deps=lib_a,lib_b
REGISTER cli module 50 deps=app
REGISTER tool module 60 deps=core
IMPACT core depth=1
IMPACT core depth=2
IMPACT app depth=3
IMPACT cli depth=0
IMPACT missing
EXIT
""")
    add("07_func_filter", "functional", "inclusive predicates, fanout ordering and top-K",
        """
REGISTER a module 0
REGISTER b class 25 deps=a
REGISTER c module 50 deps=a
REGISTER d class 75 deps=b,c
REGISTER e module 100
FILTER kind=class
FILTER min=25 max=75
FILTER min=26 max=74
FILTER sort=fanout limit=3
FILTER limit=0
EXIT
""")
    add("08_func_sort", "functional", "multi-key descending sorts with ID tie-breaks",
        """
REGISTER alpha module 50
REGISTER bravo module 50 deps=alpha
REGISTER charlie class 50 deps=alpha
REGISTER delta module 50 deps=bravo,charlie
REGISTER echo class 50 deps=alpha
FILTER sort=id
FILTER sort=complexity limit=3
FILTER sort=deps limit=2
FILTER sort=fanout limit=4
EXIT
""")
    add("09_func_rollback", "functional", "multi-step rollback and journal exhaustion",
        """
REGISTER a module 10
REGISTER b module 20 deps=a
UPDATE a complexity=99
REMOVE b
ROLLBACK 2
FILTER
ROLLBACK 1
FILTER
ROLLBACK 1
FILTER
EXIT
""")
    add("10_func_cross", "functional", "dense graph cross-command state transitions",
        """
REGISTER engine module 100
REGISTER parser module 25 deps=engine
REGISTER ast class 40 deps=parser
REGISTER renderer class 60 deps=ast
UPDATE parser complexity=125
UPDATE renderer deps=ast,engine
REMOVE ast
IMPACT engine depth=4
FILTER sort=fanout
ROLLBACK 3
FILTER
EXIT
""")


def boundary_cases():
    """Empty state, exact thresholds, extremes and singleton ties."""
    add("11_edge_empty", "boundary", "empty graph queries and exhausted journal",
        """
FILTER
IMPACT nothing depth=0
ROLLBACK 1
FILTER kind=class min=0 max=0
EXIT
""")
    add("12_edge_thresholds", "boundary", "inclusive bounds at zero, 500 and 1000",
        """
REGISTER z module 0
REGISTER m module 1000
REGISTER q class 500 deps=z,m
FILTER min=0 max=0
FILTER min=1000 max=1000
FILTER min=500 max=500
FILTER min=501 max=1000
IMPACT q depth=0
IMPACT q depth=10
UPDATE z complexity=1000
UPDATE z complexity=1001
FILTER sort=complexity
EXIT
""")
    add("13_edge_extremes", "boundary", "negative, signed, huge and leading-zero numerics",
        """
REGISTER neg module -1
REGISTER plus module +1
REGISTER huge class 999999999999999999999999
REGISTER zero module 000
REGISTER max class 1000 deps=zero
UPDATE max complexity=-0
UPDATE max complexity=001000
UPDATE max complex=10
FILTER min=-1
FILTER max=1001
FILTER min=0 max=1000 limit=00
FILTER min=999 max=1000
EXIT
""")
    add("14_edge_single_ties", "boundary", "singleton scans and equal-key tie ordering",
        """
REGISTER solo class 7
IMPACT solo depth=3
FILTER
UPDATE solo complexity=8
FILTER sort=complexity limit=1
REGISTER twin module 8 deps=solo
FILTER sort=complexity
ROLLBACK 2
FILTER
EXIT
""")


def control_cases():
    """Early termination and mixed recovery/loop control."""
    add("15_cf_early_exits", "control_flow", "EXIT arguments, QUIT and ignored trailing input",
        """
exit
EXIT extra
REGISTER a module 1
QUIT
REGISTER b module 2
""")
    add("16_cf_loop_continue", "control_flow", "blank lines, failures, continue and final break",
        """
REGISTER root module 10

REGISTER leaf class 90 deps=root
IMPACT root depth=1
BADCMD x
FILTER min=10
FILTER max=80
FILTER min=80 max=10
FILTER limit=1 sort=id
EXIT now
FILTER min=90
EXIT
""")


def error_cases():
    """Syntax, argument, type and domain-error recovery."""
    add("17_err_syntax", "error_handling", "bad arity, identifiers, types, options and ranges",
        """
REGISTER
REGISTER bad! module 10
REGISTER good banana 10
REGISTER good module x
REGISTER good module 10 color=red
REGISTER good module 10 deps=-
REGISTER good module 10 deps=good
REGISTER good module 10 deps=-
UPDATE
UPDATE good
UPDATE good complexity=20 kind=module deps=-
UPDATE good complexity=20 complexity=30
UPDATE good complexity=20 color=x
REMOVE
REMOVE good extra
IMPACT
IMPACT good depth=x
IMPACT good depth=11 extra
FILTER junk
FILTER sort=nope
FILTER limit=1001
FILTER min=20 max=10
FILTER kind=Module
ROLLBACK 0
ROLLBACK 1 2
REGISTER final class 7
FILTER
EXIT
""")
    add("18_err_domain", "error_handling", "duplicate, missing-edge, in-use and rollback recovery",
        """
REGISTER base module 10
REGISTER dup module 20
REGISTER dup class 30
REGISTER child module 40 deps=missing
UPDATE absent complexity=1
UPDATE base deps=base
UPDATE base kind=bad
REGISTER child class 40 deps=base
REMOVE base
UPDATE child deps=base,base
UPDATE child deps=dupx
ROLLBACK 1
FILTER
REMOVE child
FILTER
ROLLBACK 2
FILTER
ROLLBACK 5
REGISTER recovered class 55 deps=dup
IMPACT dup depth=2
EXIT
""")


def stress_cases():
    """Large deterministic scale and adversarial mutation churn."""
    lines = []
    existing = []
    for index in range(220):
        ident = "m{:03d}".format(index)
        kind = "class" if index % 7 == 0 else "module"
        complexity = (index * 37 + 11) % 1001
        if index == 0:
            lines.append("REGISTER {} {} {}".format(ident, kind, complexity))
        else:
            count = 1 + (1 if index % 4 == 0 else 0)
            deps = RNG.sample(existing, min(count, len(existing)))
            lines.append("REGISTER {} {} {} deps={}".format(
                ident, kind, complexity, ",".join(deps)))
        existing.append(ident)
    for _ in range(100):
        ident = RNG.choice(existing)
        mode = RNG.randrange(3)
        if mode == 0:
            lines.append("UPDATE {} complexity={}".format(ident, RNG.randrange(1001)))
        elif mode == 1:
            kind = RNG.choice(("module", "class"))
            lines.append("UPDATE {} kind={}".format(ident, kind))
        else:
            pool = [value for value in existing if value != ident]
            count = RNG.randrange(0, 4)
            deps = RNG.sample(pool, min(count, len(pool)))
            text = "-" if not deps else ",".join(deps)
            lines.append("UPDATE {} deps={}".format(ident, text))
    for index in range(180):
        low = RNG.randrange(0, 1001)
        high = RNG.randrange(low, 1001)
        order = RNG.choice(("id", "complexity", "deps", "fanout"))
        limit = RNG.randrange(0, 13)
        if index % 3 == 0:
            kind = RNG.choice(("module", "class"))
            lines.append("FILTER kind={} min={} max={} sort={} limit={}".format(
                kind, low, high, order, limit))
        else:
            lines.append("FILTER min={} max={} sort={} limit={}".format(
                low, high, order, limit))
    for _ in range(40):
        ident = RNG.choice(existing)
        lines.append("IMPACT {} depth={}".format(ident, RNG.randrange(0, 5)))
    for _ in range(20):
        lines.append("ROLLBACK 1")
    lines.append("FILTER sort=fanout limit=5")
    lines.append("EXIT")
    add("19_stress_scale", "stress", "560 deterministic registrations, updates and queries",
        "\n".join(lines))

    churn = []
    seeds = []
    for index in range(10):
        ident = "base_{:02d}".format(index)
        churn.append("REGISTER {} module {} deps=-".format(ident, index * 11))
        seeds.append(ident)
    for round_no in range(25):
        first = "r{:02d}_a".format(round_no)
        second = "r{:02d}_b".format(round_no)
        anchor = RNG.choice(seeds)
        churn.append("REGISTER {} class {} deps={}".format(
            first, RNG.randrange(1001), anchor))
        churn.append("REGISTER {} module {} deps={}".format(
            second, RNG.randrange(1001), first))
        churn.append("UPDATE {} complexity={}".format(first, RNG.randrange(1001)))
        churn.append("IMPACT {} depth={}".format(anchor, RNG.randrange(0, 5)))
        churn.append("UPDATE {} deps={}".format(second, anchor))
        churn.append("FILTER sort={} limit=4".format(
            RNG.choice(("id", "complexity", "deps", "fanout"))))
        if round_no % 3 == 0:
            churn.append("REMOVE " + second)
            churn.append("REMOVE " + first)
            churn.append("ROLLBACK 2")
        elif round_no % 3 == 1:
            churn.append("UPDATE {} kind=module".format(second))
            churn.append("ROLLBACK 1")
        else:
            churn.append("FILTER kind=class limit=6")
    churn.append("FILTER limit=10")
    churn.append("EXIT")
    add("20_stress_churn", "stress", "interleaved create, update, impact, remove and rollback cycles",
        "\n".join(churn))


def build_manifest():
    """Write input files, then emit the schema-2 manifest."""
    CASES.mkdir(parents=True, exist_ok=True)
    records = []
    for case_id, tag, description, text in SPECS:
        in_file = "cases/{}.in".format(case_id)
        (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
        records.append({
            "id": case_id,
            "tag": tag,
            "in_file": in_file,
            "out_file": "cases/{}.out".format(case_id),
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p038_code_dependency_viewer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": records,
    }
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated", len(records), "cases")


def main():
    """Build all six tagged groups in stable manifest order."""
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    build_manifest()


if __name__ == "__main__":
    main()
