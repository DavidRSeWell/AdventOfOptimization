add_library(aoo_common INTERFACE)
target_include_directories(aoo_common INTERFACE include)
target_link_libraries(aoo_common INTERFACE Eigen3::Eigen)
