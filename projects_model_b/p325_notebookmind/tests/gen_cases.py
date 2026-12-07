"""Deterministic NotebookMind micro-case generator (seed 7777)."""
from pathlib import Path
import json
import random

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
COLORS = ["red", "orange", "amber", "green", "teal", "blue", "indigo", "violet", "gray"]
TOOLS = ["mind", "flow", "diagram"]
rng = random.Random(7777)
case_rows = []


def add_case(case_id, tag, body, description):
    """Write one input file and append its manifest row."""
    CASES.mkdir(parents=True, exist_ok=True)
    text = body.strip("\n") + "\n" if body.strip("\n") else ""
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    case_rows.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def addr(nb, page, idx):
    """Canonical notebook/page/idea identifier trio."""
    return "nb%s" % nb, "pg%s_%s" % (nb, page), "i%s_%s_%s" % (nb, page, idx)


def notebook_line(nb, color, title="Book"):
    return "NOTEBOOK id=%s title=%s color=%s" % (nb, title, color)


def page_line(page, nb, order, title="Canvas"):
    return "PAGE id=%s nb=%s order=%d title=%s" % (page, nb, order, title)


def idea_line(idea, page, tool, weight, label, color):
    return "IDEA id=%s page=%s tool=%s weight=%d label=%s color=%s" % (
        idea, page, tool, weight, label, color)


add_case("01_smoke_basic", "smoke",
         """
NOTEBOOK id=nb_a title=Alpha color=red
PAGE id=pg_a nb=nb_a order=0 title=Ideas
IDEA id=i_a page=pg_a tool=mind weight=120 label=Seed color=blue
IDEA id=i_b page=pg_a tool=flow weight=80 label=Flow color=green
FIND nb=nb_a
BOARD nb=nb_a
EXIT
""", "Create records, retrieve them and render a board.")

add_case("02_smoke_workflow", "smoke",
         """
NOTEBOOK id=nb1 title=Studio color=indigo
NOTEBOOK id=nb2 title=Lab color=teal
PAGE id=pg1 nb=nb1 order=1 title=Warmup
PAGE id=pg2 nb=nb1 order=3 title=Deep
PAGE id=pg3 nb=nb2 order=2 title=Solo
IDEA id=i1 page=pg1 tool=mind weight=300 label=Spark color=red
IDEA id=i2 page=pg1 tool=flow weight=450 label=Stream color=blue
IDEA id=i3 page=pg2 tool=diagram weight=700 label=Structure color=gray
IDEA id=i4 page=pg3 tool=mind weight=200 label=Lone color=orange
UPDATE id=i2 weight=600 label=Current color=teal
FIND nb=nb1 sort=weight dir=desc limit=3
BOARD nb=nb1 k=2
REMOVE page=pg1
FIND nb=nb1
ROLLBACK steps=1
FIND nb=nb1 sort=seq
QUIT
""", "Full workflow with two notebooks and undo recovery.")

add_case("03_func_notebook_page", "functional",
         """
NOTEBOOK id=nb_red title=RedBook color=red
NOTEBOOK id=nb_blue title=BlueBook color=blue
NOTEBOOK id=nb_violet title=VioletBook color=violet
PAGE id=p0 nb=nb_red order=0 title=Zero
PAGE id=p9 nb=nb_red order=9 title=Nine
PAGE id=p5 nb=nb_blue order=5 title=Five
PAGE id=p1 nb=nb_violet order=1 title=One
BOARD nb=nb_red
FIND nb=nb_blue
REMOVE notebook=nb_violet
FIND nb=nb_violet
""", "Every notebook palette path and page ordering path.")

add_case("04_func_ideas", "functional",
         """
NOTEBOOK id=n1 title=Tools color=amber
PAGE id=p1 nb=n1 order=4 title=All
PAGE id=p2 nb=n1 order=5 title=More
IDEA id=m0 page=p1 tool=mind weight=0 label=Zero color=red
IDEA id=f1 page=p1 tool=flow weight=250 label=Quarter color=orange
IDEA id=d2 page=p1 tool=diagram weight=1000 label=Max color=blue
IDEA id=m3 page=p2 tool=mind weight=501 label=Mid color=green
IDEA id=f4 page=p2 tool=flow weight=499 label=Twin color=teal
FIND nb=n1 sort=id dir=asc
FIND nb=n1 sort=weight dir=desc limit=2
FIND nb=n1 page=p2 tool=flow color=teal min=499 max=500
BOARD nb=n1
""", "Idea creation for all tools and palette slots.")

