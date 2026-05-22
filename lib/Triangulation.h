#ifndef TRIANGULATION_H
#define TRIANGULATION_H

#include <array>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <vector>
#include "Vector.h"
#include "readpoly.h"
const int LABEL_UNASSIGNED = -300;
const int NEIGHBOUR_UNASSIGNED = -200;

class Vertex
{
public:
    Vector pos;
    std::vector<unsigned int> triangles;
    int number_in_file;

private:
};

class Tri
{
public:
    int label;
    std::array<int, 3> vertices;
    std::array<int, 3> neighbour_triangles;
};

constexpr bool test_isnan(double value)
{
    return value != value;
}

/** A triangulated surface mesh in 3D.
 *
 * Stores vertices and oriented triangles forming a closed or open surface.
 * Provides geometric queries (area, normals, angles) and topological
 * navigation (vertex-to-triangle lookup, triangle adjacency).
 *
 * After loading triangles via append_triangle(), call
 * create_vertex_polygon_lookup_table() and create_polygon_polygon_lookup_table()
 * to build the adjacency structures needed by most query methods.
 */
class Triangulation
{
public:
    Triangulation() = default;
    Triangulation(Triangulation&&) = default;
    Triangulation& operator=(Triangulation&&) = default;

    /** Append a vertex and return its index. */
    [[nodiscard]] int append_vertex(double x, double y, double z, int number_in_file);

    void change_pos_of_vertex(unsigned int i, double x, double y, double z);
    void change_pos_of_vertex(unsigned int i, Vector pos);

    /** Append a triangle referencing vertices by their indices. */
    void append_triangle(unsigned int vert1, unsigned int vert2, unsigned int vert3, int plabel);

    /** Build the vertex-to-triangle adjacency list. Required before most queries. */
    void create_vertex_polygon_lookup_table();

    /** Build the triangle-to-triangle neighbour table. Required for w200/w300 and surface checks. */
    void create_polygon_polygon_lookup_table();

    /** Area of the i-th triangle. */
    [[nodiscard]] double area_of_triangle(int i) const
    {
        Vector a = Vertices.at(Triangles.at(i).vertices[1]).pos - Vertices.at(Triangles.at(i).vertices[0]).pos;
        Vector b = Vertices.at(Triangles.at(i).vertices[2]).pos - Vertices.at(Triangles.at(i).vertices[0]).pos;
        return norm(cross_product(a, b)) / 2.;
    }

    /** Label assigned to the i-th triangle. */
    [[nodiscard]] int label_of_triangle(int i) const
    {
        return Triangles.at(i).label;
    }

    /** Centre of mass of the i-th triangle. */
    [[nodiscard]] Vector com_of_triangle(int i) const
    {
        return (Vertices.at(Triangles.at(i).vertices[0]).pos + Vertices.at(Triangles.at(i).vertices[1]).pos +
                Vertices.at(Triangles.at(i).vertices[2]).pos) /
               3.;
    }

    /** Outward-pointing unit normal of the i-th triangle. */
    [[nodiscard]] Vector normal_vector_of_triangle(int i) const
    {
        Vector a = Vertices.at(Triangles.at(i).vertices[1]).pos - Vertices.at(Triangles.at(i).vertices[0]).pos;
        Vector b = Vertices.at(Triangles.at(i).vertices[2]).pos - Vertices.at(Triangles.at(i).vertices[0]).pos;
        return cross_product(a, b) / norm(cross_product(a, b));
    }

    /** Index of the triangle neighbouring the i-th triangle across edge j. */
    [[nodiscard]] int ith_neighbour_of_triangle(int a, int i) const
    {
        return Triangles.at(a).neighbour_triangles[i];
    }

    /** Index of the j-th vertex of triangle a. */
    [[nodiscard]] unsigned int ith_vertex_of_triangle(int a, int i) const
    {
        return Triangles.at(a).vertices[i];
    }

    /** Length of the j-th edge of triangle a. */
    [[nodiscard]] double get_edge_length(int a, int i) const
    {
        return norm(Vertices.at(Triangles.at(a).vertices[i]).pos -
                    Vertices.at(Triangles.at(a).vertices[(i + 1) % 3]).pos);
    }

    /** Interior angle of triangle a at its j-th edge (at the opposite vertex). */
    [[nodiscard]] double get_angle_of_ith_edge(int a, int i) const
    {
        Vector aa =
            Vertices.at(Triangles.at(a).vertices[i]).pos - Vertices.at(Triangles.at(a).vertices[(i + 1) % 3]).pos;
        Vector bb =
            Vertices.at(Triangles.at(a).vertices[i]).pos - Vertices.at(Triangles.at(a).vertices[(i + 2) % 3]).pos;
        double c = dot(aa, bb) / (norm(aa) * norm(bb));
        if (c > 1)
            c = 1;
        double alpha = acos(c);
        if (test_isnan(alpha))
        {
            std::stringstream msg;
            msg << "Error in Triangle " << a << " with label " << Triangles.at(a).label << ": ";
            msg << "dot(aa,bb) = " << dot(aa, bb) << ", norm(aa)*norm(bb) = " << norm(aa) * norm(bb) << ", c = " << c;
            throw std::runtime_error(msg.str());
        }
        return alpha;
    }

    /** Sum of incident angles around vertex i (used for w300). */
    [[nodiscard]] double sum_of_angles_of_ith_vertex(unsigned int i) const
    {
        double sum = 0;
        for (unsigned int j = 0; j < get_triangles_of_vertex(i).size(); j++)
        {
            for (unsigned int k = 0; k < 3; k++)
            {
                if (ith_vertex_of_triangle(get_triangles_of_vertex(i).at(j), k) == i)
                    sum += get_angle_of_ith_edge(get_triangles_of_vertex(i).at(j), k);
            }
        }
        return sum;
    }

    [[nodiscard]] unsigned int n_triangles() const
    {
        return Triangles.size();
    }
    [[nodiscard]] unsigned int n_vertices() const
    {
        return Vertices.size();
    }

    [[nodiscard]] std::vector<unsigned int> get_triangles_of_vertex(int a) const
    {
        return Vertices.at(a).triangles;
    }
    [[nodiscard]] Vector get_pos_of_vertex(int a) const
    {
        return Vertices.at(a).pos;
    }
    [[nodiscard]] int get_origial_number_of_vertex_in_file(int a) const
    {
        return Vertices.at(a).number_in_file;
    }

private:
    std::vector<Tri> Triangles;
    std::vector<Vertex> Vertices;
};

class ReadIntoTriangulation : public PolyFileSink
{
public:
    ReadIntoTriangulation(Triangulation* target, bool read_with_labels)
    {
        with_labels_ = read_with_labels;
        tri_ = target;
    }

    virtual long insert_vertex(double x, double y, double z, const prop_list_t& props)
    {
        return tri_->append_vertex(x, y, z, props.object_number);
    }

    virtual void insert_facet(const vertex_id_list_t& vs, const prop_list_t& props)
    {
        int lab = LABEL_UNASSIGNED;
        assert(vs.size() == 3u);
        if (with_labels_)
            lab = props.label_from_alpha_value();
        tri_->append_triangle(vs[0], vs[1], vs[2], lab);
    }

private:
    bool with_labels_;
    Triangulation* tri_;
};

#endif
