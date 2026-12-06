"""Generate deterministic semantic-preservation cases for p184."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
TASK_ID = "p184_office_workload_balancer"
FIXED = []


def add_case(case_id, tag, content, description):
    """Register one input file and its manifest metadata."""
    FIXED.append(
        {
            "id": case_id,
            "tag": tag,
            "content": content,
            "description": description,
        }
    )


def basic_cases():
    """Smoke and functional scenarios covering every command."""
    add_case(
        "01_smoke_basic",
        "smoke",
        """ADD 1 Alice python 480
ADD 2 Bob python 400
TASK 101 Site python 120 3
AUTO 101
LIST ALL
STATS
TOP 2
DONE 101
TOP 2
QUIT
""",
        "Employee setup, automatic assignment, report, completion.",
    )
    add_case(
        "02_smoke_workflow",
        "smoke",
        """ADD 10 Cara design 300
ADD 11 Dan design 600
ADD 12 Eve code 500
TASK 201 Poster design 100 2
TASK 202 API code 200 4
AUTO 201
AUTO 202
SET 202 12
DONE 201
STATS
LIST ACTIVE
UNDO
LIST ACTIVE
TOP 5
""",
        "Cross-command workflow with assignment, completion, and undo.",
    )
    add_case(
        "03_func_add_registry",
        "functional",
        """ADD 1 Alice python 400
ADD 1 Dup python 100
ADD 2 Bob python 200
TOP 1
STATS
ADD 3 Cara java 300
LIST ALL
TOP 5
""",
        "Employee registry, duplicate rejection, and ranking after inserts.",
    )
    add_case(
        "04_func_pending_listing",
        "functional",
        """ADD 2 Bob rust 500
TASK 30 Alpha rust 100 1
TASK 31 Beta rust 200 4
TASK 32 Gamma go 50 2
LIST PENDING
LIST DONE
STATS
TOP 3
""",
        "Pending-task filtering and task-state aggregation.",
    )
    add_case(
        "05_func_auto_ranking",
        "functional",
        """ADD 1 A py 500
ADD 2 B py 500
ADD 3 C py 500
TASK 41 t1 py 200 3
AUTO 41
TASK 42 t2 py 200 3
AUTO 42
TASK 43 t3 py 300 3
AUTO 43
TASK 44 t4 py 150 3
AUTO 44
LIST ACTIVE
TOP 3
STATS
""",
        "AUTO least-load placement with id tie-breaking.",
    )
    add_case(
        "06_func_set_capacity_skill",
        "functional",
        """ADD 1 A py 300
ADD 2 B java 400
TASK 51 p py 200 3
SET 51 2
SET 51 9
SET 51 1
TASK 52 q py 150 3
SET 52 1
AUTO 52
TOP 2
""",
        "Manual assignment honors expertise and remaining capacity.",
    )
    add_case(
        "07_func_done_reload",
        "functional",
        """ADD 1 A py 500
TASK 61 one py 300 3
AUTO 61
TASK 62 two py 200 3
AUTO 62
TASK 63 three py 100 3
AUTO 63
DONE 61
AUTO 63
TOP 1
STATS
DONE 61
""",
        "Completion frees capacity and rejects repeated completion.",
    )
    add_case(
        "08_func_delete_undo",
        "functional",
        """ADD 1 A go 500
TASK 71 x go 100 2
AUTO 71
DELETE 71
LIST ALL
STATS
UNDO
LIST ACTIVE
TOP 2
DELETE 72
""",
        "Deletion changes workload and undo restores the exact task.",
    )
    add_case(
        "09_func_undo_chain",
        "functional",
        """ADD 1 A py 1000
ADD 2 B py 1000
TASK 81 t py 100 3
AUTO 81
DONE 81
UNDO
UNDO
UNDO
UNDO
UNDO
UNDO
STATS
LIST ALL
TOP 2
""",
        "Deep inverse replay from completion back to an empty store.",
    )
    add_case(
        "10_func_top_ties",
        "functional",
        """ADD 5 E5 py 500
ADD 3 E3 py 400
ADD 4 E4 py 500
ADD 1 E1 py 500
TASK 91 a py 100 1
TASK 92 b py 100 1
SET 91 5
SET 92 1
TOP 4
TOP 2
TOP 10
""",
        "Ranking ties use remaining capacity and then ascending id.",
    )


def boundary_cases():
    """Boundary values, empty input, and exact capacity thresholds."""
    add_case(
        "11_edge_empty",
        "boundary",
        "\n   \n\t\nQUIT\n",
        "Blank and whitespace-only lines produce no output.",
    )
    add_case(
        "12_edge_thresholds",
        "boundary",
        """ADD 1 A py 100
