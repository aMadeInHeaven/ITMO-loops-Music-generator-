#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <cstddef>
#include <cctype>
#include <unordered_map>

#include "Instruments.h"
#include "Effects.h"
#include "Pattern.h"
#include "Parser.h"


const std::unordered_map<std::string, float> kNoteFrequencies = {
    {"C0", 16.35}, {"C#0", 17.32}, {"Db0", 17.32}, {"D0", 18.35}, {"D#0", 19.45}, {"Eb0", 19.45}, {"E0", 20.60}, {"F0", 21.83}, {"F#0", 23.12}, {"Gb0", 23.12}, {"G0", 24.50}, {"G#0", 25.96}, {"Ab0", 25.96}, {"A0", 27.50}, {"A#0", 29.14}, {"Bb0", 29.14}, {"B0", 30.87},
    {"C1", 32.70}, {"C#1", 34.65}, {"Db1", 34.65}, {"D1", 36.71}, {"D#1", 38.89}, {"Eb1", 38.89}, {"E1", 41.20}, {"F1", 43.65}, {"F#1", 46.25}, {"Gb1", 46.25}, {"G1", 49.00}, {"G#1", 51.91}, {"Ab1", 51.91}, {"A1", 55.00}, {"A#1", 58.27}, {"Bb1", 58.27}, {"B1", 61.74},
    {"C2", 65.41}, {"C#2", 69.30}, {"Db2", 69.30}, {"D2", 73.42}, {"D#2", 77.78}, {"Eb2", 77.78}, {"E2", 82.41}, {"F2", 87.31}, {"F#2", 92.50}, {"Gb2", 92.50}, {"G2", 98.00}, {"G#2", 103.83}, {"Ab2", 103.83}, {"A2", 110.00}, {"A#2", 116.54}, {"Bb2", 116.54}, {"B2", 123.47},
    {"C3", 130.81}, {"C#3", 138.59}, {"Db3", 138.59}, {"D3", 146.83}, {"D#3", 155.56}, {"Eb3", 155.56}, {"E3", 164.81}, {"F3", 174.61}, {"F#3", 185.00}, {"Gb3", 185.00}, {"G3", 196.00}, {"G#3", 207.65}, {"Ab3", 207.65}, {"A3", 220.00}, {"A#3", 233.08}, {"Bb3", 233.08}, {"B3", 246.94},
    {"C4", 261.63}, {"C#4", 277.18}, {"Db4", 277.18}, {"D4", 293.66}, {"D#4", 311.13}, {"Eb4", 311.13}, {"E4", 329.63}, {"F4", 349.23}, {"F#4", 369.99}, {"Gb4", 369.99}, {"G4", 392.00}, {"G#4", 415.30}, {"Ab4", 415.30}, {"A4", 440.00}, {"A#4", 466.16}, {"Bb4", 466.16}, {"B4", 493.88},
    {"C5", 523.25}, {"C#5", 554.37}, {"Db5", 554.37}, {"D5", 587.33}, {"D#5", 622.25}, {"Eb5", 622.25}, {"E5", 659.26}, {"F5", 698.46}, {"F#5", 739.99}, {"Gb5", 739.99}, {"G5", 783.99}, {"G#5", 830.61}, {"Ab5", 830.61}, {"A5", 880.00}, {"A#5", 932.33}, {"Bb5", 932.33}, {"B5", 987.77},
    {"C6", 1046.50}, {"C#6", 1108.73}, {"Db6", 1108.73}, {"D6", 1174.66}, {"D#6", 1244.51}, {"Eb6", 1244.51}, {"E6", 1318.51}, {"F6", 1396.91}, {"F#6", 1479.98}, {"Gb6", 1479.98}, {"G6", 1567.98}, {"G#6", 1661.22}, {"Ab6", 1661.22}, {"A6", 1760.00}, {"A#6", 1864.66}, {"Bb6", 1864.66}, {"B6", 1975.53},
    {"C7", 2093.00}, {"C#7", 2217.46}, {"Db7", 2217.46}, {"D7", 2349.32}, {"D#7", 2489.02}, {"Eb7", 2489.02}, {"E7", 2637.02}, {"F7", 2793.83}, {"F#7", 2959.96}, {"Gb7", 2959.96}, {"G7", 3135.96}, {"G#7", 3322.44}, {"Ab7", 3322.44}, {"A7", 3520.00}, {"A#7", 3729.31}, {"Bb7", 3729.31}, {"B7", 3951.07},
    {"C8", 4186.01}, {"C#8", 4434.92}, {"Db8", 4434.92}, {"D8", 4698.64}, {"D#8", 4978.03}, {"Eb8", 4978.03}, {"E8", 5274.04}, {"F8", 5587.65}, {"F#8", 5919.91}, {"Gb8", 5919.91}, {"G8", 6271.93}, {"G#8", 6644.88}, {"Ab8", 6644.88}, {"A8", 7040.00}, {"A#8", 7458.62}, {"Bb8", 7458.62}, {"B8", 7902.13}
};

