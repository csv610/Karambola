#include "write_helpers.h"

void write_CompWiseTensor4MinkValResultType_to_file(const CalcOptions& CO, const CompWiseTensor4MinkValResultType& w)
{
    if (w.size() == 0)
        return;
    auto it = w.begin();
    std::string name = it->second.name_;
    if (!CO.get_compute(name) && !CO.get_force(name))
        return;

    std::filesystem::create_directories(CO.outfoldername);
    std::string filename = CO.outfoldername + "/" + name + "_eigval";

    std::ofstream wfile(filename);
    int sw = 20;
    wfile.precision(12);

    wfile << "#";
    wfile << std::setw(sw - 1) << "#1 label";
    wfile << std::setw(sw) << "#2 ev0";
    wfile << std::setw(sw) << "#3 ev1";
    wfile << std::setw(sw) << "#4 ev2";
    wfile << std::setw(sw) << "#5 ev3";
    wfile << std::setw(sw) << "#6 ev4";
    wfile << std::setw(sw) << "#7 ev5";
    wfile << std::setw(sw) << "#8 name";
    wfile << std::setw(sw) << "#9 keywords";
    wfile << std::endl;

    auto print = [](auto& wf, const Tensor4MinkValResultType& wl, int s)
    {
        std::vector<double> ev = eigenvalues(wl.result_);
        for (unsigned int m = 0; m < ev.size(); m++)
        {
            if (is_nan(ev.at(m)))
                wf << std::setw(s) << "ERROR";
            else
                wf << std::setw(s) << ev.at(m);
        }
    };

    write_map_to_stream(wfile, w, sw, print);
    wfile.close();
}
