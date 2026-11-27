#ifndef GRAMSCHMIDT_H
#define GRAMSCHMIDT_H

#include <vector>
#include <cmath>
#include <stdexcept>
#include <string>

using Vector = std::vector<double>;
using Matrix = std::vector<Vector>;

inline double dot(const Vector& a, const Vector& b) {
    double s = 0.0;
    for (size_t i = 0; i < a.size(); ++i)
        s += a[i] * b[i];
    return s;
}

inline double norm(const Vector& v) {
    return std::sqrt(dot(v, v));
}

// Gram-Schmidt selon le cahier :
//   v₁ = u₁
//   vⱼ = uⱼ − Σ λⱼₖ · vₖ,   avec λⱼₖ = ⟨uⱼ, vₖ⟩ / ‖vₖ‖²
//   wⱼ = vⱼ / ‖vⱼ‖
inline Matrix gramSchmidt(const Matrix& u, double eps = 1e-12) {
    size_t n = u.size();
    Matrix v(n), w(n);

    for (size_t j = 0; j < n; ++j) {
        v[j] = u[j];

        for (size_t k = 0; k < j; ++k) {
            double lambda = dot(u[j], v[k]) / dot(v[k], v[k]);
            for (size_t i = 0; i < v[j].size(); ++i)
                v[j][i] -= lambda * v[k][i];
        }

        double nv = norm(v[j]);
        if (nv < eps)
            throw std::runtime_error("Les vecteurs sont linéairement dépendants (vecteur "
                                     + std::to_string(j + 1) + ").");

        w[j] = v[j];
        for (double& x : w[j])
            x /= nv;
    }
    return w;
}

#endif