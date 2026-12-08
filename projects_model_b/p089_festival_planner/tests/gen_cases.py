"""Generate the deterministic Festival Planner semantic case suite."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES_DIR = BASE / "cases"
RNG = random.Random(7777)
GENRES = ["rock", "pop", "jazz", "electronic", "folk", "hiphop"]
CASES = []


def add(case_id, tag, text, description):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "text": text.strip("\n") + "\n",
        "description": description,
    })


add("01_smoke_basic", "smoke",
    """
INIT budget=250000 capacity=3000 weather=72 competition=35

REPORT
REPORT mode=lineup
EXIT
""", "Initialize an empty festival and inspect baseline state.")

add("02_smoke_workflow", "smoke",
    """
INIT budget=400000 capacity=5000 weather=68 competition=40
BOOK id=a1 name=Luna genre=rock fee=8000 draw=1200
BOOK id=b2 name=Echo genre=pop fee=12000 draw=1800
UPDATE id=a1 fee=7000
RUN tickets=2500 price=45 promo=100
REPORT
REPORT mode=journal limit=5
EXIT
""", "Book two acts, update one, and settle a simulated day.")

add("03_func_book_update", "functional",
    """
INIT budget=500000 capacity=4000 weather=65 competition=25
BOOK id=a1 name=Aster genre=rock fee=3000 draw=900
BOOK id=a2 name=Bloom genre=pop fee=6000 draw=1500
BOOK id=a3 name=Cedar genre=jazz fee=1200 draw=400
BOOK id=a4 name=Drift genre=electronic fee=9000 draw=2200
UPDATE id=a1 fee=2500 draw=950 status=active
UPDATE id=a3 status=inactive
UPDATE id=a2 fee=5500
REPORT mode=lineup sort=name
REPORT mode=lineup sort=fee
REPORT mode=summary
""", "Exercise all update fields and both active/inactive states.")

add("04_func_remove_rebook", "functional",
    """
INIT budget=250000 capacity=2200 weather=55 competition=30
BOOK id=r1 name=Root genre=folk fee=2000 draw=500
BOOK id=r2 name=Riff genre=rock fee=5000 draw=1100
BOOK id=r3 name=Rain genre=jazz fee=1800 draw=600
REMOVE id=r2
REMOVE id=r2
BOOK id=r2 name=Rally genre=pop fee=4500 draw=1300
REPORT mode=lineup
RUN tickets=1800 price=40 promo=50
REPORT mode=summary
""", "Remove, observe a missing-ID error, and legally rebook the ID.")

add("05_func_run_economy", "functional",
    """
INIT budget=1000 capacity=250 weather=50 competition=50
BOOK id=e1 name=Ember genre=rock fee=900 draw=600
BOOK id=e2 name=Fuse genre=folk fee=300 draw=250
RUN tickets=200 price=30 promo=10
REPORT
RUN tickets=0 price=30 promo=0
RUN tickets=1000 price=80 promo=100
REPORT
""", "Compare three ticket offerings and cumulative settlement.")

add("06_func_weather_competition", "functional",
    """
INIT budget=90000 capacity=1800 weather=0 competition=100
BOOK id=w1 name=Wind genre=folk fee=1500 draw=1000
BOOK id=w2 name=Wave genre=electronic fee=2400 draw=1600
RUN tickets=1800 price=35 promo=25
REPORT
INIT budget=90000 capacity=1800 weather=100 competition=0
BOOK id=w3 name=Sun genre=pop fee=1500 draw=1000
BOOK id=w4 name=Spark genre=rock fee=2400 draw=1600
RUN tickets=1800 price=35 promo=25
REPORT
""", "Reset under opposite weather and competition extremes.")

add("07_func_lineup_views", "functional",
    """
INIT budget=300000 capacity=3200 weather=60 competition=20
BOOK id=g1 name=Granite genre=rock fee=4000 draw=800
BOOK id=g2 name=Glass genre=pop fee=2500 draw=1000
BOOK id=g3 name=Grove genre=folk fee=1500 draw=300
BOOK id=g4 name=Glow genre=electronic fee=5000 draw=1600
BOOK id=g5 name=Ghost genre=jazz fee=300 draw=200
BOOK id=g6 name=Gem genre=hiphop fee=1000 draw=900
UPDATE id=g1 status=inactive
REPORT mode=lineup genre=rock sort=name limit=2
REPORT mode=lineup sort=fee limit=3
REPORT mode=lineup sort=draw limit=4
REPORT mode=lineup sort=score limit=5
REPORT mode=lineup genre=pop
""", "Sweep genre filters, all sort modes, and limits.")

add("08_func_leaderboard_ties", "functional",
    """
