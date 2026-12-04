#include <dwhbll/console/logging.h>
#include <dwhbll/files/binary_file.h>
#include <dwhbll/sanify/types.h>
#include <assets/package.h>
#include <objects/FPackageFileSummarry.h>
#include <objects/FGuid.h>

using namespace dwhbll::sanify;
using namespace dwhbll::stl_ext;

auto main(int argc, char **argv) -> int {
    dwhbll::console::setLevel(dwhbll::console::Level::TRACE);
    if (argc < 2) {
        dwhbll::console::error("Pass an asset path to {}", argv[0]);
        return 1;
    }

    std::filesystem::path x(argv[1]);
    const auto package = modelparse::assets::Package::open(x);
    if (package.is_err()) {
        dwhbll::console::error("Could not open package {} ({})", argv[1], package.unwrap_err());
        return 1;
    }

    const auto file = dwhbll::files::binary_file::open(x);
    if (file.is_err()) {
        dwhbll::console::error("Could not open {} (error {})", argv[1], file.unwrap_err());
        return 1;
    }
    auto data = file.unwrap().get_file();
    const auto file_summ = modelparse::objects::FGenerationInfo::from_bytes(data);
    if (file_summ.is_err()) {
        dwhbll::console::error("Could not read generation info ({})", file_summ.unwrap_err());
        return 1;
    }

    dwhbll::console::info("{}", file_summ.unwrap());
    auto guid = modelparse::objects::FGuid::random();

    dwhbll::console::info("{:Short}", guid);
}
