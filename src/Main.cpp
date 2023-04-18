//
// Created by max on 4/18/23.
//

#include "Main.hpp"
#include "Vector.hpp"

int main() {
    // Create a point and a vector
    Math::Point3D origin(0, 0, 0);
    Math::Vector3D direction(1, 0, 0);

    // Compute the endpoint of the vector
    Math::Point3D endpoint = origin + direction * 2.0;

    endpoint.print();
    // Print the results
    std::cout << "Endpoint: (" << endpoint.x << ", " << endpoint.y << ", " << endpoint.z << ")\n";
    std::cout << "Vector length: " << direction.length() << "\n";
    std::cout << "Dot product: " << direction.dot(Math::Vector3D(0, 1, 0)) << "\n";

    return 0;
}