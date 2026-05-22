#ifndef WRITE_HELPERS_H
#define WRITE_HELPERS_H

#include <filesystem>
#include <fstream>
#include "print_explanations.h"
#include "write_functions.h"

template <typename MAP, typename PRINT_VALUES>
void write_map_to_stream(std::ofstream& wfile, const MAP& w, int sw, PRINT_VALUES&& print_values)
{
    for (const auto& entry : w)
    {
        int label = static_cast<int>(entry.first);
        const auto& w_labeled = entry.second;

        if (label == -300)
            wfile << std::setw(sw) << "ALL";
        else
            wfile << std::setw(sw) << label;

        print_values(wfile, w_labeled, sw);

        wfile << std::setw(sw) << w_labeled.name_;
        for (const auto& kw : w_labeled.keywords_)
            wfile << std::setw(sw) << kw << " ";
        wfile << std::endl;
    }
}

#endif
