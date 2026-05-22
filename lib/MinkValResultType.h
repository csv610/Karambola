/** Copyright 2009 Friedrich-Alexander Universitaet Erlangen-Nuernberg
 *
 * Data types for storing scalar, tensorial, vectorial, and spherical
 * Minkowski functional values.  Each result record carries a value,
 * a name, optional keywords, and comments.  Compound types
 * (CompWiseResultType) group per-label results into a single map.
 */

#ifndef MINK_VAL_RESULT_TYPE
#define MINK_VAL_RESULT_TYPE

#include <array>
#include <map>
#include <string>
#include <vector>
#include "Vector.h"
#include "tensor.h"

class SphMink
{
public:
    std::vector<double> ql;
    std::vector<double> wl;

private:
};
/** Stores a single Minkowski functional result of type T. */
template <class T>
class MinkValResultType
{
public:
    bool computation_successful_;
    T result_;
    std::string name_;
    std::vector<std::string> keywords_;
    std::vector<std::string> comments_;

    MinkValResultType();

    void append_keyword(const std::string& keyword);
    void append_comment(const std::string& comment);

private:
    static const std::string name_not_yet_assigned_;
};

// ---------------------------------------------------
//
//  define further combined data types
//
typedef MinkValResultType<double> ScalarMinkValResultType;
typedef MinkValResultType<Vector> VectorMinkValResultType;
typedef MinkValResultType<symmetric_matrix> MatrixMinkValResultType;
typedef MinkValResultType<SymmetricRank4Tensor> Tensor4MinkValResultType;
typedef MinkValResultType<Rank3Tensor> Tensor3MinkValResultType;
typedef MinkValResultType<SphMink> SphMinkMinkValResultType;

template <typename VALUE>
class CompWiseResultType : public std::map<unsigned int, MinkValResultType<VALUE> >
{
public:
    void add_contribution(unsigned label, double prefactor, const VALUE& val)
    {
        addmul((*this)[label].result_, prefactor, val);
    }
    typename std::map<unsigned int, MinkValResultType<VALUE> >::iterator it;
};

/// structures for output of componentwise calcuation
typedef CompWiseResultType<double> CompWiseScalarMinkValResultType;
typedef CompWiseResultType<Vector> CompWiseVectorMinkValResultType;
typedef CompWiseResultType<symmetric_matrix> CompWiseMatrixMinkValResultType;
typedef CompWiseResultType<SymmetricRank4Tensor> CompWiseTensor4MinkValResultType;
typedef CompWiseResultType<Rank3Tensor> CompWiseTensor3MinkValResultType;
typedef CompWiseResultType<SphMink> CompWiseSphMinkMinkValResultType;

// structures for eigensystem output
class EigenSystem
{
public:
    std::array<double, 3> eigen_values;
    std::array<std::array<double, 3>, 3> eigen_vectors;
};

typedef MinkValResultType<EigenSystem> EigenSystemMinkValResultType;
typedef std::map<unsigned int, EigenSystemMinkValResultType> CompWiseEigenSystemMinkValResultType;

template <class T>
void MinkValResultType<T>::append_keyword(const std::string& keyword)
{
    for (std::vector<std::string>::iterator it = keywords_.begin(); it != keywords_.end(); it++)
        if (*it == keyword)
            return;
    keywords_.push_back(keyword);
}

template <class T>
void MinkValResultType<T>::append_comment(const std::string& comment)
{
    for (std::vector<std::string>::iterator it = comments_.begin(); it != comments_.end(); it++)
        if (*it == comment)
            return;
    comments_.push_back(comment);
}

#endif
