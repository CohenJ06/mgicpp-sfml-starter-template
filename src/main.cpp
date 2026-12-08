#include <iostream>
#include <SFML/Graphics.hpp>
#include "Game.h"


int main()
{
  std::cout << "You should see a window that opens as well as this writing to console..."
            << std::endl;

  sf::RenderWindow window(sf::VideoMode({ 1080, 720 }), "SFML game");
  window.setFramerateLimit(60);


  Game game(window);

  if (!game.init())
  {
      return 0;
  }


  sf::Clock clock;


  while (window.isOpen())
  {
    sf::Time time = clock.restart();
    float dt = time.asSeconds();

    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            window.close();
        }

        else if (const sf::Event::KeyPressed* keyPressed = event->getIf<sf::Event::KeyPressed>())
        {
            game.keyPressed(keyPressed);
        }

        else if (const sf::Event::KeyReleased* keyReleased = event->getIf<sf::Event::KeyReleased>())
        {
            game.keyReleased(keyReleased);
        }

        else if (const sf::Event::MouseButtonPressed* mousePressed = event->getIf<sf::Event::MouseButtonPressed>())
        {
            game.mouseButtonPressed(mousePressed);
        }

        else if (const sf::Event::MouseButtonReleased* mouseReleased = event->getIf<sf::Event::MouseButtonReleased>())
        {
            game.mouseButtonReleased(mouseReleased);
        }
    }

    game.update(dt);    

    window.clear(sf::Color::Black);
    game.render();
    window.display();
  }

  return 0;
}
