#include "scoreparser.h"
#include <sstream>
#include <algorithm>
#include <cctype>
void ScoreParser::trim(std::string& s) {
    while (!s.empty() && (s.front()==' '||s.front()=='\t'||s.front()=='\r'))
        s.erase(s.begin());
    while (!s.empty() && (s.back()==' '||s.back()=='\t'||s.back()=='\r'))
        s.pop_back();
}
int ScoreParser::shortMs()     const { return 60000 / result.bpm / 2; }
int ScoreParser::longMs()      const { return 60000 / result.bpm;     }
int ScoreParser::shortRestMs() const { return shortMs(); }
int ScoreParser::longRestMs()  const { return longMs();  }
int ScoreParser::xlongRestMs() const { return 60000 / result.bpm * 2; }
int ScoreParser::toMidi(char prefix, int degree, int acc) {
    static const int SEMI[8] = { -1, 0, 2, 4, 5, 7, 9, 11 };
    if (degree < 1 || degree > 7) return 0;
    int octave = 4;
    char p = (char)toupper(prefix);
    if      (p == 'X') octave = 2;
    else if (p == 'L') octave = 3;
    else if (p == 'M') octave = 4;
    else if (p == 'H') octave = 5;
    else if (p == 'T') octave = 6;
    int midi = 12 * (octave + 1) + SEMI[degree] + acc;
    return std::max(21, std::min(108, midi));
}
bool ScoreParser::parse(const std::string& input) {
    result = Score{};
    std::istringstream iss(input);
    std::string line;
    while (std::getline(iss, line)) {
        trim(line);
        if (line.empty() || line[0] == '#') continue;
        std::string up = line;
        std::transform(up.begin(), up.end(), up.begin(), ::toupper);
        auto sw = [&](const std::string& pfx) {
            return up.size() >= pfx.size() && up.substr(0, pfx.size()) == pfx;
        };
        if (sw("TITLE=")) {
            result.title = line.substr(6); trim(result.title); continue;
        }
        if (sw("BPM=") || sw("TEMPO=")) {
            auto eq = line.find('=');
            try { result.bpm = std::max(20, std::min(400, std::stoi(line.substr(eq+1)))); }
            catch (...) {}
            continue;
        }
        if (sw("TIMBRE=")) {
            std::string v = up.substr(7);
            if      (v == "STRINGS")    result.timbre = Timbre::STRINGS;
            else if (v == "FLUTE")      result.timbre = Timbre::FLUTE;
            else if (v == "GUITAR")     result.timbre = Timbre::GUITAR;
            else if (v == "VIBRAPHONE") result.timbre = Timbre::VIBRAPHONE;
            else                        result.timbre = Timbre::PIANO;
            continue;
        }
    }
    int curDurMs = shortMs();
    std::istringstream ss(input);
    std::string tok;
    while (ss >> tok) {
        if (tok.empty()) continue;
        if (tok[0] == '#') { std::getline(ss, line); continue; }
        if (tok.find('=') != std::string::npos) continue;
        std::string up = tok;
        std::transform(up.begin(), up.end(), up.begin(), ::toupper);
        if (up == "0")          { curDurMs = shortMs();  continue; }
        if (up == "300")        { curDurMs = longMs();   continue; }
        if (up == "700")        { result.events.push_back({0, shortRestMs(), 0, false}); continue; }
        if (up == "PAUSE")      { result.events.push_back({0, longRestMs(),  0, false}); continue; }
        if (up == "LONG_PAUSE") { result.events.push_back({0, xlongRestMs(), 0, false}); continue; }
        if (up == "2")          { result.events.push_back({0, longMs()*2,    0, false}); continue; }
        int  i = 0, len = (int)tok.size();
        char prefix = 'M';
        char f = (char)toupper(tok[0]);
        if (f=='X'||f=='L'||f=='M'||f=='H'||f=='T') { prefix=f; i=1; }
        if (i >= len) continue;
        char dc = tok[i];
        if (dc < '1' || dc > '7') continue;
        int degree = dc - '0'; i++;
        int acc = 0;
        if (i < len) {
            if      (tok[i] == '#') { acc =  1; i++; }
            else if (tok[i] == 'b') { acc = -1; i++; }
        }
        int midi = toMidi(prefix, degree, acc);
        if (midi <= 0) continue;
        int vel = (curDurMs >= longMs()) ? 90 : 82;
        result.events.push_back({midi, curDurMs, vel, false});
    }
    return !result.events.empty();
}
