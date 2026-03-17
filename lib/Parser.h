#include <vector>
#include <string>
#include <fstream>
#include <cstdint>
#include <unordered_map>

#include "Instruments.h"
#include "Effects.h"
#include "Pattern.h"

class Parser {
public:
    void Parse(const std::string& file_name);

    int GetBPM() const;
    const std::unordered_map<std::string, Pattern*>& GetPatterns() const { return patterns_; }
    const std::unordered_map<std::string, Instrument*>& GetInstruments() const { return instruments_; }

private:
    int bpm_;
    std::unordered_map<std::string, Pattern*> patterns_;
    std::unordered_map<std::string, Instrument*> instruments_;

    std::string DeleteSpaces(const std::string& line);

    Effect* ParseEffect(const std::string& line);
    void ParseInstrument(std::fstream& file, std::string& readed);
    void ParsePattern(std::fstream& file, std::string& readed);

    Effect* AddEffect(const std::string& name, const std::unordered_map<std::string, std::string>& parameters);
};