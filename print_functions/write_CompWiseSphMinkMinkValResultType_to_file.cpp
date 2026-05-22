#include "write_helpers.h"

void write_CompWiseSphMinkMinkValResultType_to_file(const CalcOptions& CO,
                                                    const CompWiseSphMinkMinkValResultType& sphmink, bool append)
{
    std::filesystem::create_directories(CO.outfoldername);
    std::string filename = CO.outfoldername + "/msm_ql";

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
        wfile << std::setw(sw) << "#2 q(0)";
        wfile << std::setw(sw) << "#3 w(0)";
        wfile << std::setw(sw) << "#4 q(1)";
        wfile << std::setw(sw) << "#5 w(1)";
        wfile << std::setw(sw) << "#6 q(2)";
        wfile << std::setw(sw) << "#7 w(2)";
        wfile << std::setw(sw) << "#8 q(3)";
        wfile << std::setw(sw) << "#9 w(3)";
        wfile << std::setw(sw) << "#10 q(4)";
        wfile << std::setw(sw) << "#11 w(4)";
        wfile << std::setw(sw) << "#12 q(5)";
        wfile << std::setw(sw) << "#13 w(5)";
        wfile << std::setw(sw) << "#14 q(6)";
        wfile << std::setw(sw) << "#15 w(6)";
        wfile << std::setw(sw) << "#16 q(7)";
        wfile << std::setw(sw) << "#17 w(7)";
        wfile << std::setw(sw) << "#18 q(8)";
        wfile << std::setw(sw) << "#19 w(8)";
        wfile << std::setw(sw) << "#20 Keywords";
        wfile << std::endl;
    }

    auto print = [](auto& wf, const SphMinkMinkValResultType& wl, int s)
    {
        for (unsigned int i = 0; i < 9; i++)
        {
            if (is_nan(wl.result_.ql.at(i)))
                wf << std::setw(s) << "ERROR";
            else
                wf << std::setw(s) << wl.result_.ql.at(i);
            if (is_nan(wl.result_.wl.at(i)))
                wf << std::setw(s) << "ERROR";
            else
                wf << std::setw(s) << wl.result_.wl.at(i);
        }
    };

    write_map_to_stream(wfile, sphmink, sw, print);
    wfile.close();
}