float GetNoteFrequency(const std::string& note) {
    if (kNoteFrequencies.find(note) != kNoteFrequencies.end()) {
        return kNoteFrequencies.find(note)->second;
    }

    return 440.0f;
}

int Parser::GetBPM() const {
    return bpm_;
}

std::string Parser::DeleteSpaces(const std::string& line) {
    size_t line_size = line.size();
    size_t l = 0;
    size_t r = (line_size == 0 ? 0 : line_size - 1);
    
    while (l < line_size && isspace(line[l])) {
        ++l;
    }

    while (r >= l && isspace(line[r])) {
        --r;
    }

    if (r < l) {
        return "";
    }

    return line.substr(l, r-l+1);
}

Effect* Parser::ParseEffect(const std::string& line) {
    std::stringstream line_stream(line);

    std::string effect_name;
    std::string word;

    std::unordered_map<std::string, std::string> parameters;
    line_stream >> word;
    line_stream >> effect_name;

    std::string param;
    std::string value;
    size_t separator_position = -1;
    while (line_stream >> word) {
        separator_position = word.find('=');
        if (separator_position != std::string::npos) {
            param = DeleteSpaces(word.substr(0, separator_position));
            value = DeleteSpaces(word.substr(separator_position + 1));
            parameters[param] = value;
        } else {
            parameters[DeleteSpaces(word)] = "";
        }
    }

    Effect* effect = AddEffect(effect_name, parameters);
    return effect;
}

float GetValue(const std::string& key, const std::unordered_map<std::string, std::string>& parameters) {
    if (parameters.find(key) != parameters.end()) {
        return std::stof(parameters.find(key)->second);
    }
    return 1.0f;
}

Effect* Parser::AddEffect(const std::string& name, const std::unordered_map<std::string, std::string>& parameters) {
    if (name == "echo") {
        return new Echo(GetValue("delay", parameters), GetValue("decay", parameters));
    } else if (name == "gain") {
        return new Gain(GetValue("gain", parameters));
    } else if (name == "tremolo") {
        return new Tremolo(GetValue("freq", parameters), GetValue("depth", parameters));
    }

    return new Gain(1.0);
}

