#include <objects/FGuid.h>
#include <dwhbll/files/parse_utils.h>
#include <dwhbll/sanify/types.h>

#include <charconv>
#include <initializer_list>
#include <random>

using namespace dwhbll::sanify;
using namespace dwhbll::stl_ext;

namespace modelparse::objects {

auto FGuid::from_hex(std::string_view hex) -> Result<FGuid, error::Errors> {
    constexpr std::size_t digits_per_word = 8;
    FGuid guid;
    if (hex.size() < 2 * size) {
        return Err(error::Errors::PARSING_ERROR);
    }

    for (auto* word : {&guid.A, &guid.B, &guid.C, &guid.D}) {
        const auto end = hex.data() + digits_per_word;
        const auto [next, status] = std::from_chars(hex.data(), end, *word, 16);
        if (status != std::errc{} || next != end) {
            return Err(error::Errors::PARSING_ERROR);
        }
        hex.remove_prefix(digits_per_word);
    }
    return Ok(guid);
}

auto FGuid::from_bytes(std::span<std::uint8_t>& bytes) -> Result<FGuid, error::Errors> {
    if (bytes.size() < size) {
        return Err(error::Errors::PARSING_ERROR);
    }
    using dwhbll::files::read_u32_le;
    return Ok(FGuid{read_u32_le(bytes), read_u32_le(bytes),
                    read_u32_le(bytes), read_u32_le(bytes)});
}

auto FGuid::random() -> FGuid {
    std::mt19937 rng{std::random_device{}()};
    auto A = rng();
    auto B = rng();
    auto C = rng();
    auto D = rng();
    return FGuid(A, B, C, D);
}

} // namespace modelparse::objects
