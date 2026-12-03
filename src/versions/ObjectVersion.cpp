// SPDX-License-Identifier: Apache-2.0
// C++ port of CUE4Parse/UE4/Versions/ObjectVersion.cs from CUE4Parse (099b91b).

#include <versions/ObjectVersion.h>

#if __cpp_impl_reflection >= 202506L
#include <meta>
#include <type_traits>
#endif

namespace modelparse::versions {

namespace {

template <typename Version>
std::string version_name(typename Version::self_storage_t number) {
#if __cpp_impl_reflection >= 202506L
    constexpr auto context = std::meta::access_context::current();
    template for (constexpr auto member : std::define_static_array(
                      std::meta::members_of(^^Version, context))) {
        if constexpr (std::meta::is_variable(member)) {
            if constexpr (std::is_same_v<std::remove_cvref_t<decltype([:member:])>,
                                        typename Version::ct>) {
                if (number == [:member:].discriminant()) {
                    return std::string(std::meta::identifier_of(member));
                }
            }
        }
    }
#endif
    return std::to_string(number);
}

} // namespace

std::string FPackageFileVersion::to_string() const {
    if (file_version_ue5 >= static_cast<std::int32_t>(
            EUnrealEngineObjectUE5Version::INITIAL_VERSION.discriminant())) {
        return version_name<EUnrealEngineObjectUE5Version>(file_version_ue5);
    }
    if (file_version_ue4 >= EUnrealEngineObjectUE4Version::OLDEST_LOADABLE_PACKAGE.discriminant()) {
        return version_name<EUnrealEngineObjectUE4Version>(file_version_ue4);
    }
    return version_name<EUnrealEngineObjectUE3Version>(file_version_ue3);
}

} // namespace modelparse::versions
