#include <random>
#include <objects/FGuid.h>
#include <dwhbll/files/parse_utils.h>

#include "../../dwhbll/include/dwhbll/files/parse_utils.h"
#include "../../dwhbll/include/dwhbll/files/filejar/file.h"
#include "../../dwhbll/include/dwhbll/sanify/coroutines.h"

modelparse::objects::FGuid::FGuid(std::string hexstring) {

    const auto parse_hex = [hexstring](int pos, int n, uint32_t &ptr) {
        const auto part = std::string_view{hexstring}.substr(pos,n);
        const auto end = part.data() + part.size();
        const auto [next, error] = std::from_chars(part.data(), end, ptr, 16);
        if (error != std::errc{} || next != end)
            throw std::invalid_argument("invalid hex digits");
    };

    parse_hex(0,8,this->A);
    parse_hex(8,8,this->B);
    parse_hex(16,8,this->C);
    parse_hex(24,8,this->D);
}

modelparse::objects::FGuid::FGuid(std::span<uint8_t>& bytes) {

    this->A = dwhbll::files::read_u32_le(bytes);
    this->B = dwhbll::files::read_u32_le(bytes);
    this->C = dwhbll::files::read_u32_le(bytes);
    this->D = dwhbll::files::read_u32_le(bytes);
}

auto modelparse::objects::FGuid::random() -> FGuid {
    std::mt19937 rng{std::random_device{}()};
    auto A = rng();
    auto B = rng();
    auto C = rng();
    auto D = rng();
    return FGuid(A, B, C, D);
}
