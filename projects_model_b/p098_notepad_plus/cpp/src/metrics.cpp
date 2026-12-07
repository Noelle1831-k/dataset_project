#include "common.hpp"

namespace engine {

static i64 median_lower(std::vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    return values[(values.size() - 1) / 2];
}

static i64 percentile_p90(std::vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    std::size_t index = static_cast<std::size_t>((9 * static_cast<i64>(values.size()) + 9) / 10 - 1);
    return values[index];
}

std::vector<std::string> met_global(const Registry &registry) {
    std::vector<Document> docs = registry.ordered();
    i64 chars = 0;
    i64 words = 0;
    std::vector<i64> values;
    for (const Document &doc : docs) {
        chars += dom_chars(doc);
        words += dom_words(doc);
        values.push_back(dom_chars(doc));
    }
    i64 mean = docs.empty() ? 0 : chars / static_cast<i64>(docs.size());
    std::string top = "-";
    if (!docs.empty()) {
        const Document *best = &docs.front();
        for (const Document &doc : docs) {
            if (dom_score(doc) > dom_score(*best) ||
                (dom_score(doc) == dom_score(*best) && doc.id < best->id)) {
                best = &doc;
            }
        }
        top = best->id;
    }
    std::ostringstream out;
    out << "OK REPORT docs=" << docs.size() << " active=" << registry.active_count()
        << " archived=" << registry.archived_count() << " chars=" << chars
        << " words=" << words << " mean=" << mean << " median=" << median_lower(values)
        << " p90=" << percentile_p90(values) << " top=" << top;
    return {out.str()};
}

std::vector<std::string> met_document(const Document &doc, const JournalLog &journal) {
    std::ostringstream out;
    out << "OK REPORT id=" << doc.id << " chars=" << dom_chars(doc)
        << " words=" << dom_words(doc) << " lines=" << dom_lines(doc)
        << " score=" << dom_score(doc) << " rev=" << doc.revision
        << " history=" << journal.history(doc.id);
    return {out.str()};
}

OpResult met_report(const Registry &registry, const JournalLog &journal, const Args &args) {
    if (!lex_clean_keys(args, {"id"})) {
        return err_result("ARG");
    }
    if (args.values.find("id") != args.values.end()) {
        const Document *doc = registry.get(args.values.at("id"));
        if (doc == nullptr) {
            return err_result("NOT_FOUND");
        }
        return ok_result(met_document(*doc, journal));
    }
    return ok_result(met_global(registry));
}

}  // namespace engine
