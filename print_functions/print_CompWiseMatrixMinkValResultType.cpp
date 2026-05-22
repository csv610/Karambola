#include <iomanip>
#include <iostream>
#include "print_functions.h"

void print_CompWiseMatrixMinkValResultType(CompWiseMatrixMinkValResultType w)
{
    int sw = 12;
    std::cout.precision(5);
    for (auto& [label, wl] : w)
    {
        std::cout << std::setw(6) << "label " << std::setw(4) << label << std::setw(3) << " : " << std::setw(4)
                  << wl.name_ << std::setw(4) << " =  ";
        std::cout << std::setw(sw) << wl.result_(0, 0) << std::setw(sw) << wl.result_(0, 1) << std::setw(sw)
                  << wl.result_(0, 2);
        std::cout << std::endl;
        std::cout << std::setw(21) << " ";
        std::cout << std::setw(sw) << wl.result_(1, 0) << std::setw(sw) << wl.result_(1, 1) << std::setw(sw)
                  << wl.result_(1, 2);
        std::cout << std::endl;
        std::cout << std::setw(21) << " ";
        std::cout << std::setw(sw) << wl.result_(2, 0) << std::setw(sw) << wl.result_(2, 1) << std::setw(sw)
                  << wl.result_(2, 2);
        std::cout << std::endl;
    }
    std::cout << std::endl << std::endl;
}
