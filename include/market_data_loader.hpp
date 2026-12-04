#pragma once

#include "market_data.hpp"

#include <string>

namespace yubi {

class MarketDataLoader {
public:
    static MarketDataSnapshot load_from_file(
        const std::string& file_path
    );
};

}