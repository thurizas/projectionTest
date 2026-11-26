// projectionTest.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>

#include <SFML\Graphics.hpp>

//#include "gradicule.h"
#include "projection.h"
#include "equalEarthProj.h"
#include "Mollweide.h"
#include "icosahedralProj.h"
#include "grid.h"

void showUsage(const char*);

int main(int argc, char** argv)
{
  uint32_t winWidth = 1100;
  uint32_t winHeight = 550;

  if (argc != 2)
  {
    showUsage(argv[0]);
    return EXIT_FAILURE;
  }

  std::string projName = std::string(argv[1]);
  std::transform(projName.begin(), projName.end(), projName.begin(), [](uint8_t ch) {return std::tolower(ch); });

  projection* pproj = nullptr;

  if (projName == "equalearth") pproj = new equalEarthProj(winWidth, winHeight,12,12);
  else if (projName == "mollweide") pproj = new MollweideProj(winWidth, winHeight,12,12,170);
  else if (projName == "icosahedral") pproj = new icosahedralProj(1100, 550, 12,12);
  else { std::cout << "Unknown projection type: " << argv[1]; showUsage(argv[0]); }

  sf::RenderWindow window(sf::VideoMode({ winWidth, winHeight }), "Projection Test");
  window.setFramerateLimit(60);

  //bool printOnce = true;
  while (window.isOpen())
  {
    // do preframe update stuff here...

    while (const auto event = window.pollEvent())
    {
      if (event->is<sf::Event::Closed>()) window.close();
      if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
      {
        if (keyPressed->code == sf::Keyboard::Key::Escape) { std::cout << "caught an escape key\n"; window.close(); }
      }
    }
      
    window.clear(sf::Color(10, 12, 18));
    window.draw(pproj->getGradiculeLine());
    for (sf::VertexArray& va : pproj->getGradicule())
    {
      //if(printOnce) std::cout << "line: ";
      //for (auto [pt, cl, text] : va) 
      //{ 
      //  if(printOnce)
      //    std::cout << "(" << pt.x << "," << pt.y << ")"; 
      //}
      window.draw(va);
      //if(printOnce) std::cout << "\n";
    }
    window.display();
    //printOnce = false;
  }
}


void showUsage(const char* name)
{
  std::cout << "Usage: " << name << " projection to test\n";
  std::cout << "\n supported projects are:\n";
  std::cout << "   equalearth  -- Equal Earth projection\n";
  std::cout << "   mollweide   -- Mollweide projection\n";
  std::cout << "   icosahedral -- Dymaxion projection based on icosahedron\n";
}