add_case("05_func_update", "functional",
         """
NOTEBOOK id=nb title=Edit color=indigo
PAGE id=pg nb=nb order=2 title=Board
IDEA id=x pg=bad tool=mind weight=100 label=Old color=red
IDEA id=x page=pg tool=mind weight=100 label=Old color=red
UPDATE id=x weight=400
UPDATE id=x label=New color=green
UPDATE id=x tool=diagram
UPDATE id=x weight=0 label=Reset color=gray tool=flow
FIND nb=nb sort=label
BOARD nb=nb
ROLLBACK steps=2
FIND nb=nb sort=seq
""", "Update every patchable idea field and undo two patches.")

add_case("06_func_remove_cascade", "functional",
         """
NOTEBOOK id=na title=A color=red
NOTEBOOK id=nb title=B color=blue
PAGE id=pa1 nb=na order=1 title=P1
PAGE id=pa2 nb=na order=2 title=P2
PAGE id=pb1 nb=nb order=1 title=Q1
IDEA id=a1 page=pa1 tool=mind weight=10 label=A1 color=red
IDEA id=a2 page=pa1 tool=flow weight=20 label=A2 color=blue
IDEA id=a3 page=pa2 tool=diagram weight=30 label=A3 color=green
IDEA id=b1 page=pb1 tool=mind weight=40 label=B1 color=teal
REMOVE idea=a2
REMOVE page=pa2
REMOVE notebook=na
FIND nb=nb
BOARD nb=nb
""", "Cascade counts for idea, page and notebook deletion.")

add_case("07_func_find_sort", "functional",
         """
NOTEBOOK id=nf title=Find color=amber
PAGE id=pf1 nb=nf order=2 title=One
PAGE id=pf2 nb=nf order=1 title=Two
IDEA id=b page=pf1 tool=mind weight=50 label=zeta color=red
IDEA id=a page=pf1 tool=flow weight=50 label=alpha color=blue
IDEA id=d page=pf2 tool=diagram weight=900 label=beta color=green
IDEA id=c page=pf2 tool=mind weight=50 label=alpha color=teal
IDEA id=e page=pf2 tool=flow weight=300 label=gamma color=orange
FIND nb=nf sort=weight dir=desc
FIND nb=nf sort=id dir=asc limit=3
FIND nb=nf sort=id dir=desc limit=4
FIND nb=nf sort=label dir=desc
FIND nb=nf sort=seq dir=desc min=50 max=900
FIND nb=nf tool=mind color=teal
FIND nb=nf page=pf1 label=alpha
FIND nb=nf min=50 max=50 limit=64
""", "All FIND sort keys, directions, filters and tie-breaks.")

add_case("08_func_board_metrics", "functional",
         """
NOTEBOOK id=nm title=Metrics color=green
PAGE id=pm1 nb=nm order=3 title=Alpha
PAGE id=pm2 nb=nm order=1 title=Beta
PAGE id=pm3 nb=nm order=2 title=Gamma
PAGE id=pm4 nb=nm order=0 title=Empty
IDEA id=m1 page=pm1 tool=mind weight=100 label=A color=red
IDEA id=m2 page=pm1 tool=flow weight=300 label=B color=blue
IDEA id=m3 page=pm1 tool=diagram weight=1000 label=C color=gray
IDEA id=m4 page=pm2 tool=mind weight=400 label=D color=teal
IDEA id=m5 page=pm2 tool=flow weight=500 label=E color=green
IDEA id=m6 page=pm3 tool=diagram weight=600 label=F color=violet
IDEA id=m7 page=pm3 tool=mind weight=0 label=G color=orange
BOARD nb=nm k=4
BOARD nb=nm k=1
""", "Even/odd medians, p90, spread and page leaderboard order.")

