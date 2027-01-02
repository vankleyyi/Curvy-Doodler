
#include <memory>
#include <string>

#include <rclcpp/rclcpp.hpp>
#include <shape_msgs/msg/mesh.hpp>

#include <ament_index_cpp/get_package_share_directory.hpp>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

class DrawNode : public rclcpp::Node
{
public:
    DrawNode()
        : Node("draw_node")
    {
        // Publisher QoS: retain the latest mesh for late subscribers
        auto qos = rclcpp::QoS(1).transient_local().reliable();
        // keep queu depth of 1 message

        mesh_pub_ = this->create_publisher<shape_msgs::msg::Mesh>("/surface/mesh", qos);
        // this->: DrawNode object, node inherits from rclcpp::Node and uses create_publisher

        // Load and publish STL
        load_mesh();
        publish_mesh();

        RCLCPP_INFO(this->get_logger(), "Draw Node started!");
    }

private:
    void load_mesh()
    {
        // Resolve installed package directory
        // std namespace
        const std::string package_path = ament_index_cpp::get_package_share_directory("curvy_doodler");

        const std::string mesh_path = package_path + "/meshes/curve_one.stl";

        Assimp::Importer importer;

        // aiscene returns a pointer instead of the whole copy
        const aiScene *scene = importer.ReadFile(mesh_path, aiProcess_Triangulate | aiProcess_JoinIdenticalVertices);

        if (!scene || !scene->HasMeshes()) // since scene is a pointer, use -> for content
        {
            RCLCPP_ERROR(this->get_logger(), "Failed to load STL: %s", importer.GetErrorString());
            return;
        }

        // Convert Assimp mesh into ROS Mesh
        const aiMesh *mesh = scene->mMeshes[0];

        for (unsigned int i = 0; i < mesh->mNumVertices; ++i) //unsigned: zero and positive, can use std::size_t too
        {
            geometry_msgs::msg::Point vertex;

            vertex.x = mesh->mVertices[i].x;
            vertex.y = mesh->mVertices[i].y;
            vertex.z = mesh->mVertices[i].z;

            mesh_msg_.vertices.push_back(vertex);
        }

        for (unsigned int i = 0; i < mesh->mNumFaces; ++i)
        {
            const aiFace &face = mesh->mFaces[i];

            if (face.mNumIndices != 3)
                continue;

            shape_msgs::msg::MeshTriangle triangle;

            for (unsigned int j = 0; j < 3; ++j)
            {
                triangle.vertex_indices[j] = face.mIndices[j];
            }

            mesh_msg_.triangles.push_back(triangle);
        }

        RCLCPP_INFO(this->get_logger(), "Loaded STL: %zu vertices, %zu triangles", mesh_msg_.vertices.size(), mesh_msg_.triangles.size());
    }

    void publish_mesh()
    {
        if (mesh_msg_.vertices.empty())
        {
            RCLCPP_ERROR(this->get_logger(), "Mesh is empty. Not publishing.");
            return;
        }

        mesh_pub_->publish(mesh_msg_);

        RCLCPP_INFO(this->get_logger(), "Published mesh to /surface/mesh");
    }

    rclcpp::Publisher<shape_msgs::msg::Mesh>::SharedPtr mesh_pub_;
    shape_msgs::msg::Mesh mesh_msg_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<DrawNode>();

    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}
