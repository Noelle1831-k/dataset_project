#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Repository &repository, Journal &journal)
    : repository_(repository), journal_(journal) {}

string OperationEngine::registerSeries(const string &ident, const string &name,
                                       const string &group) {
    if (repository_.contains(ident)) {
        throw ProtocolError("DUP_ID");
    }
    Series series = buildSeries(ident, name, group);
    journal_.record(repository_.snapshot());
    repository_.add(series);
    return "OK REGISTER id=" + ident + " n=0 rev=" +
           to_string(repository_.revision());
}

string OperationEngine::appendValue(const string &ident, i64 value) {
    Series *series = repository_.find(ident);
    if (series == nullptr) {
        throw ProtocolError("NOT_FOUND");
    }
    if (series->samples.size() >= 64) {
        throw ProtocolError("LIMIT");
    }
    journal_.record(repository_.snapshot());
    appendSample(*series, value);
    repository_.commit();
    i64 total = 0;
    for (i64 sample : series->samples) {
        total += sample;
    }
    return "OK APPEND id=" + ident + " n=" + to_string(series->samples.size()) +
           " sum=" + to_string(total);
}

string OperationEngine::updateValue(const string &ident, i64 index, i64 value) {
    Series *series = repository_.find(ident);
    if (series == nullptr) {
        throw ProtocolError("NOT_FOUND");
    }
    if (index < 0 || index >= static_cast<i64>(series->samples.size())) {
        throw ProtocolError("INDEX");
    }
    journal_.record(repository_.snapshot());
    replaceSample(*series, static_cast<size_t>(index), value);
    repository_.commit();
    return "OK UPDATE id=" + ident + " index=" + to_string(index) +
           " value=" + to_string(value) + " n=" +
           to_string(series->samples.size());
}

string OperationEngine::removeSeries(const string &ident) {
    if (!repository_.contains(ident)) {
        throw ProtocolError("NOT_FOUND");
    }
    journal_.record(repository_.snapshot());
    repository_.remove(ident);
    return "OK REMOVE id=" + ident + " rev=" +
           to_string(repository_.revision());
}

string OperationEngine::rollback(i64 requested) {
    if (journal_.depth() == 0) {
        throw ProtocolError("NO_HISTORY");
    }
    i64 applied = journal_.undo(repository_, requested);
    return "OK ROLLBACK steps=" + to_string(requested) +
           " applied=" + to_string(applied) + " rev=" +
           to_string(repository_.revision());
}

Series *OperationEngine::find(const string &ident) {
    return repository_.find(ident);
}

const Series *OperationEngine::find(const string &ident) const {
    return repository_.find(ident);
}

vector<Series> OperationEngine::all() const {
    return repository_.all();
}

i64 OperationEngine::revision() const {
    return repository_.revision();
}

size_t OperationEngine::historyDepth() const {
    return journal_.depth();
}