add_case("09_func_rollback_chain", "functional",
         """
NOTEBOOK id=nr title=Rewind color=blue
PAGE id=pr nb=nr order=0 title=Main
IDEA id=r1 page=pr tool=mind weight=10 label=One color=red
IDEA id=r2 page=pr tool=flow weight=20 label=Two color=green
IDEA id=r3 page=pr tool=diagram weight=30 label=Three color=teal
UPDATE id=r1 weight=500
BOARD nb=nr
ROLLBACK steps=2
BOARD nb=nr
FIND nb=nr sort=seq dir=desc
UPDATE id=r2 weight=700
ROLLBACK steps=1
ROLLBACK steps=1
FIND nb=nr sort=weight
""", "Nested rollback chain and journal truncation behavior.")

add_case("10_func_cross_state", "functional",
         """
NOTEBOOK id=nx title=Cross color=red
PAGE id=px nb=nx order=7 title=One
IDEA id=x1 page=px tool=mind weight=80 label=Start color=blue
UPDATE id=x1 weight=250 label=Middle
IDEA id=x2 page=px tool=flow weight=250 label=Same color=green
REMOVE idea=x1
BOARD nb=nx
ROLLBACK steps=1
FIND nb=nx sort=label
REMOVE page=px
FIND nb=nx
ROLLBACK steps=1
BOARD nb=nx
""", "Cross-command visibility around deletes and undo.")

add_case("11_edge_empty", "boundary",
         """
\n
   
NOTEBOOK id=en title=Empty color=gray
BOARD nb=en
FIND nb=en
EXIT
""", "Empty notebook still emits complete zero-valued renderings.")

add_case("12_edge_thresholds", "boundary",
         """
NOTEBOOK id=nt title=Threshold color=red
PAGE id=pt1 nb=nt order=0 title=Band
PAGE id=pt2 nb=nt order=999 title=Last
IDEA id=t1 page=pt1 tool=mind weight=999 label=Below color=blue
IDEA id=t2 page=pt1 tool=flow weight=1000 label=Cross color=green
UPDATE id=t1 weight=1000
UPDATE id=t2 weight=0
IDEA id=t3 page=pt1 tool=diagram weight=150 label=Edge color=teal
IDEA id=t4 page=pt1 tool=mind weight=0 label=Low color=amber
BOARD nb=nt
FIND nb=nt min=150 max=999
FIND nb=nt limit=64
FIND nb=nt limit=65
BOARD nb=nt k=32
BOARD nb=nt k=33
""", "Exact alert, outlier-band and inclusive range boundaries.")

add_case("13_edge_zero_neg_extremes", "boundary",
         """
NOTEBOOK id=nz title=Extreme color=violet
PAGE id=pz nb=nz order=-1 title=Neg
PAGE id=p0 nb=nz order=0 title=Zero
PAGE id=p999 nb=nz order=999 title=High
PAGE id=p1000 nb=nz order=1000 title=TooHigh
IDEA id=z0 page=pz tool=mind weight=-1 label=Neg color=red
IDEA id=z1 page=nope tool=flow weight=1000 label=Max color=green
IDEA id=z1 page=p0 tool=flow weight=1000 label=Max color=green
FIND nb=nz min=-1 max=1000
FIND nb=nz limit=0
FIND nb=nz sort=weight dir=sideways
UPDATE id=z1 weight=-4
UPDATE id=z1 weight=1000000000
""", "Negative and oversized numeric extremes reject cleanly.")

add_case("14_edge_single_and_ties", "boundary",
         """
NOTEBOOK id=ns title=Single color=teal
PAGE id=ps2 nb=ns order=1 title=Second
PAGE id=ps1 nb=ns order=1 title=First
PAGE id=ps3 nb=ns order=0 title=Third
IDEA id=x2 page=ps1 tool=mind weight=10 label=same color=red
IDEA id=x1 page=ps2 tool=mind weight=10 label=same color=blue
IDEA id=x3 page=ps3 tool=mind weight=10 label=same color=green
BOARD nb=ns
FIND nb=ns sort=weight dir=desc
FIND nb=ns sort=label dir=desc
FIND nb=ns sort=id dir=desc
""", "All-equal weights exercise deterministic tie ordering.")

add_case("15_cf_early_exits", "control_flow",
         """
NOTEBOOK id=nc title=Control color=orange
PAGE id=pc nb=nc order=1 title=Main
IDEA id=c1 page=pc tool=mind weight=10 label=One color=red
FIND nb=nc min=100 max=0
BOARD nb=nc k=0
FIND nb=nc limit=0
FIND nb=nc sort=bogus
FIND nb=nc dir=bogus
FIND nb=missing
QUIT
NOTEBOOK id=after title=Ignored color=blue
""", "Guard clauses short-circuit into canonical errors.")

