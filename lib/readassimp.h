#ifndef READ_ASSIMP_H_INCLUDED
#define READ_ASSIMP_H_INCLUDED

#include "readpoly.h"
#include <string>

/**
 * Load a 3D mesh file using the Assimp library.
 * Supports a wide range of formats (OBJ, STL, PLY, etc.).
 * Populates the provided PolyFileSink.
 */
void parse_assimp_file(PolyFileSink* sink, const std::string& filename);

#endif // READ_ASSIMP_H_INCLUDED
