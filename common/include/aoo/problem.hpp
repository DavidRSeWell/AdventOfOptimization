#pragma once

#include <Eigen/Dense>

namespace aoo {
    using Vec = Eigen::VectorXd;
    using Mat = Eigen::MatrixXd;

class Problem {
    public:
        virtual double f(const Vec& x) const = 0;
        virtual Vec grad(const Vec& x) const = 0;
        virtual Mat hess(const Vec& x) const = 0;
};

}