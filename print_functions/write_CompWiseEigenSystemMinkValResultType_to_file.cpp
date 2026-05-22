#include "write_helpers.h"

void write_CompWiseEigenSystemMinkValResultType_to_file(const CalcOptions& CO,
                                                        const CompWiseEigenSystemMinkValResultType& w_eigsys,
                                                        bool append)
{
    if (w_eigsys.size() == 0)
        return;
    auto it = w_eigsys.begin();
    std::string filename = CO.outfoldername + "/" + it->second.name_;
    std::string w_name = it->second.name_.substr(0, 4);

    if (!CO.get_compute(w_name) && !CO.get_force(w_name))
        return;

    std::filesystem::create_directories(CO.outfoldername);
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
        wfile << std::setw(sw) << "#2 EVal1";
        wfile << std::setw(sw) << "#3 EVec1[x]";
        wfile << std::setw(sw) << "#4 EVec1[y]";
        wfile << std::setw(sw) << "#5 EVec1[z]";
        wfile << std::setw(sw) << "#6 EVal2";
        wfile << std::setw(sw) << "#7 EVec2[x]";
        wfile << std::setw(sw) << "#8 EVec2[y]";
        wfile << std::setw(sw) << "#9 EVec2[z]";
        wfile << std::setw(sw) << "#10 EVal3";
        wfile << std::setw(sw) << "#11 EVec3[x]";
        wfile << std::setw(sw) << "#12 EVec3[y]";
        wfile << std::setw(sw) << "#13 EVec3[z]";
        wfile << std::setw(sw) << "#14 name";
        wfile << std::setw(sw) << "#15 Keywords";
        wfile << std::endl;
    }

    auto print = [](auto& wf, const EigenSystemMinkValResultType& wl, int s)
    {
        for (unsigned int m = 0; m < 3; m++)
        {
            wf << std::setw(s) << wl.result_.eigen_values[m];
            for (unsigned int n = 0; n < 3; n++)
            {
                if (is_nan(wl.result_.eigen_vectors[m][n]))
                    wf << std::setw(s) << "ERROR";
                else
                    wf << std::setw(s) << wl.result_.eigen_vectors[m][n];
            }
        }
    };

    write_map_to_stream(wfile, w_eigsys, sw, print);
    wfile.close();
}
