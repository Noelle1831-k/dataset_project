import json, os, random

R = random.Random(2026)
OUT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(OUT, "cases")
os.makedirs(CASES, exist_ok=True)
cases = []

def emit(name, tag, lines, desc):
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    with open(os.path.join(CASES, name + ".in"), "w") as fh:
        fh.write(text)
    cases.append({"id": name, "tag": tag, "in_file": "cases/%s.in" % name,
                  "out_file": "cases/%s.out" % name,
                  "expected_exit_code": 0, "timeout_ms": 2000, "description": desc})

NEED = ["UNDO"]
def need(txt):
    miss = [c for c in NEED if c not in txt]
    assert not miss, "missing %s" % miss

SMOKE1 = ["ADD t1 c2 1 100","ADD t6 c5 2 10","SCORE t1","SCORE t6","STATS","DEL t6","UNDO","STATS","RANK 1","QUIT"]
SMOKE2 = ["ADD a1 sv1 3 50","UPDATE a1 4 60","TAG a1 mal","TAG a1 troj","SCORE a1","DEL a1","UNDO","SCORE a1","RANK 3","STATS","QUIT"]
svs = [1,1,2,2,3,3,4,4,5,5]
cfs = [100,0,50,0,50,100,0,0,100,20]
F1 = ["ADD x%d k%d %d %d" % (i, i % 3, svs[i], cfs[i]) for i in range(10)]
F1 += ["TAG x0 t0","TAG x0 t0","TAG x1 t_bad","SCORE x0","RANK 4","RANK 5","BATCH rise k0 7","UNDO","BATCH fall k2 9","UNDO","STATS","QUIT"]
FMED = ["ADD m0 c0 2 30","ADD m1 c0 2 30","ADD m2 c0 2 30","ADD m3 c1 2 30"] + ["ADD m%d d%d 1 100" % (i, i % 2) for i in range(4, 10)]
FMED += ["SCORE m0","SCORE m1","SCORE m2","BATCH rise c1 5","SCORE m3","UNDO","RANK 2","RANK 3","DEL m3","UNDO","RANK 3","STATS","UNDO","STATS","QUIT"]
FCAP = ["ADD w0 cap 5 10"] + ["UPDATE w0 5 9"] * 10 + ["SCORE w0","UPDATE w0 5 0","BATCH rise cap 3","BATCH rise cap 100","SCORE w0","UNDO","SCORE w0","UNDO","SCORE w0","STATS","QUIT"]
TIES = ["ADD a9 s 3 50","ADD a1 s 3 50","ADD a0 s 3 50","ADD b2 t 3 50","ADD B4 t 3 50","RANK 3","RANK 4","RANK 1","BATCH fall s 20","SCORE B4","UNDO","STATS","QUIT"]
EMPTY = ["RANK 1","","   ","\t"] + ["STATS"] + ["  ADD q1 z 1 88  "] + ["UNDO","UNDO","RANK 1","SCORE q1","STATS","QUIT"]
THR = ["ADD h0 z 3 40","SCORE h0","ADD h1 z 1 55","SCORE h1","ADD h2 y 1 54","SCORE h2"] + ["ADD r%d y %d 100" % (i, i) for i in range(1, 6)]
THR += ["SCORE r1","SCORE r2","SCORE r3","SCORE r4","SCORE r5","ADD r5 y 3 95","SCORE r5","RANK 5","RANK 1","BATCH rise y 2","UNDO","STATS","QUIT"]
ZN = ["ADD n0 q 1 100","ADD z0 q 5 0","ADD z1 q 5 0"] + ["ADD z%d q 5 0" % i for i in range(2, 6)]
ZN += ["SCORE z0","SCORE z1","BATCH fall q 50","STATS","UNDO","BATCH fall zz 1","RANK 4","QUIT"]
SGL = ["ADD one s1 4 70"] + ["ADD two s1 4 70","ADD three s1 4 70","SCORE one","SCORE two","SCORE three","RANK 4","DEL one","UNDO","STATS","UPDATE two 4 70","SCORE two","QUIT"]
EARLY = []
for k in range(4):
    EARLY.append("ADD g%d p 3 %d" % (k, 20))
