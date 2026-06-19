#pragma once

#include <string>

namespace atoms {

bool pubchemPruefen(const std::string& formel);

struct CurlGlobal {
    CurlGlobal();
    ~CurlGlobal();
};

} // namespace atoms
