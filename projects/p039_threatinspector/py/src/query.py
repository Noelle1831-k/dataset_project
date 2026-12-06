"""Filtering, scanning and listing queries over the artifact registry."""

import parser
import ranking


def cmd_scan(tokens, st):
    if not parser.validate_arity(tokens, 2):
        return parser.error_line("ARG_COUNT")
    fid = parser.parse_id(tokens[1])
    if fid is None:
        return parser.error_line("BAD_ID")
    rec = st.get(fid)
    if rec is None:
        return parser.error_line("NOT_FOUND")
    threat = ranking.threat_of(rec)
    return ["SCAN " + fid + " " + str(threat) + " " +
            ranking.verdict_of(threat) + " " + ranking.action_of(threat)]


def selected_ids(st, cls_token, min_score):
    result = []
    for fid in st.sorted_ids():
        rec = st.get(fid)
        if cls_token != "ALL" and rec.cls != cls_token:
            continue
        if rec.score < min_score:
            continue
        result.append(rec)
    return result


def cmd_list(tokens, st):
    if not parser.validate_arity(tokens, 3):
        return parser.error_line("ARG_COUNT")
    cls_token = tokens[1]
    if cls_token != "ALL" and parser.parse_class(cls_token) is None:
        return parser.error_line("BAD_CLASS")
    min_score = parser.parse_int(tokens[2], 0, 100)
    if min_score is None:
        return parser.error_line("BAD_INT")
    rows = selected_ids(st, cls_token, min_score)
    if not rows:
        return ["EMPTY"]
    lines = []
    for rec in rows:
        lines.append("ITEM " + rec.fid + " " + rec.name + " " +
                     str(rec.score) + " " + rec.cls + " " +
                     str(rec.flags) + " " + str(ranking.threat_of(rec)))
    return lines
