#!/usr/bin/env python3
"""Generate the deterministic 20-case protocol corpus (seed 7777)."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
CASE_ROWS = []


def add(case_id, tag, description, lines):
    """Register one case and persist its input file."""
    text = "\n".join(lines) + "\n"
    path = CASES / ("%s.in" % case_id)
    path.write_text(text, encoding="utf-8")
    CASE_ROWS.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/%s.in" % case_id,
            "out_file": "cases/%s.out" % case_id,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def rgb():
    """Deterministic packed RGB literal."""
    return "%06X" % RNG.randrange(0, 0x1000000)


def scale_case():
    """600+ command mixed lifecycle workload over a finite image pool."""
    lines = []
    images = []
    for index in range(40):
        image_id = "img%02d" % index
        width = RNG.choice([8, 10, 12, 16, 20])
        height = RNG.choice([8, 10, 12, 16, 20])
        images.append([image_id, width, height, 0])
        lines.append("CREATE id=%s w=%d h=%d bg=%s" % (image_id, width, height, rgb()))
    for step in range(560):
        image = images[RNG.randrange(len(images))]
        image_id, width, height, revision = image
        pick = RNG.randrange(100)
        if pick < 40:
            w = RNG.randint(1, max(1, width // 2))
            h = RNG.randint(1, max(1, height // 2))
            x = RNG.randint(0, width - w)
            y = RNG.randint(0, height - h)
            lines.append("ERASE id=%s x=%d y=%d w=%d h=%d" % (image_id, x, y, w, h))
            image[3] += 1
        elif pick < 57:
            w = RNG.randint(1, max(1, width // 2))
            h = RNG.randint(1, max(1, height // 2))
            x = RNG.randint(0, width - w)
            y = RNG.randint(0, height - h)
            lines.append("RESTORE id=%s x=%d y=%d w=%d h=%d" % (image_id, x, y, w, h))
            image[3] += 1
        elif pick < 65:
            lines.append("REPLACE id=%s bg=%s" % (image_id, rgb()))
            image[3] += 1
        elif pick < 78:
            if revision > 0:
                steps = RNG.randint(1, revision)
                lines.append("ROLLBACK id=%s steps=%d" % (image_id, steps))
                image[3] -= steps
            else:
                lines.append("INSPECT id=%s" % image_id)
        elif pick < 92:
            lines.append("INSPECT id=%s" % image_id)
        else:
            state = RNG.choice(["all", "untouched", "editing", "ready"])
            metric = RNG.choice(["coverage", "erased", "id"])
            lines.append(
                "LEADERBOARD state=%s metric=%s top=%d" % (state, metric, RNG.randint(1, 8))
            )
    lines.append("LEADERBOARD metric=coverage top=6")
    lines.append("EXIT")
    return lines


def churn_case():
    """Adversarial create/edit/undo/query cycles with deliberate failures."""
    lines = []
    for round_no in range(28):
        image_id = "churn%02d" % round_no
        width = 9 + round_no % 7
        height = 7 + round_no % 5
        lines.append("CREATE id=%s w=%d h=%d bg=%s" % (image_id, width, height, rgb()))
        lines.append("ERASE id=%s x=0 y=0 w=%d h=2" % (image_id, width // 2))
        lines.append("RESTORE id=%s x=1 y=1 w=%d h=1" % (image_id, width // 3))
        if round_no % 3 == 0:
            lines.append("ERASE id=%s x=0 y=0 w=1 h=1" % image_id)
        else:
            lines.append("ERASE id=%s x=0 y=0 w=3 h=3" % image_id)
        lines.append("ROLLBACK id=%s steps=1" % image_id)
        lines.append("ROLLBACK id=%s steps=2" % image_id)
        lines.append("REPLACE id=%s bg=%s" % (image_id, rgb()))
        lines.append("INSPECT id=%s" % image_id)
        if round_no % 4 == 0:
            lines.append("ROLLBACK id=%s steps=99" % image_id)
        lines.append("LEADERBOARD state=editing metric=erased top=5")
    lines.append("CREATE id=churn00 w=3 h=3 bg=000000")
    lines.append("EXIT")
    return lines


def build_cases():
    """Define every semantic, boundary, control, error, and stress fixture."""
    add(
        "01_smoke_basic", "smoke",
        "Create, erase, inspect, and default leaderboard.",
        [
            "CREATE id=portrait w=6 h=4 bg=102030",
            "ERASE id=portrait x=0 y=0 w=3 h=2",
            "INSPECT id=portrait",
            "LEADERBOARD",
            "EXIT",
        ],
    )
    add(
        "02_smoke_workflow", "smoke",
        "Two-image edit flow with threshold replacement.",
        [
            "CREATE id=sky w=8 h=6 bg=336699",
            "CREATE id=tree w=5 h=5 bg=FFFFFF",
            "ERASE id=sky x=0 y=0 w=4 h=3",
            "RESTORE id=tree x=1 y=1 w=2 h=2",
            "REPLACE id=sky bg=FFCC00",
            "INSPECT id=sky",
            "LEADERBOARD metric=id top=4 state=all",
            "QUIT",
        ],
    )
    add(
        "03_func_create_inspect", "functional",
        "Creation limits, packed colours, and complete inspection output.",
        [
            "CREATE id=alpha w=2 h=2 bg=000000",
            "CREATE id=beta w=3 h=7 bg=FFFFFF",
            "INSPECT id=alpha",
            "INSPECT id=beta",
            "LEADERBOARD metric=id top=2",
            "EXIT",
        ],
    )
    add(
        "04_func_erase_restore", "functional",
        "Disjoint and overlapping rectangle bookkeeping.",
        [
            "CREATE id=mask w=10 h=8 bg=123456",
            "ERASE id=mask x=0 y=0 w=4 h=3",
            "ERASE id=mask x=2 y=1 w=4 h=3",
            "ERASE id=mask x=8 y=5 w=2 h=3",
            "RESTORE id=mask x=1 y=0 w=2 h=2",
            "INSPECT id=mask",
            "EXIT",
        ],
    )
    add(
        "05_func_partial_rects", "functional",
        "Many narrow strips and one-cell edits exercise mask indexing.",
        [
            "CREATE id=stripes w=9 h=6 bg=ABCDEF",
            "ERASE id=stripes x=0 y=0 w=9 h=1",
            "ERASE id=stripes x=0 y=2 w=1 h=4",
            "ERASE id=stripes x=4 y=1 w=1 h=1",
            "RESTORE id=stripes x=2 y=0 w=3 h=1",
            "ERASE id=stripes x=8 y=4 w=1 h=2",
            "INSPECT id=stripes",
            "LEADERBOARD metric=coverage top=1",
            "EXIT",
        ],
    )
    add(
        "06_func_replace_policy", "functional",
        "Replacement at the exact 2500 bp threshold plus later mutation.",
        [
            "CREATE id=canvas w=8 h=5 bg=000000",
            "CREATE id=small w=5 h=5 bg=111111",
            "ERASE id=canvas x=0 y=0 w=4 h=2",
            "REPLACE id=canvas bg=00FF00",
            "ERASE id=small x=0 y=0 w=2 h=2",
            "REPLACE id=small bg=FFFFFF",
            "RESTORE id=canvas x=0 y=0 w=1 h=1",
            "REPLACE id=canvas bg=0000FF",
            "INSPECT id=canvas",
            "INSPECT id=small",
            "EXIT",
        ],
    )
    add(
        "07_func_rollback_chain", "functional",
        "Nested rollback suffixes with colour and rectangle replay.",
        [
            "CREATE id=layers w=6 h=5 bg=010203",
            "ERASE id=layers x=0 y=0 w=5 h=4",
            "REPLACE id=layers bg=445566",
            "RESTORE id=layers x=1 y=1 w=3 h=2",
            "ERASE id=layers x=5 y=0 w=1 h=5",
            "ROLLBACK id=layers steps=1",
            "INSPECT id=layers",
            "ROLLBACK id=layers steps=3",
            "INSPECT id=layers",
            "ROLLBACK id=layers steps=1",
            "INSPECT id=layers",
            "EXIT",
        ],
    )
    add(
        "08_func_coverage_ties", "functional",
        "Equal coverage broken by erased count then identifier.",
        [
            "CREATE id=aa w=4 h=4 bg=000000",
            "CREATE id=bb w=2 h=2 bg=000000",
            "CREATE id=cc w=4 h=4 bg=000000",
            "ERASE id=aa x=0 y=0 w=2 h=2",
            "ERASE id=bb x=0 y=0 w=1 h=1",
            "ERASE id=cc x=0 y=0 w=2 h=2",
            "LEADERBOARD metric=coverage top=3",
            "LEADERBOARD metric=erased top=3",
            "EXIT",
        ],
    )
    add(
        "09_func_id_ranking", "functional",
        "Identifier ranking is ascending and independent of creation order.",
        [
            "CREATE id=zeta w=3 h=3 bg=000000",
            "CREATE id=alpha w=3 h=3 bg=000000",
            "CREATE id=Mid w=3 h=3 bg=000000",
            "ERASE id=zeta x=0 y=0 w=2 h=2",
            "ERASE id=Mid x=0 y=0 w=1 h=1",
            "LEADERBOARD metric=id top=10",
            "LEADERBOARD metric=coverage top=2",
            "EXIT",
        ],
    )
    add(
        "10_func_state_filter", "functional",
        "State filter boundaries for untouched, editing, and ready images.",
        [
            "CREATE id=blank w=4 h=4 bg=FFFFFF",
            "CREATE id=mid w=4 h=4 bg=FFFFFF",
            "CREATE id=full w=4 h=4 bg=FFFFFF",
            "ERASE id=mid x=0 y=0 w=2 h=1",
            "ERASE id=full x=0 y=0 w=4 h=4",
            "LEADERBOARD state=untouched top=5",
            "LEADERBOARD state=editing top=5",
            "LEADERBOARD state=ready top=5 metric=coverage",
            "EXIT",
        ],
    )
    add(
        "11_edge_empty", "boundary",
        "Blank input lines are ignored and an empty leaderboard is valid.",
        ["", "   ", "LEADERBOARD state=ready", "EXIT"],
    )
    add(
        "12_edge_thresholds", "boundary",
        "Exact 0/2500/9999/10000 basis-point comparisons.",
        [
            "CREATE id=zero w=5 h=5 bg=000000",
            "REPLACE id=zero bg=FFFFFF",
            "CREATE id=at2500 w=8 h=5 bg=000000",
            "ERASE id=at2500 x=0 y=0 w=4 h=2",
            "REPLACE id=at2500 bg=123456",
            "CREATE id=below w=5 h=5 bg=000000",
            "ERASE id=below x=0 y=0 w=2 h=2",
            "REPLACE id=below bg=123456",
            "CREATE id=almost w=10 h=10 bg=000000",
            "ERASE id=almost x=0 y=0 w=10 h=9",
            "INSPECT id=almost",
            "ERASE id=almost x=0 y=9 w=10 h=1",
            "INSPECT id=almost",
            "LEADERBOARD state=ready top=2",
            "EXIT",
        ],
    )
    add(
        "13_edge_zero_neg_extremes", "boundary",
        "Maximum canvas, one-cell canvas, lower-case colour, and invalid extents.",
        [
            "CREATE id=max w=1000 h=1000 bg=000000",
            "ERASE id=max x=999 y=999 w=1 h=1",
            "INSPECT id=max",
            "RESTORE id=max x=999 y=999 w=1 h=1",
            "CREATE id=tiny w=1 h=1 bg=ffffff",
            "ERASE id=tiny x=0 y=0 w=1 h=1",
            "INSPECT id=tiny",
            "ERASE id=tiny x=0 y=0 w=2 h=1",
            "CREATE id=neg w=1 h=1 bg=000000",
            "ERASE id=neg x=-1 y=0 w=1 h=1",
            "CREATE id=huge w=1001 h=1 bg=000000",
            "EXIT",
        ],
    )
    add(
        "14_edge_single_and_ties", "boundary",
        "Single-cell edits and three-way ranking ties.",
        [
            "CREATE id=t1 w=1 h=1 bg=000000",
            "CREATE id=t2 w=2 h=2 bg=000000",
            "CREATE id=t3 w=4 h=4 bg=000000",
            "ERASE id=t1 x=0 y=0 w=1 h=1",
            "ERASE id=t2 x=0 y=0 w=1 h=1",
            "ERASE id=t3 x=0 y=0 w=3 h=1",
            "INSPECT id=t1",
            "INSPECT id=t2",
            "INSPECT id=t3",
            "LEADERBOARD metric=erased top=4",
            "LEADERBOARD metric=coverage top=4",
            "EXIT",
        ],
    )
    add(
        "15_cf_early_exits", "control_flow",
        "EXIT terminates before later commands; a second EXIT is unreachable.",
        [
            "CREATE id=stop w=3 h=3 bg=000000",
            "ERASE id=stop x=0 y=0 w=2 h=2",
            "INSPECT id=stop",
            "EXIT",
            "CREATE id=ghost w=2 h=2 bg=FFFFFF",
            "LEADERBOARD top=1",
            "EXIT",
        ],
    )
    add(
        "16_cf_loop_continue_break", "control_flow",
        "Blank continue, unknown command recovery, mixed case, and QUIT break.",
        [
            "",
            "CREATE id=flow w=4 h=3 bg=222222",
            "   ",
            "NOPE id=flow",
            "inspect id=flow",
            "ERASE id=flow x=1 y=0 w=2 h=3",
            "LEADERBOARD state=editing metric=id top=1",
            "QUIT",
            "INSPECT id=flow",
        ],
    )
    add(
        "17_err_syntax_args", "error_handling",
        "Malformed tokens, duplicate keys, bad ranges, and armed recovery.",
        [
            "CREATE id=x w",
            "CREATE id=x bad==1",
            "BOGUS id=x",
            "CREATE id=x w=0 h=1 bg=000000",
            "INSPECT",
            "LEADERBOARD metric=score",
            "LEADERBOARD top=0",
            "ROLLBACK id=x steps=abc",
            "CREATE id=x w=2 h=2 bg=ABCDEF",
            "ERASE id=x x=0 y=0 w=1 h=1",
            "INSPECT id=x",
            "EXIT",
        ],
    )
    add(
        "18_err_domain_recovery", "error_handling",
        "Duplicate, missing, bounds, policy, and rollback errors followed by valid edits.",
        [
            "CREATE id=a w=4 h=4 bg=000000",
            "CREATE id=a w=2 h=2 bg=FFFFFF",
            "INSPECT id=missing",
            "ERASE id=a x=0 y=0 w=9 h=1",
            "ERASE id=a x=3 y=3 w=2 h=2",
            "REPLACE id=a bg=FF0000",
            "ROLLBACK id=a steps=1",
            "ERASE id=a x=0 y=0 w=2 h=2",
            "REPLACE id=a bg=00FF00",
            "ROLLBACK id=a steps=1",
            "INSPECT id=a",
            "LEADERBOARD state=editing top=2",
            "EXIT",
        ],
    )
    add(
        "19_stress_scale", "stress",
        "600-command deterministic mixed lifecycle over 40 images.",
        scale_case(),
    )
    add(
        "20_stress_adversarial_churn", "stress",
        "Repeated edit/undo/query cycles with intentional range errors.",
        churn_case(),
    )


def main():
    """Write cases and the versioned manifest."""
    CASES.mkdir(parents=True, exist_ok=True)
    build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p420_photo_background_eraser",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASE_ROWS,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated %d cases" % len(CASE_ROWS))


if __name__ == "__main__":
    main()
