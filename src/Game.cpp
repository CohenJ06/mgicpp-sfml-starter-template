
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
	delete acceptButton;
	delete rejectButton;
	delete rejectStamp;
	delete acceptStamp;
	delete startButton;
	delete optionsButton;
	delete quitButton;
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
	acceptButton_texture.loadFromFile("../Data/Images/Critter Crossing/accept button.png");
	rejectButton_texture.loadFromFile("../Data/Images/Critter Crossing/reject button.png");
	acceptStamp_texture.loadFromFile("../Data/Images/Critter Crossing/accept.png");
	rejectStamp_texture.loadFromFile("../Data/Images/Critter Crossing/reject.png");
	startButton_texture.loadFromFile("../Data/Images/My_art/StartButton.png");
	quitButton_texture.loadFromFile("../Data/Images/My_art/quitButton.png");
	optionsButton_texture.loadFromFile("../Data/Images/My_art/optionsButton.png");



	acceptButton = new sf::Sprite (acceptButton_texture);
	rejectButton = new sf::Sprite(rejectButton_texture);
	background = new sf::Sprite(background_texture);
	acceptStamp = new sf::Sprite(acceptStamp_texture);
	rejectStamp = new sf::Sprite(rejectStamp_texture);
	startButton = new sf::Sprite(startButton_texture);
	quitButton = new sf::Sprite(quitButton_texture);
	optionsButton = new sf::Sprite(optionsButton_texture);
    character = new sf::Sprite(animals[rand() % 3]);
    passport = new sf::Sprite(passports[rand() % 3]);

	newCustomer();
	setState(MENU);
    return true;
}

void Game::update(float dt)
{
	dragSprite(dragged);
	if (state != PLAYING) {
		return;
	}
	if (state == MENU)
	{

	}
}

void Game::render()
{
	window.draw(*background);
	window.draw(*character);
	window.draw(*passport);

	if (!buttonClicked)
	{
		window.draw(*acceptButton);
		window.draw(*rejectButton);
	}
	else
	{
		if (animalAccepted)
		{
			window.draw(*acceptStamp);
		}
		else { window.draw(*rejectStamp); }
	}
	window.draw(*startButton);
}

void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
	
	sf::Vector2i position = event->position;

	if (event->button == sf::Mouse::Button::Left)
	{
		sf::Vector2f mouse = window.mapPixelToCoords(event->position);

		if (!buttonClicked && acceptButton->getGlobalBounds().contains(mouse))
		{
			buttonClicked = true;
			animalAccepted = true;
		}
		else if (!buttonClicked && rejectButton->getGlobalBounds().contains(mouse))
		{
			buttonClicked = true;
			animalAccepted = false;
		}
		else if (passport->getGlobalBounds().contains(mouse))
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
		if (dragged == passport && buttonClicked && passport->getGlobalBounds().findIntersection(character->getGlobalBounds()))
		{
			if (animalAccepted == shouldAccept)
			{
				score += 30;
			}
			else 
			{
				score  -= 20;
			}
			std::cout << score;
			newCustomer();
		}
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
	buttonClicked = false;
	
	//setting the sprites textures using a random number setting the index  in the array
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

	//sprite postions and sizes
	character->setScale({ 1.0,1.0 });
	character->setPosition(sf::Vector2f(window.getSize().x / 12, window.getSize().y / 12));
	passport->setScale({ 0.6,0.6 });
	passport->setPosition(sf::Vector2f(window.getSize().x / 2, window.getSize().y / 3));
	acceptButton->setScale({ 0.6,0.6 });
	acceptButton->setPosition(sf::Vector2f(window.getSize().x / 1.25, window.getSize().y / 2));
	rejectButton->setScale({ 0.6,0.6 });
	rejectButton->setPosition(sf::Vector2f(window.getSize().x / 1.25, window.getSize().y / 1.65));
	acceptStamp->setScale({ 0.6,0.6 });
	rejectStamp->setScale({ 0.6,0.6 });
	

	startButton->setPosition(sf::Vector2f(window.getSize().x / 12, window.getSize().y / 12));

}
void Game::dragSprite(sf::Sprite* sprite)
{
	if (sprite != nullptr)
	{
		sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
		sprite->setPosition(mouse + dragOffset);
	}
	sf::Vector2f stampPosition = passport->getPosition() + stampOffset;
	acceptStamp->setPosition(stampPosition);
	rejectStamp->setPosition(stampPosition);
}

void Game::centreSprites(sf::Sprite* sprite, float row)
{
	sf::FloatRect b = sprite->getGlobalBounds();
	sprite->setOrigin(b.size / 2.f);
	sprite->setPosition({ window.getSize().x / 2.f, window.getSize().y / 2.f + row * 90.f });
}

void Game::centreText(sf::Text* text, sf::Vector2f position)
{
	sf::FloatRect b = text->getGlobalBounds();
	text->setOrigin(b.position + b.size / 2.f);
	text->setPosition(position);
}

bool Game::isClicked(sf::Sprite* sprite, sf::Vector2f mouse) 
{
	return sprite->getGlobalBounds().contains(mouse);
}

void Game::setState(GameState newState)
{
	if (newState == SETTINGS) 
	{
		previousState = state;
	}
	state = newState;

	switch (state) 
	{
	case MENU:
	{
		titleText->setString("Critters Crossing");
		centreSprites()
	}
}

