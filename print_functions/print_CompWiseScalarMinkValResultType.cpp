#include <iostream>
#include "print_functions.h"

void print_CompWiseScalarMinkValResultType(CompWiseScalarMinkValResultType w)
{
    for (auto& [label, wl] : w)
    {
        std::cout << "label " << label << " : " << wl.name_ << " = " << wl.result_ << std::endl;
    }
    std::cout << std::endl;
}