TASK 11 one py 99 1
SET 11 1
TASK 12 two py 1 5
AUTO 12
TASK 13 three py 1 1
AUTO 13
SET 13 1
DONE 11
AUTO 13
TOP 1
STATS
""",
        "Capacity equality is allowed while one minute over is rejected.",
    )
    add_case(
        "13_edge_zero_neg_extremes",
        "boundary",
        """ADD 0 Zero py 10
TASK 0 z py 0 0
ADD -1 Neg py 10
ADD 1 Z py 0
ADD 1000001 Big py 10
ADD 1 Z py 1
TASK 1 z py 1 1
AUTO 1
TOP 100000
STATS
""",
        "Zero, negative, and oversized integers fail without state damage.",
    )
    add_case(
        "14_edge_single_and_ties",
        "boundary",
        """ADD 1 Solo py 10
TASK 1 t py 5 3
AUTO 1
TOP 1
SET 1 1
SET 1 2
TASK 2 t py 5 3
AUTO 2
TOP 2
STATS
""",
        "Single employee full-capacity boundary and an unchanged SET.",
    )
    add_case(
        "15_edge_ordering",
        "boundary",
        """ADD 9 I py 300
ADD 2 B py 300
ADD 5 E py 300
TASK 90 late py 40 2
TASK 10 early py 30 1
TASK 50 mid py 20 5
LIST ALL
TOP 3
DELETE 10
LIST ALL
UNDO
LIST ALL
""",
        "Out-of-order ids are normalized in LIST and ranking output.",
    )


def control_cases():
    """Guard clauses, early exits, and alternating state transitions."""
    add_case(
        "16_cf_early_exits",
        "control_flow",
        """ADD
TASK 1 t py 10
ADD 1 A py 100
BOGUS 1
SET 1
STATS extra
TOP
LIST
QUIT
ADD 9 X py 1
TASK 9 x py 1 1
""",
        "Malformed commands exit their dispatch path before mutation.",
    )
    add_case(
        "17_cf_loop_continue_break",
        "control_flow",
        """ADD 1 A py 100
ADD 2 B py 100
TASK 1 a py 60 1
TASK 2 b py 60 2
AUTO 1
AUTO 2
DONE 1
AUTO 3
TASK 3 c py 40 3
AUTO 3
TOP 10
STATS
LIST ALL
""",
        "Early task misses and state guards are interleaved with successful work.",
    )
    add_case(
        "18_cf_alternation",
        "control_flow",
        """ADD 1 A py 300
ADD 2 B py 300
TASK 1 t py 100 1
AUTO 1
SET 1 2
DONE 1
UNDO
UNDO
AUTO 1
TOP 2
LIST ACTIVE
STATS
""",
        "Alternating assignment, completion, and rollback paths.",
    )


def error_cases():
    """Syntax, range, domain, and recovery sequences."""
    add_case(
        "19_err_syntax_args",
        "error_handling",
        """TASK 1 t py 10 4
ADD 1 A py 50
TASK 2 t2 py 10 6
TASK 3 t3 py 0 1
TASK 4 t4 py 10 1 extra
LIST BAD
LIST
TOP
TOP 0
TOP 100001
STATS extra
TOP 2
STATS
""",
        "Every malformed shape returns a code and later valid work proceeds.",
    )
    add_case(
        "20_err_domain_recovery",
        "error_handling",
        """ADD 1 A py 100
