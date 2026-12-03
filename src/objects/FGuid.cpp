#include <random>
#include <objects/FGuid.h>

modelparse::objects::FGuid::FGuid(std::string hexstring) {

    const auto parse_hex = [](int pos, int n, uint32_t &ptr) {
        const auto part = std::string_view{hexString}.substr(pos,n);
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
    this->A = read_u32(bytes);
    this->B = read_u32(bytes);
    this->C = read_u32(bytes);
    this->D = read_u32(bytes);
}

auto modelparse::objects::FGuid::random() -> FGuid {
    std::mt19937 rng{std::random_device{}()};
    this->A = rng();
    this->A = rng();
    this->B = rng();
    this->C = rng();
    this->D = rng();
}
