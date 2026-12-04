//
// Created by soham on 12/3/2026.
//

#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <format>
#include <string_view>
#include <meta>

#include <dwhbll/stl_ext/result.h>
#include <modeparse_err.h>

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
        static constexpr std::size_t size = sizeof(std::uint32_t) * 4;

        uint32_t A, B, C, D;

        FGuid() : A(0), B(0), C(0), D(0) {
        }

        FGuid(uint32_t v) : A(v), B(v), C(v), D(v) {
        }

        FGuid(uint32_t a, uint32_t b, uint32_t c, uint32_t d) : A(a), B(b), C(c), D(d) {
        }

        [[nodiscard]] static auto from_hex(std::string_view hex)
            -> dwhbll::stl_ext::Result<FGuid, error::Errors>;

        [[nodiscard]] static auto from_bytes(std::span<std::uint8_t>& bytes)
            -> dwhbll::stl_ext::Result<FGuid, error::Errors>;

        [[nodiscard]] static auto random() -> FGuid;

        bool operator==(const FGuid &rhs) const {
            return A == rhs.A && B == rhs.B && C == rhs.C && D == rhs.D;
        };
        bool operator!=(const FGuid &rhs) const { return !(*this == rhs); };
    };
}

template<>
struct std::formatter<modelparse::objects::FGuid, char> {
    EGuidFormats fmt = DigitsWithHyphensInBraces; // default for "{}"

    constexpr auto parse(std::format_parse_context &ctx) {
        auto it = ctx.begin();
        auto end = std::ranges::find(it, ctx.end(), '}');
        std::string_view spec(it, end);

        if (spec.empty()) return end;

        template for (constexpr auto e: std::define_static_array(std::meta::enumerators_of(^^EGuidFormats))) {
            if (spec == std::meta::identifier_of(e)) {
                fmt = [:e:];
                return end;
            }
        }
        throw std::format_error("unknown EGuidFormats");

        return ctx.begin();
    }

    auto format(const modelparse::objects::FGuid &g, auto &ctx) const {
        switch (fmt) {
            case Short:
                    return std::format_to(ctx.out(), "{}","{Short printing isnt implemented}");
            case Base36Encoded:
                    return std::format_to(ctx.out(), "{}","{Base36Encoded printing isnt implemented}");
            case Digits:
                return std::format_to(ctx.out(), "{:08X}{:08X}{:08X}{:08X}", g.A, g.B, g.C, g.D);
            case DigitsWithHyphens:
                return std::format_to(ctx.out(), "{:08X}-{:04X}-{:04X}-{:04X}-{:04X}{:08X}",
                                      g.A, g.B >> 16, g.B & 0xFFFF, g.C >> 16, g.C & 0xFFFF, g.D);
            case DigitsWithHyphensInBraces:
                return std::format_to(ctx.out(), "{{{:08X}-{:04X}-{:04X}-{:04X}-{:04X}{:08X}}}",
                                      g.A, g.B >> 16, g.B & 0xFFFF, g.C >> 16, g.C & 0xFFFF, g.D);
            case DigitsWithHyphensInParentheses:
                return std::format_to(ctx.out(), "({:08X}-{:04X}-{:04X}-{:04X}-{:04X}{:08X})",
                                      g.A, g.B >> 16, g.B & 0xFFFF, g.C >> 16, g.C & 0xFFFF, g.D);
            case HexValuesInBraces:
                return std::format_to(ctx.out(),
                                      "{{0x{:08X},0x{:04X},0x{:04X},{{0x{:02X},0x{:02X},0x{:02X},0x{:02X},0x{:02X},0x{:02X},0x{:02X},0x{:02X}}}}}",
                                      g.A, g.B >> 16, g.B & 0xFFFF,
                                      g.C >> 24, (g.C >> 16) & 0xFF, (g.C >> 8) & 0xFF, g.C & 0xFF,
                                      g.D >> 24, (g.D >> 16) & 0xFF, (g.D >> 8) & 0xFF, g.D & 0xFF);
            case UniqueObjectGuid:
                return std::format_to(ctx.out(), "{:08X}-{:08X}-{:08X}-{:08X}", g.A, g.B, g.C, g.D);
            default: // Short, Base36Encoded: not implemented yet
                throw std::format_error("FGuid format not implemented");
        }
    }
};


//TODO: create a formatter
