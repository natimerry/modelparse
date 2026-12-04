// SPDX-License-Identifier: Apache-2.0
// C++ port of CUE4Parse/UE4/Versions/ObjectVersion.cs from CUE4Parse (099b91b).

#include <versions/ObjectVersion.h>
#include <dwhbll/sanify/types.h>

#include <type_traits>
#include <utility>

#if __cpp_impl_reflection >= 202506L
#include <meta>
#endif

using namespace dwhbll::sanify;
using namespace dwhbll::stl_ext;

namespace modelparse::versions {

namespace {

template <typename Version>
std::string version_name(std::underlying_type_t<Version> number) {
#if __cpp_impl_reflection >= 202506L
    template for (constexpr auto member :
                  std::define_static_array(std::meta::enumerators_of(^^Version))) {
        if (number == std::to_underlying([:member:])) {
            return std::string(std::meta::identifier_of(member));
        }
    }
#endif
    return std::to_string(number);
}

} // namespace

std::string FPackageFileVersion::to_string() const {
    if (file_version_ue5 >= static_cast<std::int32_t>(
            std::to_underlying(EUnrealEngineObjectUE5Version::INITIAL_VERSION))) {
        return version_name<EUnrealEngineObjectUE5Version>(
            static_cast<std::uint32_t>(file_version_ue5));
    }
    if (file_version_ue4 >= std::to_underlying(EUnrealEngineObjectUE4Version::OLDEST_LOADABLE_PACKAGE)) {
        return version_name<EUnrealEngineObjectUE4Version>(file_version_ue4);
    }
    return version_name<EUnrealEngineObjectUE3Version>(file_version_ue3);
}

} // namespace modelparse::versions
