#ifndef GEOMETRY_MANAGER_H_
#define GEOMETRY_MANAGER_H_

#include <geometry.h>

class GeometryManager {
public:
    void CreateCube(std::string name);
    void CreateTriangle(std::string name);
    void CreateSquare(std::string name);
    void CreateCylinder(std::string name);
    void CreateSphere(std::string name);
    void CreateCone(std::string name);    // NEW: for tree tops
    void CreatePlane(std::string name);   // NEW: for ground

    Geometry* GetGeometry(std::string name);

private:
    std::vector<Geometry*> geometryList_;
};

#endif