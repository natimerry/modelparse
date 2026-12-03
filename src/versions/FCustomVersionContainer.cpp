#include "../../include/versions/FCustomVersionContainer.h"

#include <versions/FCustomVersionContainer.h>

#include "../../dwhbll/include/dwhbll/files/parse_utils.h"


FCustomVersionContainer::FCustomVersionContainer(std::span<dwhbll::sanify::u8> bytes,
                                                 ECustomVersionSerializationFormat format) {
    switch (format) {
        case ECustomVersionSerializationFormat::Optimized:
            const auto count = static_cast<std::int32_t>(read_u32_le(bytes));
            if (count > 0 && static_cast<std::size_t>(count) > bytes.size() / 20)
                throw std::runtime_error("truncated custom version array");

            for (std::int32_t i = 0; i < count; ++i) {
                objects::FGuid key{bytes};
                const auto version = static_cast<std::int32_t>(read_u32_le(bytes));
                versions.emplace_back(key, version);
            }
            break;

        case ECustomVersionSerializationFormat::Enums:
        case ECustomVersionSerializationFormat::Guids:

            // TODO: deprecated anyways

        default:
            unreachable;
    }
}
