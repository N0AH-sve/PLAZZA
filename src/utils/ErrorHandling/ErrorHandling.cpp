#include "ErrorHandling.hpp"

#include <array>
#include <cstdlib>
#include <iterator>
#include <optional>
#include <string>

namespace plazza::utils {

bool isUnsignedFloat(const std::string& str, float* flt) {
    try {
        size_t idx = 0;
        *flt = std::stof(str, &idx);
        return idx == str.length() && *flt >= 0.0F;
    } catch (...) {
        return false;
    }
}

bool isUnsignedInt(const std::string& str, std::size_t* i) {
    try {
        size_t idx = 0;
        *i = std::stoll(str, &idx);
        return idx == str.length() && *i >= 0L;
    } catch (...) {
        return false;
    }
}

std::optional<programArgv> ErrorHandling::check_argument(const int argc,
                                                         char** argv) {
    std::optional<programArgv> prgArgv;

    if (argc != 4) {
        return std::nullopt;
    }
    const std::array<std::string, 3> av = {
        *std::next(argv, 1), *std::next(argv, 2), *std::next(argv, 3)};
    try {
        prgArgv = {0.0F, 0, 0};
        isUnsignedFloat(av.at(0), &prgArgv->multiplier);
        isUnsignedInt(av.at(1), &prgArgv->nbCook);
        isUnsignedInt(av.at(2), &prgArgv->cookingTime);
    } catch (...) {
        return std::nullopt;
    }
    return prgArgv;
}
}  // namespace plazza::utils
