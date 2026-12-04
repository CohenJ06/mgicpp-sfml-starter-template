
#include "Game.h"
#include <iostream>

Game::Game(sf::RenderWindow& game_window)
  : window(game_window)
{
  srand(time(NULL));
}

Game::~Game()
{

}

bool Game::init()
{

  return true;
}


void Game::update(float dt)
{

}

void Game::render()
{

}

void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
	
	sf::Vector2i position = event->position;

	if (event->button == sf::Mouse::Button::Left)
	{

	}
}

void Game::mouseButtonReleased(const sf::Event::MouseButtonReleased* event)
{
	if (event->button == sf::Mouse::Button::Left)
	{

	}
}


void Game::keyPressed(const sf::Event::KeyPressed* event)
{
	
	if (event->scancode == sf::Keyboard::Scancode::W)
	{

	}

}


void Game::keyReleased(const sf::Event::KeyReleased* event)
{

	if (event->scancode == sf::Keyboard::Scancode::W)
	{

	}

}


