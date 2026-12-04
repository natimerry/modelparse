#include <assets/package.h>
#include <dwhbll/files/binary_file.h>
#include <dwhbll/sanify/types.h>

#include <cerrno>
#include <utility>

using namespace dwhbll::sanify;
using namespace dwhbll::stl_ext;

namespace modelparse::assets {

using dwhbll::files::binary_file;

struct Package::MappedFiles {
    binary_file uasset;
    binary_file uexp;
    binary_file ubulk;
};

auto Package::open(std::filesystem::path path) -> Result<Package, error::Errors> {
    const auto name = path.stem().string();
    const auto file_error = [](int code) {
        return code == ENOENT ? error::Errors::FILE_NOT_FOUND
                              : error::Errors::FILE_READ_ERROR;
    };

    auto uasset_file = binary_file::open(path.replace_extension(".uasset"));
    if (uasset_file.is_err())
        return Err(file_error(uasset_file.unwrap_err()));

    auto uexp_file = binary_file::open(path.replace_extension(".uexp"));
    if (uexp_file.is_err())
        return Err(file_error(uexp_file.unwrap_err()));

    if (uasset_file.unwrap().get_len() == 0 || uexp_file.unwrap().get_len() == 0)
        return Err(error::Errors::PARSING_ERROR);

    auto ubulk_file = binary_file::open(path.replace_extension(".ubulk"));
    if (ubulk_file.is_err() && ubulk_file.unwrap_err() != ENOENT)
        return Err(error::Errors::FILE_READ_ERROR);

    Package package(name);
    package.mapped_files = std::make_shared<MappedFiles>();
    auto& mapped = *package.mapped_files;
    mapped.uasset = std::move(uasset_file).unwrap();
    mapped.uexp = std::move(uexp_file).unwrap();
    package.uasset = Some(mapped.uasset.get_file());
    package.uexp = Some(mapped.uexp.get_file());

    if (ubulk_file.is_ok()) {
        mapped.ubulk = std::move(ubulk_file).unwrap();
        package.ubulk = Some(mapped.ubulk.get_file());
    }

    return Ok(std::move(package));
}

} // namespace modelparse::assets
