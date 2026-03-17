#include <vector>
#include <fstream>
#include <iostream>
#include <string>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <utility>
#include <algorithm>

#include "../lib/Instruments.h"
#include "../lib/Pattern.h"
#include "../lib/Parser.h"
#include "../lib/Effects.h"

int16_t FloatToInt16(float x) {
    x = std::max(-1.0f, std::min(1.0f, x));
    return int16_t(x * 32767.0f);
}

void WriteToWav(const std::string& filename,
                const std::vector<float>& data) {
    std::ofstream f(filename, std::ios::binary);
    uint32_t num_samples = data.size();
    uint32_t subchunk2_size = num_samples * sizeof(int16_t);

    WavHeader header;
    memcpy(header.riff, "RIFF", 4);
    header.chunk_size = 36 + subchunk2_size;

    memcpy(header.wave, "WAVE", 4);
    memcpy(header.fmt, "fmt ", 4);

    header.fmt_chunk_size = 16;
    header.compression_code = 1;
    header.number_of_channels = 1;
    header.sample_rate = kSamplingRate;
    header.bits_per_sample = 16;

    header.block_align = header.number_of_channels * header.bits_per_sample / 8;
    header.bytes_per_second = header.sample_rate * header.block_align;

    memcpy(header.data, "data", 4);
    header.data_size = data.size() * sizeof(int16_t);
    
    f.write(reinterpret_cast<char*>(&header), sizeof(header));

    for (float sample : data) {
        int16_t samp = FloatToInt16(sample);
        f.write((char*)&samp, sizeof(int16_t));
    }
    f.close();
}

int main() {
    Parser parser;
    std::string file_path = "";
    std::cout << "Enter path to .txt composition\n";
    std::cin >> file_path;
    std::cout << '\n';
    parser.Parse(file_path);

    int bpm = parser.GetBPM();

#ifdef DEBUG
    std::cout << "Parsed BPM = " << bpm << "\n\n";
    
    const std::unordered_map<std::string, Pattern*> patterns = parser.GetPatterns();
    for (const std::pair<std::string, Pattern*> pat : patterns) {
        std::cout << "=== PATTERN: " << pat.first << " ===\n";
        pat.second->Debug();
        std::cout << "\n";
    }
#endif
    std::vector<Note> notes;

    parser.GetPatterns().find("main")->second->GenerateNote(notes, 0);
    std::cout << "Note size = " << notes.size() << '\n';
    SampleEverything(bpm, kSamplingRate, notes);

    int total_samples = 0;
    for (auto& n : notes) {
        total_samples = std::max(total_samples, n.start_samples + n.duration_samples + (int)n.instrument->GetRelease());
    }
    std::cout << "Total samples = " << total_samples << '\n';
    std::vector<float> main_timeline(total_samples, 0.0f);
    
    std::vector<Instrument*> instruments;
    for (std::pair<std::string, Instrument*> p : parser.GetInstruments()) {
        instruments.push_back(p.second);
    }

    std::vector<float> buf(total_samples, 0.0f);
    std::vector<float> rendered;

    // рендеринг
    for (Instrument* inst : instruments) {
        
        buf.assign(total_samples, 0.0f);

        for (Note& n : notes) {
            if (n.instrument != inst) continue;

            rendered = inst->Render(n, kSamplingRate);

            for (int i = 0; i < n.duration_samples + n.instrument->GetRelease(); i++)
                buf[n.start_samples + i] += rendered[i];
        }

        inst->EffectRender(buf, kSamplingRate);

        for (int i = 0; i < total_samples; i++)
            main_timeline[i] += buf[i];
    }


    WriteToWav("../bin/compose.wav", main_timeline);

    for (std::pair<std::string, Pattern*> p : parser.GetPatterns()) {
        delete p.second;
    }

    for (std::pair<std::string, Instrument*> p : parser.GetInstruments()) {
        delete p.second;
    }

    std::cout << "Done: " << total_samples << " samples\n";
    return 0;
}


/*
class A {
public:
    A() : mas_(new int[100]) {
        if (mas_) {
            for (int i = 0; i < 100; ++i) {
                mas_[i] = i;
            }
        }
    }

    ~A() {
        if (mas_) {
            delete mas_;
        }
    }

    A(const A& for_cpy) {
        mas_ = new int[100];
        for (int i = 0; i < 100; ++i) {
            mas_[i] = for_cpy.mas_[i];
        }
    }

    A& operator=(const A& a) {
        if (this != &a) {
            mas_ = new int[100];
            for (int i = 0; i < 100; ++i) {
                mas_[i] = a.mas_[i];
            }
        }

        return *this;
    }

private:
    int* mas_;
};
*/