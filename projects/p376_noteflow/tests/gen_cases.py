import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)

TEMPLATES = ("plain", "grid", "dots")
COLORS = ("red", "blue", "green", "amber", "violet")
FONTS = ("sans", "serif", "mono")
FIELDS = ("title", "template", "color", "font", "priority")

cases = []


def add_case(case_id, tag, body, description):
    text = body.strip("\n") + "\n"
    (CASES / f"{case_id}.in").write_text(text, encoding="utf-8")
    cases.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", """
ADD n1 First plain red sans 10
ADD n2 Second grid blue serif 20
ADD n3 Third dots green mono 30
FLOW n1 1
STATS
QUIT
""", "Three notes, an isolated flow query, and a statistics report.")

add_case("02_smoke_workflow", "smoke", """
ADD alpha Ideas plain amber sans 25
ADD beta Draft grid violet serif 50
LINK alpha beta 1
FLOW alpha 1
EDIT beta title Final
FLOW beta 1
STATS
UNDO
STATS
QUIT
""", "Create, link, edit, query, report, and undo in one workflow.")

add_case("03_func_add_edit", "functional", """
ADD a Alpha plain red sans 1
EDIT a title Renamed
EDIT a template dots
EDIT a color green
EDIT a font mono
EDIT a priority 100
FLOW a 3
STATS
QUIT
""", "Every editable field is changed and reflected in analytics.")

add_case("04_func_remove_restore", "functional", """
ADD hub Hub plain red sans 50
ADD x X grid blue serif 10
ADD y Y dots green mono 90
LINK hub x 1
LINK hub y 1
FLOW hub 1
REMOVE hub
FLOW x 1
STATS
UNDO
STATS
QUIT
""", "Removing a hub deletes incident links and undo restores both note and links.")

add_case("05_func_link_toggle", "functional", """
ADD a A plain red sans 5
ADD b B grid blue serif 10
ADD c C dots green mono 20
LINK a b 1
LINK a b 0
LINK a b 1
LINK b c 1
LINK a c 1
FLOW a 3
STATS
LINK a b 0
STATS
UNDO
STATS
QUIT
""", "Link toggling, triangle traversal, and undo of a disconnect.")

add_case("06_func_flow_depth", "functional", """
ADD a A plain red sans 1
ADD b B grid blue serif 2
ADD c C dots green mono 3
ADD d D plain amber sans 4
ADD e E grid violet serif 5
LINK a b 1
LINK b c 1
LINK c d 1
LINK d e 1
FLOW a 2
FLOW c 1
FLOW e 4
FLOW a 0
FLOW d 0
STATS
QUIT
""", "Breadth-first depth cutoffs on a chain, including depth zero.")

add_case("07_func_flow_rank_ties", "functional", """
ADD hub Hub plain red sans 10
ADD a A plain red sans 10
ADD b B plain red sans 10
ADD c C plain red sans 10
ADD d D plain red sans 10
ADD e E plain red sans 12
LINK hub a 1
LINK hub b 1
LINK hub c 1
LINK hub e 1
LINK a d 1
FLOW hub 2
FLOW a 2
QUIT
""", "Flow ordering uses depth, score, and lexicographic id tie-breaking.")

add_case("08_func_stats", "functional", """
ADD p P plain red sans 4
ADD g G grid blue serif 9
ADD d D dots green mono 16
ADD a A plain amber sans 25
ADD v V grid violet serif 80
LINK p g 1
LINK g d 1
LINK a v 1
STATS
REMOVE v
STATS
QUIT
""", "Aggregate priority, hub, component, and enum-count statistics.")

add_case("09_func_undo_chain", "functional", """
ADD a A plain red sans 1
ADD b B grid blue serif 2
ADD c C dots green mono 3
EDIT b title B2
LINK a b 1
LINK b c 1
STATS
UNDO
UNDO
UNDO
UNDO
STATS
UNDO
STATS
QUIT
""", "A long LIFO undo chain across add, edit, and link mutations.")

add_case("10_func_cross_command", "functional", """
ADD root Root plain red sans 30
ADD mid Mid grid blue serif 20
ADD leaf Leaf dots green mono 10
LINK root mid 1
FLOW root 2
EDIT mid priority 90
FLOW root 2
LINK mid leaf 1
REMOVE mid
FLOW root 3
STATS
UNDO
FLOW root 3
STATS
QUIT
""", "Edits and graph mutations interact across flow and statistics queries.")

add_case("11_edge_empty", "boundary", """
   
	
QUIT
""", "Blank and whitespace-only lines are ignored before clean exit.")

add_case("12_edge_thresholds", "boundary", """
ADD abcdefghijklmnopqrstuvwx ABCDEFGHIJKLMNOPQRSTUVWXYZ123456 plain red sans 1
ADD low Low plain red sans 0
ADD high High plain red sans 101
ADD ok Ok plain red sans 100
EDIT ok priority 1
FLOW abcdefghijklmnopqrstuvwx 0
FLOW abcdefghijklmnopqrstuvwx 64
FLOW abcdefghijklmnopqrstuvwx 65
LINK ok abcdefghijklmnopqrstuvwx 2
STATS
QUIT
""", "Identifier/title length limits, priority and depth thresholds, and mode bounds.")

add_case("13_edge_zero_neg_extremes", "boundary", """
ADD n1 N1 plain red sans 1
ADD n2 N2 grid blue serif 100
FLOW n1 0
FLOW n1 64
EDIT n1 priority -1
EDIT n1 priority 0
EDIT n1 priority 101
EDIT n1 title invalid title
LINK n1 n2 -1
LINK n1 n2 2
UNDO
UNDO
STATS
QUIT
""", "Negative values, zero values, maximum values, and no-history recovery.")

add_case("14_edge_single_and_ties", "boundary", """
ADD solo Solo plain red sans 50
STATS
FLOW solo 8
LINK solo solo 1
LINK solo ghost 1
ADD tie1 T1 plain red sans 20
ADD tie0 T0 grid blue serif 20
ADD tie2 T2 dots green mono 20
STATS
UNDO
STATS
QUIT
""", "A singleton note followed by equal-degree hub tie-breaking and undo.")

add_case("15_cf_early_exits", "control_flow", """
EDIT ghost title X
LINK a b 1
ADD Bad N plain red sans 9
ADD ok N plain red sans 9
EDIT ok priority 101
EDIT ok priority 3
LINK ok ghost 1
ADD dup Dup grid blue serif 7
ADD dup Again dots green mono 8
FLOW ok 1
FLOW ghost 1
QUIT
ADD after After plain red sans 1
""", "Guard clauses exit early, and QUIT discards trailing commands.")

add_case("16_cf_loop_continue_break", "control_flow", """
ADD center Center plain red sans 40
ADD leaf1 L1 grid blue serif 10
ADD leaf2 L2 dots green mono 20
ADD leaf3 L3 plain amber sans 30
ADD leaf4 L4 grid violet serif 50
LINK center leaf1 1
LINK center leaf2 1
LINK leaf1 leaf3 1
LINK leaf2 leaf3 1
LINK leaf3 leaf4 1
LINK leaf1 leaf2 1
FLOW center 1
FLOW center 2
FLOW center 3
FLOW center 64
REMOVE leaf3
FLOW center 64
STATS
QUIT
""", "Cycles, visited skips, and depth-stop branches stress BFS loop control.")

add_case("17_err_syntax_args", "error_handling", """
ADD
ADD a A plain red sans
ADD a A plain red sans 10 extra
EDIT a title
REMOVE
LINK a b
FLOW a
STATS extra
UNDO extra
BOGUS x
ADD v V plain red sans 1
EDIT v title
ADD v2 V2 wrong red sans 10
ADD v3 V3 plain pink sans 10
ADD v4 V4 plain red comic 10
ADD v5 V5 plain red sans x
QUIT
""", "Argument-count, unknown-command, and field/domain syntax errors.")

add_case("18_err_domain_recovery", "error_handling", """
ADD n1 N1 plain red sans 10
ADD n2 N2 grid blue serif 20
LINK n1 n1 1
LINK n1 ghost 1
LINK n1 n2 1
LINK n1 n2 1
LINK n1 n2 0
LINK n1 n2 0
EDIT ghost title X
EDIT n1 nope X
EDIT n1 priority 0
FLOW n1 -1
FLOW ghost 1
REMOVE ghost
EDIT n1 priority 77
LINK n1 n2 1
FLOW n1 2
STATS
UNDO
STATS
QUIT
""", "Domain failures are followed by valid recovery mutations and queries.")

rng = random.Random(2026)
cmds = []
existing = []
for i in range(60):
    note_id = f"n{i:03d}"
    title = f"T{i}"
    template = TEMPLATES[rng.randrange(3)]
    color = COLORS[rng.randrange(5)]
    font = FONTS[rng.randrange(3)]
    priority = rng.randrange(1, 101)
    cmds.append(f"ADD {note_id} {title} {template} {color} {font} {priority}")
    existing.append(note_id)
linked = set()
while len(cmds) < 680:
    choice = rng.randrange(10)
    if choice < 4:
        note_id = existing[rng.randrange(len(existing))]
        field = FIELDS[rng.randrange(len(FIELDS))]
        if field == "title":
            value = f"R{rng.randrange(10000)}"
        elif field == "priority":
            value = str(rng.randrange(1, 101))
        elif field == "template":
            value = TEMPLATES[rng.randrange(3)]
        elif field == "color":
            value = COLORS[rng.randrange(5)]
        else:
            value = FONTS[rng.randrange(3)]
        cmds.append(f"EDIT {note_id} {field} {value}")
    elif choice < 7:
        first = existing[rng.randrange(len(existing))]
        second = existing[rng.randrange(len(existing))]
        if first == second:
            continue
        pair = tuple(sorted((first, second)))
        mode = 0 if pair in linked else 1
        cmds.append(f"LINK {first} {second} {mode}")
        if mode == 1:
            linked.add(pair)
        else:
            linked.discard(pair)
    elif choice < 8:
        note_id = existing[rng.randrange(len(existing))]
        cmds.append(f"FLOW {note_id} {rng.randrange(0, 5)}")
    else:
        cmds.append("STATS")
cmds.append("QUIT")
add_case("19_stress_scale", "stress", "\n".join(cmds),
         "About 680 deterministic commands over 60 notes with edits, links, flows, and reports.")

rng = random.Random(2026)
cmds = []
pool = []
serial = 0
for i in range(24):
    note_id = f"c{i:02d}"
    cmds.append(f"ADD {note_id} C{i} {TEMPLATES[i % 3]} {COLORS[i % 5]} {FONTS[i % 3]} {i + 1}")
    pool.append(note_id)
linked = set()
while len(cmds) < 600:
    choice = rng.randrange(20)
    if choice < 3:
        serial += 1
        note_id = f"x{serial:03d}"
        cmds.append(f"ADD {note_id} X{serial} {TEMPLATES[rng.randrange(3)]} "
                    f"{COLORS[rng.randrange(5)]} {FONTS[rng.randrange(3)]} {rng.randrange(1, 101)}")
        pool.append(note_id)
    elif choice < 6:
        note_id = pool[rng.randrange(len(pool))]
        field = FIELDS[rng.randrange(len(FIELDS))]
        if field == "title":
            value = f"U{rng.randrange(10000)}"
        elif field == "priority":
            value = str(rng.randrange(1, 101))
        elif field == "template":
            value = TEMPLATES[rng.randrange(3)]
        elif field == "color":
            value = COLORS[rng.randrange(5)]
        else:
            value = FONTS[rng.randrange(3)]
        cmds.append(f"EDIT {note_id} {field} {value}")
    elif choice < 8:
        note_id = pool[rng.randrange(len(pool))]
        cmds.append(f"REMOVE {note_id}")
    elif choice < 11:
        cmds.append("UNDO")
    elif choice < 15:
        first = pool[rng.randrange(len(pool))]
        second = pool[rng.randrange(len(pool))]
        if first == second:
            continue
        pair = tuple(sorted((first, second)))
        mode = 0 if pair in linked else 1
        cmds.append(f"LINK {first} {second} {mode}")
        if mode == 1:
            linked.add(pair)
        else:
            linked.discard(pair)
    elif choice < 18:
        note_id = pool[rng.randrange(len(pool))]
        cmds.append(f"FLOW {note_id} {rng.randrange(0, 4)}")
    else:
        cmds.append("STATS")
cmds.append("QUIT")
add_case("20_stress_adversarial_churn", "stress", "\n".join(cmds),
         "Six hundred churned commands mixing adds, removals, undos, and graph queries.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p376_noteflow",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": cases,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(cases)} cases")
