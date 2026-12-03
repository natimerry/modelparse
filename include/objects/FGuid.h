//
// Created by soham on 12/3/2026.
//

#ifndef MODELPARSE_FGUID_H
#define MODELPARSE_FGUID_H
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>


enum EGuidFormats {
    Digits, // "00000000000000000000000000000000"
    DigitsWithHyphens, // 00000000-0000-0000-0000-000000000000
    DigitsWithHyphensInBraces, // {00000000-0000-0000-0000-000000000000}
    DigitsWithHyphensInParentheses, // (00000000-0000-0000-0000-000000000000)
    HexValuesInBraces, // {0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}}
    UniqueObjectGuid, // 00000000-00000000-00000000-00000000
    Short, // AQsMCQ0PAAUKCgQEBAgADQ
    Base36Encoded, // 1DPF6ARFCM4XH5RMWPU8TGR0J
};

namespace modelparse::objects {
    struct FGuid {
    public:
        std::size_t size = sizeof(uint32_t) * 4;

        uint32_t A, B, C, D;

        FGuid() : A(0), B(0), C(0), D(0) {
        }

        FGuid(uint32_t v) : A(v), B(v), C(v), D(v) {
        }

        FGuid(uint32_t a, uint32_t b, uint32_t c, uint32_t d) : A(a), B(b), C(c), D(d) {
        }

        FGuid(std::string hexstring);

        FGuid(std::span<uint8_t> &bytes);

        auto random() -> FGuid;

        bool operator==(const FGuid &rhs) const {
            return A == other.A && B == other.B && C == other.C && D == other.D;
        };
        bool operator!=(const FGuid &rhs) const { return !(this == rhs); };
    };
}

#endif //MODELPARSE_FGUID_H