add_case("16_cf_loop_continue_break", "control_flow",
         """
NOTEBOOK id=nl title=Loop color=indigo
PAGE id=pl nb=nl order=1 title=Main
IDEA id=l1 page=pl tool=mind weight=40 label=A color=red
IDEA id=l2 page=pl tool=flow weight=60 label=B color=blue
FIND nb=nl sort=weight
UPDATE id=l1 weight=70
IDEA id=l3 page=pl tool=diagram weight=80 label=C color=green
REMOVE idea=l2
FIND nb=nl min=40 max=80
UPDATE id=l3 label=Final
REMOVE idea=absent
UPDATE id=absent weight=5
BOARD nb=nl
""", "Blank-skipping, alternate branches and recovery loops.")

add_case("17_err_syntax_args", "error_handling",
         """
NOPE
NOTEBOOK
NOTEBOOK id= title=T color=red
NOTEBOOK =x title=T color=red
NOTEBOOK id=x title=T color=red extra=1
NOTEBOOK id=x id=y title=T color=red
NOTEBOOK id=x title=T color=
NOTEBOOK id=x title=T color=red
NOTEBOOK id=x title=T color=red
NOTEBOOK id=longidentifier12345 title=T color=red
NOTEBOOK id=x title=ThisLabelIsFarTooLongToAccept color=red
NOTEBOOK id=x title=T color=red
PAGE id=p nb=x order=abc title=P
PAGE id=p nb=x order=-9 title=P
PAGE id=p nb=x order=1000 title=P
PAGE id=p nb=x order=1 title=P
PAGE id=p nb=x order=1 title=P
IDEA id=i page=p tool=wand weight=5 label=L color=red
IDEA id=i page=p tool=mind weight=5.5 label=L color=red
IDEA id=i page=p tool=mind weight=5 label=L color=pink
IDEA id=i page=p tool=mind weight=1001 label=L color=red
IDEA id=i page=p tool=mind weight=5 label=L color=red
UPDATE id=i
UPDATE id=i bogus=1
REMOVE idea=i page=p
REMOVE page=p
ROLLBACK steps=0
ROLLBACK steps=-1
""", "Syntax, type, bounds, duplicate and extra-key failures.")

add_case("18_err_domain_recovery", "error_handling",
         """
NOTEBOOK id=nr title=Recover color=red
PAGE id=p1 nb=nr order=1 title=Main
IDEA id=r1 page=p1 tool=mind weight=500 label=Good color=blue
NOTEBOOK id=nr title=Again color=green
IDEA id=r1 page=p1 tool=flow weight=10 label=Bad color=teal
PAGE id=p2 nb=missing order=2 title=Nope
IDEA id=r2 page=missing tool=mind weight=5 label=Nope color=red
UPDATE id=missing weight=3
REMOVE notebook=missing
ROLLBACK steps=99
BOARD nb=missing
FIND nb=missing
UPDATE id=r1 weight=900 label=Recovered color=green
FIND nb=nr sort=weight
ROLLBACK steps=3
BOARD nb=nr
""", "Lookup and state failures followed by successful recovery.")


