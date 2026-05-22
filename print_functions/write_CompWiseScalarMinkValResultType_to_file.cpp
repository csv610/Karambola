#include "write_helpers.h"

void write_CompWiseScalarMinkValResultType_to_file(const CalcOptions& CO, const CompWiseScalarMinkValResultType& w000,
                                                   const CompWiseScalarMinkValResultType& w100,
                                                   const CompWiseScalarMinkValResultType& w200,
                                                   const CompWiseScalarMinkValResultType& w300, bool append)
{
    std::filesystem::create_directories(CO.outfoldername);
    std::string filename = CO.outfoldername + "/w000_w100_w200_w300";

    std::ofstream wfile;
    if (append)
        wfile.open(filename, std::ios::out | std::ios::app);
    else
        wfile.open(filename);

    int sw = 20;
    wfile.precision(12);

    if (!append)
    {
        print_explanations(wfile, CO.infilename);
        wfile << "#" << std::endl << "#";
        wfile << std::setw(sw - 1) << "#1 label";
        wfile << std::setw(sw) << "#2 w";
        wfile << std::setw(sw) << "#3 name";
        wfile << std::setw(sw) << "#4 Keywords";
        wfile << std::endl;
    }

    auto print = [&](auto& wf, const ScalarMinkValResultType& wl, int s)
    {
        if (is_nan(wl.result_))
            wf << std::setw(s) << "ERROR";
        else
            wf << std::setw(s) << wl.result_;
    };

    write_map_to_stream(wfile, w000, sw, print);
    write_map_to_stream(wfile, w100, sw, print);
    write_map_to_stream(wfile, w200, sw, print);
    write_map_to_stream(wfile, w300, sw, print);
    wfile.close();
}
