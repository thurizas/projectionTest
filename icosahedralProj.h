#ifndef icosahedralProj_h_
#define icosahedralProj_h_

#include "projection.h"
#include "common.h"

#include <array>

#include <cmath>
#include <utility>
#include <algorithm>
#include <SFML/System/Vector2.hpp>
#include <SFML/System/Vector3.hpp>
#include <SFML/Graphics/VertexArray.hpp>

using Vector2d = sf::Vector2<double_t>;
using Vector3d = sf::Vector3<double_t>;

class icosahedralProj : public projection
{;
public:
  icosahedralProj(double_t, double_t, int32_t, int32_t);
  ~icosahedralProj();

  void setWindowSize(double_t, double_t) override;
  std::pair<double_t, double_t> getWindowSize() override;

  std::pair<double_t, double_t> convert(double_t, double_t) override;

  // Convenience helper returning sf::Vector2f directly for SFML 3.0 drawing
  sf::Vector2f convertToVec2f(double_t lat, double_t lon) const;
  Vector2d convertToVec2d(double_t lat, double_t lon) const;
  
  std::vector<sf::VertexArray> getGradicule() override;
  sf::VertexArray getGradiculeLine() override;


private:
    double_t m_width;
    double_t m_height;

    
    //std::array<sf::Vector3f, 12> m_vertices3D;        // 12 icosahedron vertices on the unit sphere
    std::array<Vector3d, 12> m_vertices3D;
    std::array<std::array<int, 3>, 20> m_faces;       // 20 triangular faces (indices into m_vertices3D)

    void initIcosahedron();

    // 2D unfolded coordinates for the 3 vertices of each of the 20 faces
    //std::array<std::array<sf::Vector2f, 3>, 20> m_unfoldedFaces2D;
    std::array<std::array<Vector2d, 3> ,20> m_unfoldedFaces2D;

    // Projects a point and also outputs which face index it landed on (for seam detection)
    Vector2d projectPoint(double_t latDeg, double_t lonDeg, int& outFaceIdx) const;
   

    Vector3d latLonToCartesian(double_t latDeg, double_t lonDeg) const;

    // SFML 3D vector math helpers
    static double_t dot(const Vector3d& a, const Vector3d& b);
    static Vector3d cross(const Vector3d& a, const Vector3d& b);



};

#endif