INIT budget=200000 capacity=2000 weather=50 competition=50
BOOK id=aa name=Alpha genre=rock fee=100 draw=1000
BOOK id=bb name=Beta genre=pop fee=100 draw=1000
BOOK id=cc name=Gamma genre=jazz fee=50 draw=1000
BOOK id=dd name=Delta genre=folk fee=0 draw=0
BOOK id=ee name=Echo genre=electronic fee=1000 draw=9000 status=inactive
REPORT mode=leaderboard limit=10
REPORT mode=leaderboard limit=2
REPORT mode=lineup sort=score
""", "Resolve score ties by draw and then ID, excluding inactive acts.")

add("09_func_rollback_chain", "functional",
    """
INIT budget=100000 capacity=1500 weather=60 competition=30
BOOK id=x1 name=Xen genre=rock fee=1000 draw=600
RUN tickets=1000 price=30 promo=0
UPDATE id=x1 fee=800 draw=700
BOOK id=x2 name=Yarn genre=folk fee=1400 draw=900
ROLLBACK steps=1
REPORT mode=lineup
ROLLBACK steps=2
REPORT
ROLLBACK steps=1
REPORT mode=journal limit=8
""", "Walk a multi-step rollback chain across mixed mutations.")

add("10_func_cross_state", "functional",
    """
INIT budget=60000 capacity=800 weather=75 competition=35
BOOK id=c1 name=Cinder genre=rock fee=2200 draw=700
BOOK id=c2 name=Coral genre=pop fee=1800 draw=650
RUN tickets=700 price=40 promo=20
REPORT
UPDATE id=c1 status=inactive
UPDATE id=c2 status=inactive
RUN tickets=700 price=40 promo=20
UPDATE id=c1 status=active
RUN tickets=600 price=55 promo=40
REPORT mode=summary
REPORT mode=journal limit=6
""", "Carry state through inactivity, recovery, and repeated settlement.")

add("11_edge_empty", "boundary",
    """
INIT budget=10 capacity=1 weather=50 competition=50

RUN tickets=1 price=10 promo=0
REPORT mode=lineup
REPORT mode=lineup limit=128
REPORT mode=leaderboard
REPORT mode=journal
REPORT
""", "Empty lineup queries, zero-capacity boundary, and blank lines.")

add("12_edge_thresholds", "boundary",
    """
INIT budget=10000 capacity=100 weather=0 competition=100
BOOK id=t1 name=Tick genre=folk fee=0 draw=100
RUN tickets=100 price=10 promo=0
INIT budget=10000 capacity=100 weather=100 competition=0
BOOK id=t2 name=Tock genre=pop fee=0 draw=500
RUN tickets=100 price=10 promo=0
INIT budget=10000 capacity=1000 weather=50 competition=70
BOOK id=t3 name=Tuck genre=jazz fee=0 draw=100
RUN tickets=1000 price=10 promo=0
INIT budget=10000 capacity=1000 weather=50 competition=71
BOOK id=t4 name=Tern genre=rock fee=0 draw=100
RUN tickets=1000 price=10 promo=0
""", "Probe risk, sold-out, and competition thresholds at equality.")

add("13_edge_zero_neg_extremes", "boundary",
    """
INIT budget=0 capacity=1 weather=0 competition=100
BOOK id=z1 name=Zero genre=folk fee=0 draw=0
RUN tickets=0 price=0 promo=0
REPORT
BOOK id=bad name=Bad genre=rock fee=-1 draw=10
UPDATE id=z1 fee=-5
INIT budget=-10 capacity=1 weather=50 competition=50
REPORT mode=summary
""", "Zero-valued inputs plus rejected negatives and recovery.")

add("14_edge_single_and_ties", "boundary",
    """
INIT budget=100 capacity=50 weather=50 competition=50
BOOK id=one name=Only genre=rock fee=1 draw=10
REPORT mode=lineup sort=score
REPORT mode=leaderboard limit=1
UPDATE id=one status=inactive
REPORT mode=leaderboard
UPDATE id=one status=active
BOOK id=two name=Twin genre=pop fee=1 draw=10
REPORT mode=leaderboard limit=2
ROLLBACK steps=2
REPORT mode=lineup sort=name
""", "Single performer, score ties, and a two-step rollback.")

add("15_cf_early_exits", "control_flow",
    """
INIT budget=100 capacity=10 weather=50 competition=50
REPORT
QUIT
BOOK id=never name=Ghost genre=rock fee=1 draw=1
REPORT mode=lineup
""", "QUIT short-circuits all later input and exits cleanly.")

add("16_cf_loop_continue_break", "control_flow",
    """
INIT budget=50000 capacity=600 weather=60 competition=25

NOT_A_COMMAND
BOOK id=l1 name=Loop genre=rock fee=1000 draw=300
REPORT mode=leaderboard limit=0
RUN tickets=400 price=25 promo=10
REPORT mode=lineup sort=unknown
UPDATE id=absent draw=999
REMOVE id=l1
BOOK id=l2 name=Last genre=folk fee=800 draw=400
RUN tickets=500 price=30 promo=0
REPORT mode=lineup
EXIT
""", "Invalid branches continue the loop before valid recovery commands.")

add("17_err_syntax_args", "error_handling",
    """
