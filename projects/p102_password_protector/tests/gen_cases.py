"""Generate deterministic semantic-preservation cases for the vault CLI."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
TASK_ID = "p102_password_protector"
RNG = random.Random(2026)


def add(ident, service, user, password):
    return f"ADD {ident} {service} {user} {password}"


def random_password(rng):
    alphabet = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*_-"
    length = rng.randint(5, 24)
    return "".join(alphabet[rng.randrange(len(alphabet))] for _ in range(length))


def stress_scale():
    rng = random.Random(2026)
    services = ["mail", "bank", "shop", "social", "work", "cloud", "game"]
    lines = []
    for ident in range(1, 261):
        secret = "Shared#2026" if ident % 11 == 0 else random_password(rng)
        lines.append(add(ident, services[ident % len(services)], f"user{ident}", secret))
    for _ in range(140):
        ident = 1 + rng.randrange(260)
        lines.append(f"UPDATE {ident} password {random_password(rng)}")
    for _ in range(80):
        ident = 1 + rng.randrange(260)
        lines.append(f"DEL {ident}")
    for _ in range(30):
        lines.append(f"LIST {rng.randrange(0, 101)} {services[rng.randrange(len(services))]}")
    for _ in range(15):
        lines.append(f"RANK {rng.randrange(1, 30)}")
    for _ in range(10):
        lines.append("STATS")
    for _ in range(25):
        lines.append(f"UNDO {rng.randrange(1, 6)}")
    return "\n".join(lines[:560])


def stress_churn():
    rng = random.Random(2026)
    lines = []
    counter = 1000
    for _ in range(100):
        counter += 1
        lines.append(add(counter, "vault", f"owner{counter}", random_password(rng)))
    for _ in range(620):
        action = rng.randrange(8)
        target = rng.randrange(1001, counter + 1)
        if action == 0:
            counter += 1
            lines.append(add(counter, "sync", f"owner{counter}", random_password(rng)))
        elif action == 1:
            lines.append(f"UPDATE {target} password {random_password(rng)}")
        elif action == 2:
            lines.append(f"DEL {target}")
        elif action == 3:
            lines.append(f"UNDO {rng.randrange(1, 4)}")
        elif action == 4:
            lines.append(f"LIST {rng.randrange(0, 101)}")
        elif action == 5:
            lines.append(f"RANK {rng.randrange(1, 16)}")
        elif action == 6:
            lines.append("STATS")
        else:
            lines.append(f"SHOW {target}")
    return "\n".join(lines)


CASES = [
    ("01_smoke_basic", "smoke", "ADD 1 mail alice P@ssw0rd123\n"
     "ADD 2 bank bob password\nSHOW 1\nSHOW 2\nLIST\nSTATS\n", "Basic create, lookup, list, and stats."),
    ("02_smoke_workflow", "smoke", "ADD 10 shop carol Xk9!mQ2#zLp\n"
     "ADD 20 mail dave qwerty\nUPDATE 20 password N3w!Passw0rd\n"
     "LIST 50\nSHOW 20\nRANK 2\nSTATS\nUNDO\nSTATS\n", "Multi-command vault workflow with undo."),
    ("03_func_add_show", "functional", "ADD 1 mail alice P@ssw0rd123\n"
     "ADD 2 bank bob password\nADD 3 social carol correcthorse\n"
     "SHOW 1\nSHOW 2\nSHOW 3\nLIST\nSTATS\n", "Create varied accounts and inspect each."),
    ("04_func_update_fields", "functional", "ADD 7 shop alice Abc123!x\n"
     "UPDATE 7 user alicia\nSHOW 7\nUPDATE 7 service store\nSHOW 7\n"
     "UPDATE 7 password password\nSHOW 7\nSTATS\n", "Update every mutable field and rescore."),
    ("05_func_delete", "functional", "ADD 1 mail alice P@ssw0rd123\n"
     "ADD 2 bank bob password\nDEL 2\nSHOW 2\nLIST\nDEL 1\nUNDO\n"
     "SHOW 1\nUNDO\nSHOW 1\n", "Delete, lookup failure, and restoration."),
    ("06_func_list_filters", "functional", "ADD 4 mail alice P@ssw0rd123\n"
     "ADD 2 mail bob password\nADD 9 bank carol abcdefgh\n"
     "ADD 6 mailstore dave Xy9!Longer#Key\nLIST 50 mail\nLIST 50\n"
     "LIST 0 mail\nLIST 100\n", "List ordering, score filtering, and prefixes."),
    ("07_func_rank_ties", "functional", "ADD 5 alpha u1 Qw3!rTy\n"
     "ADD 2 beta u2 Qw3!rTy\nADD 8 gamma u3 Zx9!Rank#88\n"
     "RANK 10\nRANK 2\nSTATS\n", "Ranking with descending score and id tie-break."),
    ("08_func_stats", "functional", "ADD 1 a u1 password\nADD 2 b u2 P@ssw0rd123\n"
     "ADD 3 c u3 abcdefgh\nADD 4 d u4 Zx9!Rank#88\nSTATS\n"
     "DEL 1\nSTATS\n", "Aggregate mean, median, extremes, reuse, uniqueness."),
    ("09_func_undo", "functional", "ADD 1 mail alice P@ssw0rd123\n"
     "ADD 2 bank bob password\nUPDATE 2 password N3w!Passw0rd\nDEL 2\n"
     "STATS\nUNDO 3\nSTATS\nUNDO\nUNDO\nSTATS\nUNDO\n", "Batch undo replay and empty-history error."),
    ("10_func_cross_state", "functional", "ADD 1 mail alice password\n"
     "ADD 2 bank bob P@ssw0rd123\nADD 3 mail carol password\n"
     "UPDATE 1 password Xk9!mQ2#zLp\nDEL 2\nLIST\nRANK 3\nSTATS\n"
     "UNDO 2\nLIST 0 mail\nSTATS\n", "Cross-command state after mixed mutations and rollback."),
    ("11_edge_empty", "boundary", "\n   \n\t\n", "Empty and whitespace-only stdin."),
    ("12_edge_thresholds", "boundary", "ADD 1 a u password\n"
     "ADD 2 b u P@ssw0rd123\nLIST 49\nLIST 50\nLIST 48\nLIST 100\nSTATS\n",
     "Exact score threshold inclusion and weak cutoff."),
    ("13_edge_zero_neg_extremes", "boundary", "SHOW 0\nADD -1 svc user pass\n"
     "ADD 1000001 svc user pass\nADD 1000000 a b a\nSHOW 1000000\n"
     "ADD 1000000 c d e\nUPDATE 1000000 user\nUPDATE 1000000 password\n"
     "DEL 999999\nUNDO 1000001\nUNDO 0\n",
     "Zero, negative, and maximum id boundaries."),
    ("14_edge_single_and_ties", "boundary", "ADD 42 only me a\nSTATS\n"
     "RANK 1\nRANK 999\nSHOW 42\nDEL 42\nSTATS\nLIST\nUNDO\nSHOW 42\n",
     "Single-account ranking, statistics, and rollback."),
    ("15_cf_early_exits", "control_flow", "ADD 1 a u secret\nQUIT\n"
     "ADD 2 b u secret\nSTATS\n", "QUIT terminates before later commands."),
    ("16_cf_loop_continue_break", "control_flow", "ADD 1 mail alice P@ssw0rd123\n"
     "LIST 100\nADD 2 bank bob password\nLIST 70\nADD 1 dup d p\n"
     "LIST 0 mail\nUNDO\nLIST 0 mail\nSTATS extra\nSTATS\nDEL 2\n"
     "LIST 0 b\nUNDO\nLIST 0 b\n", "Filtered scans, skipped rows, and guard recovery."),
    ("17_err_syntax_args", "error_handling", "ADD\nADD 1 a u\nADD x a u p\n"
     "ADD 1 a u p extra\nUPDATE\nUPDATE 1\nUPDATE 1 nope val\n"
     "UPDATE 99 password x\nDEL\nDEL 0\nSHOW\nSHOW abc\nLIST 1 2 3\n"
     "LIST 101\nRANK\nRANK 0\nSTATS 1\nUNDO 0\nUNDO extra\nBOGUS\n",
     "Syntax and argument failures across every command."),
    ("18_err_domain_recovery", "error_handling", "ADD 1 mail alice password\n"
     "ADD 1 dup d p\nADD 2 bank bob Strange1!\nUPDATE 1 email x\n"
     "UPDATE 99 password y\nDEL 99\nUNDO\nSTATS\nUNDO\n"
     "ADD 1 mail alice P@ssw0rd123\nLIST\nSTATS\n",
     "Domain errors followed by valid recovery mutations."),
    ("19_stress_scale", "stress", stress_scale(), "560-command deterministic vault workload."),
    ("20_stress_adversarial_churn", "stress", stress_churn(),
     "720-command churn of add, update, delete, undo, and queries."),
]


def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case_id, tag, content, description in CASES:
        text = content if content.endswith("\n") else content + "\n"
        path = CASES_DIR / f"{case_id}.in"
        path.write_text(text, encoding="utf-8")
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": f"cases/{case_id}.in",
            "out_file": f"cases/{case_id}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(manifest_cases)} cases")


if __name__ == "__main__":
    main()
