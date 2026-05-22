#include "write_helpers.h"

void write_CompWiseMatrixMinkValResultType_to_file(const CalcOptions& CO, const CompWiseMatrixMinkValResultType& w,
                                                   bool append)
{
    if (w.size() == 0)
        return;
    auto it = w.begin();
    std::string name = it->second.name_;
    if (!CO.get_compute(name) && !CO.get_force(name))
        return;

    std::filesystem::create_directories(CO.outfoldername);
    std::string filename = CO.outfoldername + "/" + name;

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
        wfile << std::setw(sw) << "#2 m(0,0)";
        wfile << std::setw(sw) << "#3 m(0,1)";
        wfile << std::setw(sw) << "#4 m(0,2)";
        wfile << std::setw(sw) << "#5 m(1,0)";
        wfile << std::setw(sw) << "#6 m(1,1)";
        wfile << std::setw(sw) << "#7 m(1,2)";
        wfile << std::setw(sw) << "#8 m(2,0)";
        wfile << std::setw(sw) << "#9 m(2,1)";
        wfile << std::setw(sw) << "#10 m(2,2)";
        wfile << std::setw(sw) << "#11 name";
        wfile << std::setw(sw) << "#12 Keywords";
        wfile << std::endl;
    }

    auto print = [](auto& wf, const MatrixMinkValResultType& wl, int s)
    {
        for (unsigned int m = 0; m < 3; m++)
            for (unsigned int n = 0; n < 3; n++)
            {
                if (is_nan(wl.result_(m, n)))
                    wf << std::setw(s) << "ERROR";
                else
                    wf << std::setw(s) << wl.result_(m, n);
            }
    };

    write_map_to_stream(wfile, w, sw, print);
    wfile.close();
}