INIT budget=100000 capacity=1000 weather=50 competition=50
BOGUS
BOOK id=x name=Ex
BOOK id=x name=Ex genre=rock fee=abc draw=10
BOOK id=x name=Ex genre=metal fee=10 draw=10
BOOK id=x name=Ex genre=rock fee=10 draw=10 extra=1
UPDATE id=x fee=4
BOOK id=x name=Ex genre=rock fee=10 draw=100
UPDATE id=x fee=12&
RUN tickets=-5 price=10 promo=0
REPORT mode=unknown
REPORT mode=lineup sort=alphabetical
REPORT mode=lineup limit=999
REPORT
""", "Malformed commands, keys, numerics, and report vocabularies.")

add("18_err_domain_recovery", "error_handling",
    """
REPORT
BOOK id=d0 name=Early genre=rock fee=1 draw=1
INIT budget=120000 capacity=900 weather=40 competition=60
BOOK id=d1 name=Dawn genre=pop fee=2000 draw=500
BOOK id=d1 name=Dusk genre=rock fee=9000 draw=800
REMOVE id=ghost
UPDATE id=d1 status=retired
UPDATE id=d1 fee=0
RUN tickets=0 price=0 promo=0
REMOVE id=d1
RUN tickets=100 price=20 promo=0
ROLLBACK steps=99
BOOK id=d2 name=Drift genre=jazz fee=300 draw=200
REPORT mode=lineup
ROLLBACK steps=1
REPORT
""", "Domain errors after valid state, then clean recovery and rollback.")

scale = ["INIT budget=900000 capacity=5000 weather=60 competition=30"]
ids = []
for i in range(45):
    artist_id = f"s{i:02d}"
    ids.append(artist_id)
    scale.append(f"BOOK id={artist_id} name=S{ i } genre={GENRES[i % 6]} "
                 f"fee={(i * 137) % 2500} draw={(i * 211) % 5000}")
while len(scale) < 599:
    roll = RNG.randrange(100)
    if roll < 46:
        scale.append(f"RUN tickets={RNG.randint(100, 5000)} price={RNG.randint(10, 90)} "
                     f"promo={RNG.randint(0, 240)}")
    elif roll < 62:
        chosen = RNG.choice(ids)
        scale.append(f"UPDATE id={chosen} fee={RNG.randint(0, 4000)} draw={RNG.randint(0, 6000)}")
    elif roll < 75:
        scale.append("REPORT")
    elif roll < 87:
        scale.append(f"REPORT mode=lineup sort={RNG.choice(['name', 'fee', 'draw', 'score'])} "
                     f"limit={RNG.randint(1, 12)}")
    elif roll < 96:
        scale.append(f"REPORT mode=leaderboard limit={RNG.randint(1, 15)}")
    else:
        scale.append("ROLLBACK steps=1")
scale.append("REPORT mode=journal limit=12")
add("19_stress_scale", "stress", "\n".join(scale), "Six hundred mixed commands at lineup scale.")

churn = ["INIT budget=750000 capacity=1200 weather=55 competition=35"]
for i in range(83):
    artist_id = f"c{i:02d}"
    churn.append(f"BOOK id={artist_id} name=Churn{i} genre={GENRES[i % 6]} "
                 f"fee={(i * 91) % 1800} draw={(i * 173) % 4200}")
    churn.append(f"RUN tickets={300 + (i * 37) % 900} price={25 + i % 40} promo={i % 80}")
    churn.append(f"UPDATE id={artist_id} fee={(i * 57) % 1200} draw={(i * 109) % 3600}")
    churn.append(f"REPORT mode=lineup genre={GENRES[i % 6]} sort=draw limit=2")
    churn.append(f"REMOVE id={artist_id}")
    churn.append("ROLLBACK steps=1")
churn.append("REPORT mode=leaderboard limit=8")
churn.append("REPORT")
add("20_stress_adversarial_churn", "stress", "\n".join(churn),
    "Interleaved create/run/update/remove/rollback/query cycles.")

CASES_DIR.mkdir(parents=True, exist_ok=True)
for case in CASES:
    path = CASES_DIR / f"{case['id']}.in"
    path.write_text(case["text"], encoding="utf-8")
manifest = {
    "schema_version": "2.0",
    "task_id": "p089_festival_planner",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": [],
}
for case in CASES:
    manifest["cases"].append({
        "id": case["id"],
        "tag": case["tag"],
        "in_file": f"cases/{case['id']}.in",
        "out_file": f"cases/{case['id']}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": case["description"],
    })
(BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(CASES)} cases")
