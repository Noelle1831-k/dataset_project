#include "common.hpp"

using namespace std;
using namespace engine;

vector<Document> engine::select_documents(const vector<Document>& documents,
                                           const optional<string>& lang,
                                           const optional<string>& grade) {
    vector<Document> selected;
    for (const Document& document : documents) {
        if (lang.has_value() && document.lang != lang.value()) continue;
        if (grade.has_value() && document.grade != grade.value()) continue;
        selected.push_back(document);
    }
    return selected;
}

vector<Document> engine::rank_documents(vector<Document> documents) {
    sort(documents.begin(), documents.end(), [](const Document& left, const Document& right) {
        if (left.score != right.score) return left.score > right.score;
        return left.ident < right.ident;
    });
    return documents;
}

vector<Document> engine::take_top(vector<Document> documents, int limit) {
    if (limit <= 0) return {};
    if (static_cast<int>(documents.size()) > limit) {
        documents.resize(static_cast<size_t>(limit));
    }
    return documents;
}