ADD 1 B py 100
TASK 1 t py 60 1
SET 1 9
SET 2 1
AUTO 2
TASK 2 u java 10 1
AUTO 2
ADD 2 B java 100
AUTO 2
SET 1 2
DONE 1
DONE 2
DONE 2
DELETE 99
ADD 3 C py 50
TASK 3 v py 10 1
AUTO 3
STATS
TOP 3
""",
        "Missing ids, skill mismatch, duplicates, and bad states recover.",
    )


def build_stress_scale():
    """Large deterministic batch with hundreds of state transitions."""
    lines = []
    skills = ["py", "java", "go", "rust"]
    for emp_id in range(1, 41):
        skill = skills[(emp_id - 1) % 4]
        lines.append("ADD {} E{} {} 100000".format(emp_id, emp_id, skill))
    for offset in range(1, 201):
        task_id = 1000 + offset
        skill = skills[(offset - 1) % 4]
        effort = 20 + (offset % 7) * 5
        priority = 1 + offset % 5
        lines.append(
            "TASK {} P{} {} {} {}".format(task_id, offset, skill, effort, priority)
        )
    for offset in range(1, 201):
        lines.append("AUTO {}".format(1000 + offset))
    for offset in range(4, 201, 4):
        lines.append("DONE {}".format(1000 + offset))
    for offset in range(1, 51):
        lines.append("DELETE {}".format(1000 + offset))
    for step in range(30):
        task_id = 1101 + step
        emp_id = 1 + (step % 40)
        lines.append("SET {} {}".format(task_id, emp_id))
    lines.extend(["LIST ACTIVE", "TOP 20", "STATS"])
    for _ in range(10):
        lines.append("UNDO")
    lines.extend(["LIST ALL", "TOP 5", "STATS"])
    return "\n".join(lines) + "\n"


def build_adversarial_churn():
    """Interleaved CRUD, undo, and queries generated with fixed randomness."""
    rng = random.Random(2026)
    lines = []
    skills = ["py", "js", "cpp", "c"]
    for emp_id in range(1, 25):
        lines.append(
            "ADD {} W{} {} {}".format(
                emp_id, emp_id, skills[emp_id % 4], 200 + emp_id * 15
            )
        )
    for task_id in range(1, 131):
        lines.append(
            "TASK {} J{} {} {} {}".format(
                task_id,
                task_id,
                skills[(task_id * 3) % 4],
                5 + (task_id % 9) * 7,
                1 + task_id % 5,
            )
        )
    for _ in range(580):
        choice = rng.randrange(10)
        task_id = rng.randint(1, 160)
        emp_id = rng.randint(1, 30)
        if choice == 0:
            lines.append("AUTO {}".format(task_id))
        elif choice == 1:
            lines.append("SET {} {}".format(task_id, emp_id))
        elif choice == 2:
            lines.append("DONE {}".format(task_id))
        elif choice == 3:
            lines.append("DELETE {}".format(task_id))
        elif choice == 4:
            lines.append("UNDO")
        elif choice == 5:
            lines.append("LIST {}".format(rng.choice(["ALL", "ACTIVE", "PENDING", "DONE"])))
        elif choice == 6:
            lines.append("TOP {}".format(rng.randint(1, 30)))
        elif choice == 7:
            lines.append("STATS")
        elif choice == 8:
            fresh = 500 + rng.randint(1, 20)
            lines.append(
                "TASK {} N{} {} {} {}".format(
                    fresh,
                    fresh,
                    skills[fresh % 4],
                    5 + fresh % 30,
                    1 + fresh % 5,
                )
            )
        else:
            lines.append("SET {} {}".format(rng.randint(1, 160), emp_id))
    lines.extend(["STATS", "TOP 10", "LIST DONE", "UNDO", "STATS"])
    return "\n".join(lines) + "\n"


def build_generated_cases():
    """Append the two stress cases and enforce the command budget."""
    scale = build_stress_scale()
    churn = build_adversarial_churn()
    scale_count = len([line for line in scale.splitlines() if line.strip()])
    churn_count = len([line for line in churn.splitlines() if line.strip()])
    assert 500 <= scale_count <= 800, scale_count
    assert 500 <= churn_count <= 800, churn_count
    add_case(
        "21_stress_scale",
        "stress",
        scale,
        "Large sequential batch of {} commands.".format(scale_count),
    )
    add_case(
        "22_stress_adversarial_churn",
        "stress",
        churn,
        "Interleaved churn of {} commands.".format(churn_count),
    )


def write_all():
    """Write every .in file and the complete manifest."""
    basic_cases()
    boundary_cases()
    control_cases()
    error_cases()
    build_generated_cases()
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest_cases = []
    for item in FIXED:
        filename = item["id"] + ".in"
        path = os.path.join(CASES_DIR, filename)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(item["content"])
        manifest_cases.append(
            {
                "id": item["id"],
                "tag": item["tag"],
                "in_file": "cases/" + filename,
                "out_file": "cases/" + item["id"] + ".out",
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": item["description"],
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    manifest_path = os.path.join(BASE, "manifest.json")
    with open(manifest_path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated {} cases".format(len(manifest_cases)))


if __name__ == "__main__":
    write_all()