void Parser::ParseInstrument(std::fstream& file, std::string& readed) {
    std::stringstream line_stream(readed);

    std::string line_to_read_in;

    std::string instrument_name;
    std::string instrument_type;
    std::string word;

    line_stream >> word >> instrument_name >> instrument_type;
    float attack = 0.0f;
    float release = 0.0f;
    int loop_begin = -1;
    int loop_end = -1;
    int duty = 0;
    std::string sample_path;
    float root_frequency = 440.0f;
    std::vector<Effect*> ef;

    while (std::getline(file, line_to_read_in)) {
        line_to_read_in = DeleteSpaces(line_to_read_in);

        if (line_to_read_in.empty() || line_to_read_in[0] == '#') {
            continue;
        }

        if (line_to_read_in == "end") {
            break;
        }

        if (line_to_read_in.find("sample=") == 0) {
            sample_path = line_to_read_in.substr(7);
        } else if (line_to_read_in.find("root=") == 0) {
            std::string root_note = line_to_read_in.substr(5);
            root_frequency = GetNoteFrequency(root_note);
        } else if (line_to_read_in.find("attack=") == 0) {
            attack = std::stof(line_to_read_in.substr(7));
        } else if (line_to_read_in.find("release=") == 0) {
            release = std::stof(line_to_read_in.substr(8));
        } else if (line_to_read_in.find("effect") == 0) {
            Effect* ef_pointer = ParseEffect(line_to_read_in);
            ef.push_back(ef_pointer);
        } else if (line_to_read_in.find("loop=") == 0) {
            size_t comma = line_to_read_in.find(',');
            if (comma != std::string::npos) {
                loop_begin = std::stoi(line_to_read_in.substr(5, comma-5));
                loop_end = std::stoi(line_to_read_in.substr(comma+1));
            }
        } else if (line_to_read_in.find("duty=") == 0) {
            duty = std::stoi(line_to_read_in.substr(5));
        }
    }

    Instrument* instrument = nullptr;

    if (instrument_type == "sampler") {
        instrument = new Sampler(instrument_name, attack, release, sample_path,
                                root_frequency, loop_begin, loop_end, ef);
    } else if (instrument_type == "square") {
        instrument = new Square(instrument_name, attack, release, duty, ef);
    } else if (instrument_type == "sine") {
        instrument = new Sine(instrument_name, attack, release, ef);
    } else if (instrument_type == "triangle") {
        instrument = new Triangle(instrument_name, attack, release, ef);
    }


    if (instrument) {
        instruments_[instrument_name] = instrument;
    }

}

void Parser::ParsePattern(std::fstream& file, std::string& readed) {
    std::stringstream line_stream(readed);

    std::string line_to_read_in;

    std::string pattern_name;
    std::string word;

    int resolution = 1;
    line_stream >> word >> pattern_name >> word >> resolution;

    Pattern* pattern = new Pattern(resolution, pattern_name);

    while (std::getline(file, line_to_read_in)) {
        line_to_read_in = DeleteSpaces(line_to_read_in);

        if (line_to_read_in.empty() || line_to_read_in[0] == '#') {
            continue;
        }

        if (line_to_read_in == "end") {
            break;
        }

        if (line_to_read_in.find('@') != std::string::npos) {
            int start_units;
            std::string call;

            std::stringstream ls(line_to_read_in);
            ls >> start_units >> call;

            call = call.substr(1);

            if (patterns_.find(call) == patterns_.end())
            {
                std::cerr << "Pattern '" << call << "' used before definition\n";
                continue;
            }

            pattern->AddCall(new PatternCall(start_units, patterns_[call], pattern));
        } else {
            std::stringstream ls(line_to_read_in);

            int start_units = 0;
            std::string inst_name;
            std::string pitch = "C0";
            int duration_units = 1;
            int velocity = 0;

            ls >> start_units >> inst_name >> pitch >> duration_units >> velocity;

            if (instruments_.find(inst_name) == instruments_.end())
            {
                std::cerr << "Unknown instrument: " << inst_name << "\n";
                continue;
            }

            Note note;

            note.start_units = start_units;
            note.duration_units = duration_units;
            note.velocity = velocity;
            note.instrument = instruments_[inst_name];
            note.frequency = GetNoteFrequency(pitch);

            pattern->AddCall(new NoteCall(note, pattern));
        }
    }

    patterns_[pattern_name] = pattern;
}

void Parser::Parse(const std::string& file_name) {
    std::fstream file(file_name);
    if (!file.is_open()) {
        std::cerr << "Cannot open file: " << file_name << "\n";
        return;
    }

    std::string line;

    while (std::getline(file, line)) {
        // std::cout << "Get new line\n";
        line = DeleteSpaces(line);
        // std::cout << line << '\n';

        if (line.empty() || line[0] == '#') {
            continue;
        }

        if (line.rfind("bpm", 0) == 0) {
            std::stringstream ss(line);
            std::string word;
            ss >> word >> bpm_;
            continue;
        }

        if (line.rfind("instrument", 0) == 0) {
            ParseInstrument(file, line);
            continue;
        }

        if (line.rfind("pattern", 0) == 0) {
            ParsePattern(file, line);
            continue;
        }

        std::cerr << "Strange line: " << line << "\n";
    }

    file.close();
}