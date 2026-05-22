#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>
#include "../karambola.h"
#include "../lib/readassimp.h"

void run_benchmark(const std::string& filename)
{
    std::cout << "Benchmarking file: " << filename << std::endl;

    Triangulation surface;
    CalcOptions CO;
    
    CO.labels_set = false;
    ReadIntoTriangulation adap1(&surface, false);
    TriangulatingPolyFileSink adap2(&adap1);

    auto start_load = std::chrono::high_resolution_clock::now();
    
    if (filename.rfind(".poly") != std::string::npos)
    {
        std::ifstream is(filename.c_str());
        parse_poly_file(&adap2, is);
    }
    else if (filename.rfind(".off") != std::string::npos || filename.rfind(".OFF") != std::string::npos)
    {
        std::ifstream is(filename.c_str());
        parse_off_file(&adap2, is);
    }
    else
    {
        parse_assimp_file(&adap2, filename);
    }

    surface.create_vertex_polygon_lookup_table();
    surface.create_polygon_polygon_lookup_table();
    auto end_load = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double> elapsed_load = end_load - start_load;
    std::cout << "  Load & Prep: " << std::fixed << std::setprecision(4) << elapsed_load.count() << "s" << std::endl;

    auto bench_functional = [&](const std::string& name) {
        auto start = std::chrono::high_resolution_clock::now();
        if (name == "w000")
            calculate_wxxx<CompWiseScalarMinkValResultType>("w000", CO, surface);
        else if (name == "w010")
            calculate_wxxx<CompWiseVectorMinkValResultType>("w010", CO, surface);
        else if (name == "w020")
        {
            auto w000 = calculate_wxxx<CompWiseScalarMinkValResultType>("w000", CO, surface);
            auto w010 = calculate_wxxx<CompWiseVectorMinkValResultType>("w010", CO, surface);
            calculate_wxxx<CompWiseMatrixMinkValResultType>("w020", CO, surface, w000, w010);
        }
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = end - start;
        std::cout << "  " << name << ": " << std::fixed << std::setprecision(4) << elapsed.count() << "s" << std::endl;
    };

    bench_functional("w000");
    bench_functional("w010");
    bench_functional("w020");
    std::cout << "-----------------------------------" << std::endl;
}

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::cout << "Usage: " << argv[0] << " <mesh1.poly> [mesh2.poly ...]" << std::endl;
        return 1;
    }

    for (int i = 1; i < argc; ++i)
    {
        run_benchmark(argv[i]);
    }

    return 0;
}
