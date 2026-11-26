// projectionTest.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <algorithm>
#include <memory>
#include <string>

#include <SFML\Graphics.hpp>

//#include "gradicule.h"
#include "projection.h"
#include "equalEarthProj.h"
#include "Mollweide.h"
#include "icosahedralProj.h"
#include "grid.h"

void showUsage(const char*);
std::unique_ptr<projection> createProjection(const std::string& name, uint32_t, uint32_t, uint32_t segments = 12, uint32_t slices = 12);

int main(int argc, char** argv)
{
  uint32_t winWidth = 1100;
  uint32_t winHeight = 550;
  uint32_t gridX = 12;
  uint32_t gridY = 12;

  std::string projName = "icosahedral";
  if (argc == 2)
  {
    std::string projName = std::string(argv[1]);
    std::transform(projName.begin(), projName.end(), projName.begin(), [](uint8_t ch) {return std::tolower(ch); });
  }
  else if (argc > 2)
  {
    showUsage(argv[0]);
    return EXIT_FAILURE;
  }

  std::unique_ptr<projection> pproj = createProjection(projName, winWidth, winHeight);
  if (!pproj)
  {
    std::cout << "Unknown projection type: " << projName << "\n";
    showUsage(argv[0]);
    return EXIT_FAILURE;
  }

  sf::RenderWindow window(sf::VideoMode({ winWidth, winHeight }), "Projection Test");
  window.setFramerateLimit(60);

  bool isTypingMode = false;
  std::string inputBuffer;

  //bool printOnce = true;
  while (window.isOpen())
  {
    // do preframe update stuff here...

    while (const auto event = window.pollEvent())
    {
      if (event->is<sf::Event::Closed>()) { window.close();}

      if (isTypingMode)                                                     // 1. Handle text input when in 'M' command mode
      {
        if (const auto* textEvent = event->getIf<sf::Event::TextEntered>())
        {
          char32_t unicode = textEvent->unicode;

          if (unicode == '\r' || unicode == '\n') // Enter: submit projection name
          {
            std::string cmd = inputBuffer;
            std::transform(cmd.begin(), cmd.end(), cmd.begin(), [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });

            if (auto newProj = createProjection(cmd, winWidth, winHeight, gridX, gridY))
            {
              pproj = std::move(newProj);
              std::cout << "Switched projection to: " << pproj->getName() << "\n";
            }
            else
            {
              std::cout << "Unknown projection: '" << inputBuffer << "' (valid: equalearth, mollweide, icosahedral)\n";
            }

            isTypingMode = false;
            inputBuffer.clear();
            window.setTitle("Projection Test: " + pproj->getName());
          }
          else if (unicode == '\b') // Backspace
          {
            if (!inputBuffer.empty())
            {
              inputBuffer.pop_back();
              window.setTitle("Type projection [Enter to apply, Esc to cancel]: " + inputBuffer + "_");
            }
          }
          else if (unicode >= 32 && unicode < 127) // Printable ASCII
          {
            inputBuffer += static_cast<char>(unicode);
            window.setTitle("Type projection [Enter to apply, Esc to cancel]: " + inputBuffer + "_");
          }
        }
      }

      // 2. Handle key presses
      if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
      {
        if (keyPressed->code == sf::Keyboard::Key::Escape)
        {
          if (isTypingMode)                                         // Cancel typing mode without closing window
          {
            isTypingMode = false;
            inputBuffer.clear();
            window.setTitle("Projection Test: " + pproj->getName());
          }
          else                                                      // exit application 
          {
            window.close();
          }
        }
        else if (!isTypingMode)
        {
          // Press 'M' to type a projection name
          if (keyPressed->code == sf::Keyboard::Key::M)
          {
            isTypingMode = true;
            inputBuffer.clear();
            window.setTitle("Type projection [Enter to apply, Esc to cancel]: _");
          }
          // Optional instant number shortcuts (1, 2, 3)
          else if (keyPressed->code == sf::Keyboard::Key::Num1)
          {
            pproj = createProjection("equalearth", winWidth, winHeight);
            window.setTitle("Projection Test: " + pproj->getName());
          }
          else if (keyPressed->code == sf::Keyboard::Key::Num2)
          {
            pproj = createProjection("mollweide", winWidth, winHeight);
            window.setTitle("Projection Test: " + pproj->getName());
          }
          else if (keyPressed->code == sf::Keyboard::Key::Num3)
          {
            pproj = createProjection("icosahedral", winWidth, winHeight);
            window.setTitle("Projection Test: " + pproj->getName());
          }
        }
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


std::unique_ptr<projection> createProjection(const std::string& name, uint32_t width, uint32_t height, uint32_t segments, uint32_t slices)
{
  if (name == "equalearth")  return std::make_unique<equalEarthProj>(width, height, segments, slices);
  if (name == "mollweide")   return std::make_unique<MollweideProj>(width, height, segments, slices);
  if (name == "icosahedral") return std::make_unique<icosahedralProj>(width, height, segments, slices);
  return nullptr;
}