for k in range(8):
    EARLY.append(["UNDO","DEL g0","UPDATE g1 2 30","TAG g1 t%d" % k,"BATCH rise p 4","ADD g3 p 1 50","RANK 2","STATS"][k])
EARLY += ["DEL g3","SCORE g0"]
BYSRC = ["ADD q0 src 1 0"] + ["ADD q%d src 3 %d" % (i, i % 3) for i in range(1, 8)] + ["ADD q8 other 3 50"] + ["SCORE q0","SCORE q1"]
for adv in range(24):
    BYSRC.append(["ADD w1 w 1 40","UPDATE w1 3 70","DEL w1","UNDO","RANK 3","ADD w1 w 2 10","UPDATE w1 5 9"][adv % 7])
BYSRC += ["RANK 3","DEL w1","BATCH rise src 2","UNDO","UNDO","BATCH rise src 3","STATS","UNDO","BATCH rise other 4","SCORE w1","BATCH fall other 9","BATCH rise src 1","QUIT"]
ERR = ["BADCMD zz","ADD","ADD a","ADD a b 3","ADD a b 3 40 50","ADD a b x 4","ADD a b 3 y","ADD a b 7 10","ADD a b 0 10","ADD a b 3 101","ADD a b 3 -5","ADD a1 b1 2 50","ADD a1 b1 2 50"]
ERR += ["DEL","DEL nope","UPDATE a1","UPDATE a1 1","UPDATE a1 6 20","UPDATE zz 3 20","TAG a1","TAG a1 Bad","TAG a1 1x","TAG a1 a_very_long_tag_name_here","TAG zz ok","RANK","RANK 0","RANK 9","RANK z","SCORE","SCORE zz","BATCH","BATCH zip a1 3","BATCH rise a1 0","BATCH rise a1 -3","BATCH rise a1 x"]
ERR += ["UNDO","SCORE a1","RANK 2","ADD a2 b1 4 60","SCORE a2","STATS","QUIT"]
REC = ["ADD b1 bee 3 10","ADD b2 bee 4 20","ADD a1 aye 5 30"]
REC += ["BATCH rise bee 4","BATCH fall aye 3","BATCH fall zz 1","UNDO","SCORE b2","ADD b1 ace 2 5","SCORE b1","STATS","BATCH rise bee 50","RANK 1","QUIT"]
STRESS = ["ADD cid%d c%d %d %d" % (i, i // 2, R.randint(1, 5), R.choice([0, 10, 20, 30, 40, 50, 80, 100])) for i in range(400)]
OP = ["ADD","UPDATE","BATCH","RANK","STATS","UNDO","DEL","TAG","SCORE","TAG","RANK"]
for k in range(380):
    o = R.choice(OP)
    tgt = "cid%d" % R.randint(0, 420)
    if o == "ADD":
        STRESS.append("ADD cid%d c%d %d %d" % (R.randint(400, 600), R.randint(0, 9), R.randint(1, 5), R.randint(0, 100)))
    elif o == "UPDATE":
        STRESS.append("UPDATE %s %d %d" % (tgt, R.randint(1, 5), R.choice([0, 10, 20, 30, 40, 50, 80, 100])))
    elif o == "BATCH":
        STRESS.append("BATCH %s c%d %d" % (R.choice(["rise","fall"]), R.randint(0, 9), R.choice([1, 3, 5, 7, 9, 10])))
    elif o == "RANK":
        STRESS.append("RANK %d" % R.randint(1, 5))
    elif o == "STATS":
        STRESS.append("STATS")
    elif o == "UNDO":
        STRESS.append("UNDO")
    elif o == "DEL":
        STRESS.append("DEL %s" % tgt)
    elif o == "TAG":
        STRESS.append("TAG %s k%d" % (tgt, R.randint(0, 9)))
    else:
        STRESS.append("SCORE %s" % tgt)
STRESS += ["STATS","RANK 4","QUIT"]

ADV = ["ADD p%d pit%d %d %d" % (i, i % 4, R.randint(1, 5), R.randint(0, 100)) for i in range(6)]
for k in range(600):
    s = k % 11
    t = "p%d" % R.randint(0, 8)
    if s == 0:
        ADV.append("ADD p%s adv%d %d %d" % (R.randint(6, 9), k, R.randint(1, 5), R.randint(0, 100)))
    elif s == 1:
        ADV.append("UPDATE %s %d %d" % (t, R.randint(1, 5), R.choice([0, 10, 20, 30, 40, 50, 80, 100])))
    elif s == 2:
        ADV.append("DEL " + t)
    elif s == 3:
        ADV.append("UNDO")
    elif s == 4:
        ADV.append("RANK " + str(R.randint(1, 5)))
    elif s == 5:
        ADV.append("BATCH rise pit%d %d" % (R.randint(0, 4), R.randint(1, 15)))
    elif s == 6:
        ADV.append("DEL adv%d" % R.randint(0, 9))
    elif s == 7:
        ADV.append("ADD adv6 pit1 2 33")
    elif s == 8:
        ADV.append("SCORE " + t)
    elif s == 9:
        ADV.append("TAG %s g%d" % (t, R.randint(0, 3)))
    else:
        ADV.append("STATS")
ADV += ["STATS","RANK 5","UNDO"]

K = [5, 3, 4, 4, 7, 4, 6, 6, 3, 3, 3, 5, 3, 3, 8, 3, 4, 6, 6, 7]
N = ["01_smoke_basic","02_smoke_workflow","03_func_scoring_tiers","04_func_rank_ties","05_func_batch_undo",
     "06_func_rank_pull_fwd","07_func_del_undo_churn","08_func_faithful_feats","09_func_per_src_compute_risk",
     "10_func_undo_order_stable","11_edge_empty","12_edge_thresholds","13_edge_zero_neg_extremes",
     "14_edge_single_and_ties","15_cf_early_exits","16_cf_loop_continue_break",
     "17_err_syntax_args","18_err_domain_recovery","19_stress_scale","20_stress_adversarial_churn"]
TAGS = ["smoke","smoke","functional","functional","functional","functional","functional","functional","functional",
        "functional","boundary","boundary","boundary","boundary","control_flow","control_flow","error_handling",
        "error_handling","stress","stress"]
DESCS = ["minimal add and query","update, tag, delete, undo and rank","scoring and level tiers",
         "ranking tie-break by id","batch confidence change and undo","rank filtering by severity",
         "delete then undo restores event","faithful feature computation across commands",
         "per-source shared campaign amplification","undo keeps deterministic ordering",
         "empty and whitespace-only input","threshold sweeps around levels and severity bounds",
         "zero and extreme values","single event and identical ties","early exits and guard chains",
         "loop continue/break and batch loops","syntax and argument errors","domain errors then recovery",
         "large workload of ~780 commands","adversarial interleaved churn"]
BODIES = [SMOKE1, SMOKE2, F1, TIES, FMED, F1, EARLY, REC, BYSRC, FCAP, EMPTY, THR, ZN, SGL, EARLY, BYSRC, ERR, REC, STRESS, ADV]
for idx in range(len(N)):
    body = BODIES[idx]
    if idx == 5:
        body = F1 + ["RANK 3","RANK 5","DEL m3","UNDO","RANK 3","STATS","BATCH fall c0 7","RANK 2","QUIT"]
    need("\n".join(body))
    emit(N[idx], TAGS[idx], body, DESCS[idx])

manifest = {"schema_version": "2.0", "task_id": "p011_cyberdefender", "default_timeout_ms": 2000,
            "float_tol": None, "cases": cases}
with open(os.path.join(OUT, "manifest.json"), "w") as fh:
    json.dump(manifest, fh, indent=2)
print("cases", len(cases))
