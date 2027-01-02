#pragma once

#include <vector>

#include <Eigen/Core>
#include <shape_msgs/msg/mesh.hpp>

class SurfaceDetector
{
public:
    SurfaceDetector(); // constructor: for setting up an object when instance created.

    // Return type: shape_msgs::msg::Mesh
    shape_msgs::msg::Mesh extractTopSurface(  
        const shape_msgs::msg::Mesh &input_mesh, // const: cannot be modified
        double max_tilt_angle = 70.0);

private:
    Eigen::Vector3d calculateNormal(
        const Eigen::Vector3d &v0, // &: pass by reference void full copy
        const Eigen::Vector3d &v1,
        const Eigen::Vector3d &v2);

    bool isUpwardFacing(
        const Eigen::Vector3d &normal,
        double threshold);
};