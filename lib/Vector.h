#ifndef VECTOR_H_INCLUDED
#define VECTOR_H_INCLUDED

#include <array>
#include <cassert>
#include <iomanip>
#include <ostream>
#include <vector>
#include "Kmath.h"

#include "./common.h"

/** A 3D vector with basic arithmetic operations. */
class Vector
{
public:
    constexpr Vector() : d_{0., 0., 0.}
    {
    }
    constexpr Vector(double x_, double y_, double z_) : d_{x_, y_, z_}
    {
    }
    Vector(const std::vector<double>& v)
    {
        d_[0] = v.at(0);
        d_[1] = v.at(1);
        d_[2] = v.at(2);
    }
    constexpr Vector(const std::array<double, 3>& a) : d_(a)
    {
    }

    double& operator[](int i)
    {
        assert(i >= 0 && i < 3);
        return d_[i];
    }
    double operator[](int i) const
    {
        assert(i >= 0 && i < 3);
        return d_[i];
    }

    Vector const& operator+=(const Vector& rhs)
    {
        d_[0] += rhs[0];
        d_[1] += rhs[1];
        d_[2] += rhs[2];
        return *this;
    }
    Vector const& operator-=(const Vector& rhs)
    {
        d_[0] -= rhs[0];
        d_[1] -= rhs[1];
        d_[2] -= rhs[2];
        return *this;
    }
    Vector const& operator*=(double rhs)
    {
        d_[0] *= rhs;
        d_[1] *= rhs;
        d_[2] *= rhs;
        return *this;
    }
    Vector& operator/=(double rhs)
    {
        d_[0] /= rhs;
        d_[1] /= rhs;
        d_[2] /= rhs;
        return *this;
    }

private:
    std::array<double, 3> d_;
};

inline Vector operator+(const Vector& lhs, const Vector& rhs)
{
    return Vector(lhs[0] + rhs[0], lhs[1] + rhs[1], lhs[2] + rhs[2]);
}

inline Vector operator-(const Vector& lhs, const Vector& rhs)
{
    return Vector(lhs[0] - rhs[0], lhs[1] - rhs[1], lhs[2] - rhs[2]);
}

inline Vector operator*(double f, const Vector& v)
{
    return Vector(f * v[0], f * v[1], f * v[2]);
}

inline Vector operator*(const Vector& v, double f)
{
    return f * v;
}

inline Vector operator/(const Vector& v, double f)
{
    return Vector(v[0] / f, v[1] / f, v[2] / f);
}

inline std::ostream& operator<<(std::ostream& lhs, const Vector& rhs)
{
    lhs << std::setprecision(12) << "(" << rhs[0] << ", " << rhs[1] << " , " << rhs[2] << ")";
    return lhs;
}

inline bool operator==(const Vector& lhs, const Vector& rhs)
{
    return lhs[0] == rhs[0] && lhs[1] == rhs[1] && lhs[2] == rhs[2];
}

// standard euclidean 2-norm
constexpr double norm_sq(const Vector& v)
{
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

inline double norm(const Vector& v)
{
    return sqrt(norm_sq(v));
}

// dot product
constexpr double dot(const Vector& lhs, const Vector& rhs)
{
    return lhs[0] * rhs[0] + lhs[1] * rhs[1] + lhs[2] * rhs[2];
}

constexpr bool vector_isnan(const Vector& x)
{
    return is_nan(x[0]) || is_nan(x[1]) || is_nan(x[2]);
}

inline void vector_normalize(Vector* x)
{
    *x /= norm(*x);
}

// cross product
constexpr Vector cross_product(const Vector& lhs, const Vector& rhs)
{
    return Vector(lhs[1] * rhs[2] - lhs[2] * rhs[1],
                  lhs[2] * rhs[0] - lhs[0] * rhs[2],
                  lhs[0] * rhs[1] - lhs[1] * rhs[0]);
}

#endif  // VECTOR_H_INCLUDED
