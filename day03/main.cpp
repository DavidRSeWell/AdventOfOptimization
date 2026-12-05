#include <Eigen/Dense>
#include <iostream>
#include <aoo/problem.hpp>

using Eigen::VectorXd;


int main() {
    VectorXd v = VectorXd::Random(4);
    std::cout << " v = " << std::endl << v << std::endl;
}