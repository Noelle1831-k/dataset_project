#include "app.hpp"

static string pad3(int value) {
    char buf[8];
    snprintf(buf, sizeof(buf), "%03d", value);
    return string(buf);
}

string fmt_time(int ms, bool comma) {
    int hours = ms / 3600000;
    int minutes = (ms % 3600000) / 60000;
    int seconds = (ms % 60000) / 1000;
    int millis = ms % 1000;
    char buf[32];
    snprintf(buf, sizeof(buf), "%02d:%02d:%02d%s", hours, minutes, seconds, comma ? "," : ".");
    return string(buf) + pad3(millis);
}

vector<string> run_stats(AppState &state, const vector<string> &args) {
    if (args.size() != 1) {
        return err_line("ARGC");
    }
    if (!valid_id(args[0])) {
        return err_line("BAD_ID");
    }
    Video *video = lookup(state, args[0]);
    if (video == NULL) {
        return err_line("NO_VIDEO");
    }
    vector<Cue *> cues = video->sorted_cues();
    int n = (int)cues.size();
    int translated = 0;
    int chars = 0;
    int dur_sum = 0;
    int risk_sum = 0;
    vector<int> durs;
    for (int i = 0; i < n; i += 1) {
        Cue *cue = cues[i];
        if (cue->status != "raw") {
            translated += 1;
        }
        chars += cue_chars(*cue);
        int dur = cue->duration();
        dur_sum += dur;
        durs.push_back(dur);
        risk_sum += cue_risk(*cue);
    }
    int coverage = 0;
    int mean = 0;
    int median = 0;
    if (n > 0) {
        coverage = translated * 10000 / n;
        mean = dur_sum / n;
        sort(durs.begin(), durs.end());
        median = durs[(n - 1) / 2];
    }
    vector<string> lines;
    lines.push_back("STATS " + video->vid + " cues=" + to_string(n) + " translated=" + to_string(translated) +
                    " coverage_bp=" + to_string(coverage) + " chars=" + to_string(chars) +
                    " mean_ms=" + to_string(mean) + " median_ms=" + to_string(median) +
                    " min_start=" + to_string(video->span_start()) + " max_end=" + to_string(video->span_end()) +
                    " risk=" + to_string(risk_sum));
    return lines;
}

vector<string> run_export(AppState &state, const vector<string> &args) {
    if (args.size() != 2) {
        return err_line("ARGC");
    }
    if (!valid_id(args[0])) {
        return err_line("BAD_ID");
    }
    Video *video = lookup(state, args[0]);
    if (video == NULL) {
        return err_line("NO_VIDEO");
    }
    string fmt = args[1];
    if (fmt != "srt" && fmt != "vtt" && fmt != "txt") {
        return err_line("FORMAT");
    }
    vector<Cue *> cues = video->sorted_cues();
    vector<string> lines;
    lines.push_back("EXPORT " + video->vid + " " + fmt + " " + to_string((int)cues.size()));
    if (fmt == "vtt") {
        lines.push_back("WEBVTT");
        lines.push_back("");
    }
    for (size_t i = 0; i < cues.size(); i += 1) {
        Cue *cue = cues[i];
        string text = cue->current_text();
        if (fmt == "srt") {
            lines.push_back(to_string((int)i + 1));
            lines.push_back(fmt_time(cue->start, true) + " --> " + fmt_time(cue->end, true));
            lines.push_back(text);
            lines.push_back("");
        } else if (fmt == "vtt") {
            lines.push_back(fmt_time(cue->start, false) + " --> " + fmt_time(cue->end, false));
            lines.push_back(text);
            lines.push_back("");
        } else {
            lines.push_back(to_string((int)i + 1) + " [" + fmt_time(cue->start, false) + " --> " +
                            fmt_time(cue->end, false) + "] " + text);
        }
    }
    return lines;
}
