#include "write_helpers.h"

void write_CompWiseVectorMinkValResultType_to_file(const CalcOptions& CO, const CompWiseVectorMinkValResultType& w010,
                                                   const CompWiseVectorMinkValResultType& w110,
                                                   const CompWiseVectorMinkValResultType& w210,
                                                   const CompWiseVectorMinkValResultType& w310, bool append)
{
    std::filesystem::create_directories(CO.outfoldername);
    std::string filename = CO.outfoldername + "/w010_w110_w210_w310";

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
        wfile << std::setw(sw) << "#2 v[x]";
        wfile << std::setw(sw) << "#3 v[y]";
        wfile << std::setw(sw) << "#4 v[z]";
        wfile << std::setw(sw) << "#5 name";
        wfile << std::setw(sw) << "#6 Keywords";
        wfile << std::endl;
    }

    auto print = [](auto& wf, const VectorMinkValResultType& wl, int s)
    {
        for (unsigned int i = 0; i < 3; i++)
        {
            if (is_nan(wl.result_[i]))
                wf << std::setw(s) << "ERROR";
            else
                wf << std::setw(s) << wl.result_[i];
        }
    };

    write_map_to_stream(wfile, w010, sw, print);
    write_map_to_stream(wfile, w110, sw, print);
    write_map_to_stream(wfile, w210, sw, print);
    write_map_to_stream(wfile, w310, sw, print);
    wfile.close();
}
