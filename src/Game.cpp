
#include "Game.h"
#include <iostream>

Game::Game(sf::RenderWindow& game_window)
  : window(game_window)
{
  srand(time(NULL));
}

Game::~Game()
{
	delete character;
	delete passport;
	delete background;
}

bool Game::init()
{
	background_texture.loadFromFile("../Data/Images/WhackaMole Worksheet/background.png");
	animals[0].loadFromFile("../Data/Images/Critter Crossing/elephant.png");
	animals[1].loadFromFile("../Data/Images/Critter Crossing/moose.png");
	animals[2].loadFromFile("../Data/Images/Critter Crossing/penguin.png");
	passports[0].loadFromFile("../Data/Images/Critter Crossing/elephant passport.png");
	passports[1].loadFromFile("../Data/Images/Critter Crossing/moose passport.png");
	passports[2].loadFromFile("../Data/Images/Critter Crossing/penguin passport.png");

	background = new sf::Sprite(background_texture);
    character = new sf::Sprite(animals[rand() % 3]);
    passport = new sf::Sprite(passports[rand() % 3]);

	newCustomer();
    return true;
}


void Game::update(float dt)
{
	dragSprite(dragged);
}

void Game::render()
{
	window.draw(*background);
	window.draw(*passport);
	window.draw(*character);
}

void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
	
	sf::Vector2i position = event->position;

	if (event->button == sf::Mouse::Button::Left)
	{
		sf::Vector2f mouse = window.mapPixelToCoords(event->position);

		if (passport->getGlobalBounds().contains(mouse))
		{
			dragged = passport;
			dragOffset = passport->getPosition() - mouse;
		}
	}
}

void Game::mouseButtonReleased(const sf::Event::MouseButtonReleased* event)
{
	if (event->button == sf::Mouse::Button::Left)
	{
		dragged = nullptr;
	}
}


void Game::keyPressed(const sf::Event::KeyPressed* event)
{
	
	if (event->scancode == sf::Keyboard::Scancode::W)
	{
	   newCustomer();
	}

}


void Game::keyReleased(const sf::Event::KeyReleased* event)
{

	if (event->scancode == sf::Keyboard::Scancode::W)
	{
	
	}

}

void Game::newCustomer()
{
	dragged = nullptr;
	int animalIndex = rand() % 3;
	int passportIndex = rand() % 3;

	if (animalIndex == passportIndex)
	{
		shouldAccept = true;
	}
	else {
		shouldAccept = false;
	}

	character->setTexture(animals[animalIndex], true);
	passport->setTexture(passports[passportIndex], true);

	character->setScale({ 1.0,1.0 });
	character->setPosition(sf::Vector2f(window.getSize().x / 12, window.getSize().y / 12));
	passport->setScale({ 0.6,0.6 });
	passport->setPosition(sf::Vector2f(window.getSize().x / 2, window.getSize().y / 3));

}
void Game::dragSprite(sf::Sprite* sprite)
{
	if (sprite != nullptr)
	{
		sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
		sprite->setPosition(mouse + dragOffset);
	}
}


