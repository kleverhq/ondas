#ifndef ONDAS_CADENCE_VALUE_H
#define ONDAS_CADENCE_VALUE_H
#include <cstring>
#include <stdexcept>
#include <string>

namespace ondas_cadence_value {
constexpr int string_format = 5;
constexpr int quoted_byte_escapes = 0x200;

// SHM and VWDB use this transport for quoted strings. The decoded bytes
// still need the common ASCII check.
inline std::string decode_quoted(const char *text) {
    auto require = [](bool ok) {
        if (!ok) throw std::runtime_error("invalid quoted string transport");
    };
    require(text != nullptr);
    const size_t size = std::strlen(text);
    require(size >= 2 && text[0] == '"' && text[size - 1] == '"');
    std::string result;
    for (size_t i = 1; i < size - 1; ++i) {
        unsigned char byte = text[i];
        if (byte != '\\') {
            require(byte >= 0x20 && byte <= 0x7e && byte != '"');
        } else {
            require(++i < size - 1);
            switch (text[i]) {
                case '"': byte = '"'; break;
                case '\\': byte = '\\'; break;
                case 'n': byte = '\n'; break;
                case 't': byte = '\t'; break;
                case '0': byte = '\0'; break;
                case 'x': {
                    require(i + 2 < size - 1);
                    auto hex = [](unsigned char digit) -> int {
                        if (digit >= '0' && digit <= '9') return digit - '0';
                        if (digit >= 'A' && digit <= 'F') return digit - 'A' + 10;
                        if (digit >= 'a' && digit <= 'f') return digit - 'a' + 10;
                        return -1;
                    };
                    const int high = hex(text[i + 1]), low = hex(text[i + 2]);
                    require(high >= 0 && low >= 0);
                    byte = static_cast<unsigned char>((high << 4) | low);
                    i += 2;
                    break;
                }
                default: require(false);
            }
        }
        result.push_back(static_cast<char>(byte));
    }
    return result;
}
}
#endif
