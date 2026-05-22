#include "write_helpers.h"

void write_CompWiseTensor3MinkValResultType_to_file(const CalcOptions& CO, const CompWiseTensor3MinkValResultType& w)
{
    if (w.size() == 0)
        return;
    auto it = w.begin();
    std::string name = it->second.name_;
    if (!CO.get_compute(name) && !CO.get_force(name))
        return;

    std::filesystem::create_directories(CO.outfoldername);
    std::string filename = CO.outfoldername + "/" + name;

    std::ofstream wfile(filename);
    int sw = 20;
    wfile.precision(12);

    wfile << "#";
    wfile << std::setw(sw - 1) << "#1 label";
    wfile << std::setw(sw) << "#2  m(0,0,0)";
    wfile << std::setw(sw) << "#3  m(0,0,1)";
    wfile << std::setw(sw) << "#4  m(0,0,2)";
    wfile << std::setw(sw) << "#5  m(0,1,0)";
    wfile << std::setw(sw) << "#6  m(0,1,1)";
    wfile << std::setw(sw) << "#7  m(0,1,2)";
    wfile << std::setw(sw) << "#8  m(0,2,0)";
    wfile << std::setw(sw) << "#9  m(0,2,1)";
    wfile << std::setw(sw) << "#10 m(0,2,2)";
    wfile << std::setw(sw) << "#11 m(1,0,0)";
    wfile << std::setw(sw) << "#12 m(1,0,1)";
    wfile << std::setw(sw) << "#13 m(1,0,2)";
    wfile << std::setw(sw) << "#14 m(1,1,0)";
    wfile << std::setw(sw) << "#15 m(1,1,1)";
    wfile << std::setw(sw) << "#16 m(1,1,2)";
    wfile << std::setw(sw) << "#17 m(1,2,0)";
    wfile << std::setw(sw) << "#18 m(1,2,1)";
    wfile << std::setw(sw) << "#19 m(1,2,2)";
    wfile << std::setw(sw) << "#20 m(2,0,0)";
    wfile << std::setw(sw) << "#21 m(2,0,1)";
    wfile << std::setw(sw) << "#22 m(2,0,2)";
    wfile << std::setw(sw) << "#23 m(2,1,0)";
    wfile << std::setw(sw) << "#24 m(2,1,1)";
    wfile << std::setw(sw) << "#25 m(2,1,2)";
    wfile << std::setw(sw) << "#26 m(2,2,0)";
    wfile << std::setw(sw) << "#27 m(2,2,1)";
    wfile << std::setw(sw) << "#28 m(2,2,2)";
    wfile << std::setw(sw) << "#29 name";
    wfile << std::setw(sw) << "#30 Keywords";
    wfile << std::endl;

    auto print = [](auto& wf, const Tensor3MinkValResultType& wl, int s)
    {
        for (unsigned int m = 0; m < 3; m++)
            for (unsigned int n = 0; n < 3; n++)
                for (unsigned int p = 0; p < 3; p++)
                {
                    if (is_nan(wl.result_(m, n, p)))
                        wf << std::setw(s) << "ERROR";
                    else
                        wf << std::setw(s) << wl.result_(m, n, p);
                }
    };

    write_map_to_stream(wfile, w, sw, print);
    wfile.close();
}
