#pragma once
#include <string>
#include <vector>
enum class Timbre {
    PIANO      = 0,
    STRINGS    = 48,
    FLUTE      = 73,
    GUITAR     = 25,
    VIBRAPHONE = 11,
};
struct MusicEvent {
    int  note;      // MIDI 编号（21-108），0 = 休止符
    int  duration;  // 持续毫秒
    int  velocity;
    bool dotted;    // 保留字段
};
struct Score {
    std::string             title  = "未命名";
    std::string             keyStr = "C";
    int                     bpm    = 120;
    Timbre                  timbre = Timbre::PIANO;
    std::vector<MusicEvent> events;
};
class ScoreParser {
public:
    Score result;
    bool parse(const std::string& input);
private:
    int shortMs()  const;   // "0"   → 八分音符
    int longMs()   const;   // "300" → 四分音符
    int shortRestMs() const;// "700" → 八分休止
    int longRestMs()  const;// PAUSE → 四分休止
    int xlongRestMs() const;// LONG_PAUSE → 二分休止// 前缀字符 + 简谱度数(1-7) + 变音 → MIDI 编号
    static int toMidi(char prefix, int degree, int acc);
    static void trim(std::string& s);
};