def build_scale():
    """Create a 600+ command scale stream with deterministic choices."""
    lines = []
    for k in range(3):
        lines.append(notebook_line("sc%d" % k, COLORS[(k * 3) % len(COLORS)], "Scale%d" % k))
    pages = []
    for nb in range(3):
        for p in range(4):
            pg = "sp%d_%d" % (nb, p)
            pages.append((pg, "sc%d" % nb, nb, p))
            lines.append(page_line(pg, "sc%d" % nb, (p * 3 + nb) % 1000, "Page%d" % p))
    ideas = []
    for pidx, (pg, nb_id, nb, p) in enumerate(pages):
        for j in range(8):
            idea = "si%d_%d" % (pidx, j)
            weight = (pidx * 37 + j * 53) % 1001
            tool = TOOLS[(pidx + j) % 3]
            color = COLORS[(pidx * 2 + j) % len(COLORS)]
            ideas.append((idea, pg, weight, color, tool))
            lines.append(idea_line(idea, pg, tool, weight, "L%d_%d" % (pidx, j), color))
    live = [row[0] for row in ideas]
    made = len(ideas)
    target = 620
    counter = 0
    while len(lines) < target:
        counter += 1
        lane = counter % 7
        if lane in (0, 1, 2):
            idea = rng.choice(ideas)[0]
            weight = rng.randint(0, 1000)
            lines.append("UPDATE id=%s weight=%d label=U%d" % (idea, weight, counter))
        elif lane == 3:
            nb = rng.randrange(3)
            sort = rng.choice(["weight", "id", "label", "seq"])
            direction = rng.choice(["asc", "desc"])
            limit = rng.choice([1, 3, 10, 64])
            lines.append("FIND nb=sc%d sort=%s dir=%s limit=%d" % (nb, sort, direction, limit))
        elif lane == 4:
            nb = rng.randrange(3)
            lines.append("BOARD nb=sc%d k=%d" % (nb, rng.choice([1, 2, 5, 32])))
        elif lane == 5:
            nb = rng.randrange(3)
            pg = "sx%d_%d" % (nb, counter)
            order = rng.randint(0, 999)
            lines.append(page_line(pg, "sc%d" % nb, order, "Extra%d" % counter))
        else:
            if made < 420:
                pidx = rng.randrange(len(pages))
                pg = pages[pidx][0]
                idea = "sx%d" % made
                weight = rng.randint(0, 1000)
                tool = TOOLS[rng.randrange(3)]
                color = COLORS[rng.randrange(len(COLORS))]
                ideas.append((idea, pg, weight, color, tool))
                made += 1
                lines.append(idea_line(idea, pg, tool, weight, "Extra%d" % made, color))
            else:
                victim = rng.choice(ideas)[0]
                lines.append("REMOVE idea=%s" % victim)
    lines.append("EXIT")
    return "\n".join(lines)


add_case("19_stress_scale", "stress", build_scale(),
         "620+ deterministic create/update/find/board commands at scale.")


def build_churn():
    """Interleave mutations, removals, rollbacks and queries under churn."""
    lines = [
        "NOTEBOOK id=ch0 title=Churn color=red",
        "NOTEBOOK id=ch1 title=Churn2 color=blue",
        "PAGE id=cp0 nb=ch0 order=10 title=P0",
        "PAGE id=cp1 nb=ch0 order=20 title=P1",
        "PAGE id=cp2 nb=ch1 order=0 title=P2",
    ]
    ids = []
    count = 0
    while len(lines) < 420:
        lane = count % 9
        if lane in (0, 1):
            page = "cp%d" % (count % 3)
            idea = "ci%d" % count
            ids.append(idea)
            lines.append(idea_line(idea, page, TOOLS[count % 3], (count * 31) % 1001,
                                   "C%d" % count, COLORS[count % len(COLORS)]))
        elif lane in (2, 3) and ids:
            idea = ids[(count * 5) % len(ids)]
            lines.append("UPDATE id=%s weight=%d label=U%d" % (idea, (count * 17) % 1001, count))
        elif lane == 4 and ids:
            idea = ids[(count * 7) % len(ids)]
            lines.append("REMOVE idea=%s" % idea)
        elif lane == 5:
            lines.append("FIND nb=ch%d sort=%s dir=%s limit=%d" % (
                count % 2, ["weight", "id", "label", "seq"][count % 4],
                ["asc", "desc"][count % 2], [1, 5, 10, 32][count % 4]))
        elif lane == 6:
            lines.append("BOARD nb=ch%d k=%d" % (count % 2, [1, 3, 5, 8][count % 4]))
        elif lane == 7:
            lines.append("ROLLBACK steps=%d" % ((count % 4) + 1))
        else:
            page = "cx%d" % count
            lines.append(page_line(page, "ch%d" % (count % 2), count % 1000, "X%d" % count))
        count += 1
    lines.append("FIND nb=ch0 sort=seq dir=desc limit=10")
    lines.append("BOARD nb=ch1")
    lines.append("EXIT")
    return "\n".join(lines)


add_case("20_stress_adversarial_churn", "stress", build_churn(),
         "420 interleaved create/update/remove/rollback/query cycles.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p325_notebookmind",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": case_rows,
}
(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(case_rows))
