#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &reg, Journal &jr)
    : registry(reg), journal(jr) {}

vector<string> OperationEngine::apply_register(const Fields &fields) {
    if (!lex_only_keys(fields, {"id", "modality", "region", "quality"})) {
        return {"ERR SYNTAX"};
    }
    string ident;
    if (!lex_decode_id(fields.at("id"), ident) ||
        !dom_has(MODALITIES, fields.at("modality")) ||
        !dom_has(REGIONS, fields.at("region"))) {
        return {"ERR ARG"};
    }
    i64 quality = 0;
    if (!lex_decode_uint(fields.at("quality"), quality)) {
        return {"ERR ARG"};
    }
    if (quality > 100) {
        return {"ERR RANGE"};
    }
    if (registry.has(ident)) {
        return {"ERR DUPLICATE"};
    }
    journal.record(registry);
    registry.add(dom_make_study(ident, fields.at("modality"),
                                fields.at("region"), quality));
    return {"OK REGISTER id=" + ident};
}

vector<string> OperationEngine::apply_find(const Fields &fields) {
    if (!lex_only_keys(fields, {"id", "type", "size", "confidence"})) {
        return {"ERR SYNTAX"};
    }
    string ident;
    if (!lex_decode_id(fields.at("id"), ident) ||
        !dom_has(LESION_TYPES, fields.at("type"))) {
        return {"ERR ARG"};
    }
    i64 size = 0;
    i64 confidence = 0;
    if (!lex_decode_uint(fields.at("size"), size) ||
        !lex_decode_uint(fields.at("confidence"), confidence)) {
        return {"ERR ARG"};
    }
    if (size < 1 || size > 200 || confidence > 10000) {
        return {"ERR RANGE"};
    }
    Study *study = registry.get(ident);
    if (study == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    if (study->lesions.size() >= 24) {
        return {"ERR LIMIT"};
    }
    journal.record(registry);
    Lesion lesion;
    lesion.kind = fields.at("type");
    lesion.size = size;
    lesion.confidence = confidence;
    study->lesions.push_back(lesion);
    study->analyzed = false;
    i64 score = dom_score(*study);
    return {"OK FIND id=" + ident + " lesions=" +
            to_string(study->lesions.size()) + " score=" + to_string(score) +
            " grade=" + dom_grade(score)};
}

vector<string> OperationEngine::apply_analyze(const Fields &fields) {
    if (!lex_only_keys(fields, {"id"})) {
        return {"ERR SYNTAX"};
    }
    string ident;
    if (!lex_decode_id(fields.at("id"), ident)) {
        return {"ERR ARG"};
    }
    Study *study = registry.get(ident);
    if (study == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    journal.record(registry);
    study->analyzed = true;
    i64 score = dom_score(*study);
    return {"OK ANALYZE id=" + ident + " lesions=" +
            to_string(study->lesions.size()) + " score=" + to_string(score) +
            " grade=" + dom_grade(score) + " alerts=" + dom_alerts(*study)};
}

vector<string> OperationEngine::apply_remove(const Fields &fields) {
    if (!lex_only_keys(fields, {"id"})) {
        return {"ERR SYNTAX"};
    }
    string ident;
    if (!lex_decode_id(fields.at("id"), ident)) {
        return {"ERR ARG"};
    }
    if (!registry.has(ident)) {
        return {"ERR NOT_FOUND"};
    }
    journal.record(registry);
    registry.remove(ident);
    return {"OK REMOVE id=" + ident + " remaining=" + to_string(registry.count())};
}
