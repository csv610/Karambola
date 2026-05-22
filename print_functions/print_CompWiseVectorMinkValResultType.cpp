#include <iostream>
#include "print_functions.h"

void print_CompWiseVectorMinkValResultType(CompWiseVectorMinkValResultType w)
{
    for (auto& [label, wl] : w)
    {
        std::cout << "label " << label << " : " << wl.name_ << " = ( " << wl.result_[0] << " , " << wl.result_[1]
                  << " , " << wl.result_[2] << " )" << std::endl;
    }
    std::cout << std::endl;
}
