// vim: et:sw=4:ts=4
//!  -+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
//!  Authors       : Fabian Schaller     fabian.schaller@physik.uni-erlangen.de
//!                  Sebastian Kapfer    sebastian.kapfer@physik.uni-erlangen.de
//!                  Gerd Schroeder-Turk gerd.schroeder-turk@physik.uni-erlangen.de
//!  File          : karambola.cpp
//!  copyright     : Universitaet Erlangen
//!  -+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+

#include "karambola.h"
#include "lib/readassimp.h"
#include <fstream>

int main(int argc, char* argv[])
{
    // create CalcOptions object
    CalcOptions CO;
    SurfaceStatistics SurfStat;

    // create Triangulation object
    Triangulation surface;

    // check command line for inputs
    check_command_line(&CO, argc, argv);

    std::cout << "Converting mesh to Minkowski triangulation format ...";
    std::cout.flush();

    ReadIntoTriangulation adap1(&surface, CO.labels_set);
    TriangulatingPolyFileSink adap2(&adap1);
    
    if (CO.infilename.rfind(".poly") != std::string::npos)
    {
        std::ifstream is(CO.infilename.c_str());
        parse_poly_file(&adap2, is);
    }
    else if (is_off_file(CO.infilename))
    {
        std::ifstream is(CO.infilename.c_str());
        parse_off_file(&adap2, is);
    }
    else
    {
        // Use Assimp for everything else (OBJ, STL, PLY, etc.)
        parse_assimp_file(&adap2, CO.infilename);
    }

    // lookup_tables are needed for the minkowski calculations
    surface.create_vertex_polygon_lookup_table();
    surface.create_polygon_polygon_lookup_table();
    std::cout << "     done" << std::endl;

    // check surface properties (if surface is closed, shared, open, statistics, ...)
    std::cout << "check surface ..." << std::endl;
    SurfStat = check_surface(&CO, surface);

    std::cout << "shortest edge = " << SurfStat.shortest_edge << std::endl;
    std::cout << "longest edge  = " << SurfStat.longest_edge << std::endl;
    std::cout << "smallest area = " << SurfStat.smallest_area << std::endl;
    std::cout << "largest area  = " << SurfStat.largest_area << std::endl;
    std::cout << "                       done" << std::endl;

    // scalars
    std::cout << "calculate w000 ..." << std::flush;
    CompWiseScalarMinkValResultType w000 = calculate_wxxx<CompWiseScalarMinkValResultType>("w000", CO, surface);
    std::cout << "done" << std::endl;

    std::cout << "calculate w100 ..." << std::flush;
    CompWiseScalarMinkValResultType w100 = calculate_wxxx<CompWiseScalarMinkValResultType>("w100", CO, surface);
    std::cout << "done" << std::endl;

    std::cout << "calculate w200 ..." << std::flush;
    CompWiseScalarMinkValResultType w200 = calculate_wxxx<CompWiseScalarMinkValResultType>("w200", CO, surface);
    std::cout << "done" << std::endl;

    std::cout << "calculate w300 ..." << std::flush;
    CompWiseScalarMinkValResultType w300 = calculate_wxxx<CompWiseScalarMinkValResultType>("w300", CO, surface);
    std::cout << "done" << std::endl;

    // Vectors
    std::cout << "calculate w010 ..." << std::flush;
    CompWiseVectorMinkValResultType w010 = calculate_wxxx<CompWiseVectorMinkValResultType>("w010", CO, surface);
    std::cout << "done" << std::endl;

    std::cout << "calculate w110 ..." << std::flush;
    CompWiseVectorMinkValResultType w110 = calculate_wxxx<CompWiseVectorMinkValResultType>("w110", CO, surface);
    std::cout << "done" << std::endl;

    std::cout << "calculate w210 ..." << std::flush;
    CompWiseVectorMinkValResultType w210 = calculate_wxxx<CompWiseVectorMinkValResultType>("w210", CO, surface);
    std::cout << "done" << std::endl;

    std::cout << "calculate w310 ..." << std::flush;
    CompWiseVectorMinkValResultType w310 = calculate_wxxx<CompWiseVectorMinkValResultType>("w310", CO, surface);
    std::cout << "done" << std::endl;

    // Matrix
    std::cout << "calculate w020 ..." << std::flush;
    CompWiseMatrixMinkValResultType w020 =
        calculate_wxxx<CompWiseMatrixMinkValResultType>("w020", CO, surface, w000, w010);
    std::cout << "done" << std::endl;

    std::cout << "calculate w120 ..." << std::flush;
    CompWiseMatrixMinkValResultType w120 =
        calculate_wxxx<CompWiseMatrixMinkValResultType>("w120", CO, surface, w100, w110);
    std::cout << "done" << std::endl;

    std::cout << "calculate w220 ..." << std::flush;
    CompWiseMatrixMinkValResultType w220 =
        calculate_wxxx<CompWiseMatrixMinkValResultType>("w220", CO, surface, w200, w210);
    std::cout << "done" << std::endl;

    std::cout << "calculate w320 ..." << std::flush;
    CompWiseMatrixMinkValResultType w320 =
        calculate_wxxx<CompWiseMatrixMinkValResultType>("w320", CO, surface, w300, w310);
    std::cout << "done" << std::endl;

    std::cout << "calculate w102 ..." << std::flush;
    CompWiseMatrixMinkValResultType w102 = calculate_wxxx<CompWiseMatrixMinkValResultType>("w102", CO, surface);
    std::cout << "done" << std::endl;

    std::cout << "calculate w202 ..." << std::flush;
    CompWiseMatrixMinkValResultType w202 = calculate_wxxx<CompWiseMatrixMinkValResultType>("w202", CO, surface);
    std::cout << "done" << std::endl;

    std::cout << "calculate w103 ..." << std::flush;
    CompWiseTensor3MinkValResultType w103 = calculate_wxxx<CompWiseTensor3MinkValResultType>("w103", CO, surface);
    std::cout << "done" << std::endl;

    std::cout << "calculate w104 ..." << std::flush;
    CompWiseTensor4MinkValResultType w104 = calculate_wxxx<CompWiseTensor4MinkValResultType>("w104", CO, surface);
    std::cout << "done" << std::endl;

    // spherical minkowski
    std::cout << "calculate msm ..." << std::flush;
    CompWiseSphMinkMinkValResultType msm = calculate_wxxx<CompWiseSphMinkMinkValResultType>("msm", CO, surface);
    std::cout << "done" << std::endl;

    // print output files
    write_surface_props_to_file(CO, SurfStat);
    write_CompWiseScalarMinkValResultType_to_file(CO, w000, w100, w200, w300);
    write_CompWiseVectorMinkValResultType_to_file(CO, w010, w110, w210, w310);
    write_CompWiseMatrixMinkValResultType_to_file(CO, w020);
    write_CompWiseMatrixMinkValResultType_to_file(CO, w120);
    write_CompWiseMatrixMinkValResultType_to_file(CO, w220);
    write_CompWiseMatrixMinkValResultType_to_file(CO, w320);
    write_CompWiseMatrixMinkValResultType_to_file(CO, w102);
    write_CompWiseMatrixMinkValResultType_to_file(CO, w202);
    write_CompWiseTensor3MinkValResultType_to_file(CO, w103);
    write_CompWiseTensor4MinkValResultType_to_file(CO, w104);
    write_CompWiseSphMinkMinkValResultType_to_file(CO, msm);

    // print eigensystems
    write_CompWiseEigenSystemMinkValResultType_to_file(CO, calculate_eigensystem(w020));
    write_CompWiseEigenSystemMinkValResultType_to_file(CO, calculate_eigensystem(w120));
    write_CompWiseEigenSystemMinkValResultType_to_file(CO, calculate_eigensystem(w220));
    write_CompWiseEigenSystemMinkValResultType_to_file(CO, calculate_eigensystem(w320));
    write_CompWiseEigenSystemMinkValResultType_to_file(CO, calculate_eigensystem(w102));
    write_CompWiseEigenSystemMinkValResultType_to_file(CO, calculate_eigensystem(w202));

    return 0;
}
