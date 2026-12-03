#include <vector>

#include "FCustomVersion.h"


enum class ECustomVersionSerializationFormat  {
    Unknown,
    Guids,
    Enums,
    Optimized,

    Latest = Optimized // should be changed
};
namespace modelparse::serialisation {
    struct FCustomVersionContainer {
    public:
        std::vector<FCustomVersion> versions;

        template<std::ranges::input_range R>
            requires std::convertible_to<
                std::ranges::range_reference_t<R>,
                FCustomVersion>
        explicit FCustomVersionContainer(R &&range)
            : versions(std::from_range, range) {
        }

        FCustomVersionContainer(std::span<dwhbll::sanify::u8> bytes, ECustomVersionSerializationFormat format);
    };
}
